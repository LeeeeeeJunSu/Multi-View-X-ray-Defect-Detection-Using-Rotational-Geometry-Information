#pragma once
#include "RigelCore/RgImage.h"
#include "RigelCore/RgVectorX.h"
#include "RigelRegistration/RgRegistrationDef.h"
#include "RigelRegistration/RgRegistrationResult.h"
#include <vector>


namespace rg
{
	template <uint Dim>
	class DemonsRegistrationImpl;

	template <uint InputDim, uint OutputDim>
	class TransformBase;

	///-----------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	클래식 Thirion demons(1998) 기반 강도(intensity) 비강체 이미지 정합.
	/// @details
	///		fixed 와 moving 이미지 사이의 dense 변위장 u 를 최적화기 없이 직접 추정합니다. 각 복셀에서
	///		fixed 강도와 warp 된 moving 강도의 차이를 fixed gradient 방향의 변위 증분으로 바꿔
	///		누적하고(demons force), 가우시안 평활로 정규화합니다(Vercauteren 2009 의 dense-field
	///		diffusion 관점). 결과 변위장은 @ref GaussianDisplacementFieldTransform 처럼 파라메트릭이
	///		아니라 격자 전체를 담는 조밀 벡터장입니다.
	///
	///		@b 부호_규약 (중요):
	///		Rigel 의 @ref ImageWarpDeformationField 는 `m_w(x) = m(x − u(x))` 로 샘플하므로,
	///		증분은 `δu = −(f − m_w)·∇f / (|∇f|² + α²(f − m_w)²)` 입니다(ITK 의 `m(x+u)` 전제와 부호가
	///		반대). 따라서 최종 u 는 `rgImageWarpDeformationField(moving, u, out)` 에 그대로 넣으면
	///		out 이 fixed 프레임에 정렬됩니다. @ref getDisplacementField 는 이 규약의 u 를 돌려줍니다.
	///
	///		@b 좌표/단위:
	///		- σ(@ref setFieldSigma, @ref setUpdateSigma)는 @b voxel(index) 단위입니다.
	///		- α(@ref setAlpha)는 1/길이 단위이며, 기본(0)이면 fixed 의 평균 voxel spacing 의 역수를
	///		  씁니다. ∇f 는 image spacing 을 반영해 계산합니다.
	///
	///		@b 경계: 변형이 격자 경계에 닿으면 warp 범위 밖은 0 으로 채워지므로(zero-fill) 합성 실험은
	///		변형을 내부에 한정하는 것이 좋습니다.
	///
	///		@b B-spline_경로와의_관계: @ref ImageRegistration 의 B-spline 비강체 경로는 파라메트릭
	///		제어격자 + 최적화기(metric) 기반입니다. demons 는 강도 잔차를 직접 변위로 바꾸는 최적화기
	///		없는 경로로, gradient 가 풍부한 단일 모달 데이터에서 빠르게 수렴합니다.
	///
	/// @tparam	Dim	이미지 차원 (2 또는 3).
	template <uint Dim>
	class RIGELREGISTRATION_API DemonsRegistration : public Object
	{
	public:
		using Self = DemonsRegistration;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(DemonsRegistration);

	public:
		using ImageType = Image<float, Dim>;
		using ImagePointer = typename ImageType::Pointer;
		using DeformationFieldType = Image<Vector<float, Dim>, Dim>;
		using DeformationFieldPointer = typename DeformationFieldType::Pointer;

		/// @brief	demons force 종류. 현재 Thirion(대칭 아님, passive) 만 지원하고 나머지는 예약입니다.
		enum class DemonsForceType
		{
			Thirion			///< 고전 Thirion demons(fixed gradient 기반 passive force). 기본값.
		};

		/// @brief	정지 사유. 최종(finest) 레벨 기준입니다.
		enum class StopReason
		{
			Tolerance,		///< MSE 상대 개선이 tolerance 미만이 되어 조기 종료.
			MaxIteration	///< tolerance 도달 전에 최대 반복 수를 소진.
		};

	public:
		virtual ~DemonsRegistration();

	public:
		/// @brief	fixed(목표) 이미지를 설정합니다. GPU 실행 여부는 입력 memType 을 따릅니다.
		void setFixedImage(ImagePointer val);
		ImagePointer getFixedImage() const;

		/// @brief	moving(변형되는) 이미지를 설정합니다.
		void setMovingImage(ImagePointer val);
		ImagePointer getMovingImage() const;

	public:
		/// @brief	멀티해상도 레벨 수. 기본 2D=2, 3D=3. > 0.
		void setMultiResolutionLevels(uint val);
		uint getMultiResolutionLevels() const;

		/// @brief	레벨별 최대 반복 수. level 0 = finest. 기본 coarse->fine {100, 60, 30}.
		void setMaximumIteration(uint level, uint val);
		uint getMaximumIteration(uint level) const;

		/// @brief	종료 판정 tolerance(MSE 상대 개선). 기본 1e-6, > 0.
		void setTolerance(double val);
		double getTolerance() const;

		/// @brief	변위장 평활 σ(voxel). 기본 1.0. 0 이면 field 평활을 끕니다.
		void setFieldSigma(float val);
		float getFieldSigma() const;

		/// @brief	증분(update) 평활 σ(voxel). 기본 0(끔). > 0 이면 fluid 스타일 정규화.
		void setUpdateSigma(float val);
		float getUpdateSigma() const;

		/// @brief	강도차 정규화 α(1/길이). 기본 0 이면 자동(1/평균 voxel spacing). >= 0.
		void setAlpha(float val);
		float getAlpha() const;

		/// @brief	실행 전 moving 을 fixed 히스토그램에 매칭할지. 기본 false.
		void setHistogramMatchingEnabled(bool val);
		bool getHistogramMatchingEnabled() const;

		/// @brief	demons force 종류. 기본 Thirion.
		void setForceType(DemonsForceType val);
		DemonsForceType getForceType() const;

	public:
		/// @brief	정합을 준비합니다. fixed/moving 이 모두 설정된 뒤 호출합니다.
		void initialize();

		/// @brief	initialize() 가 완료되었는지 반환합니다.
		bool initialized() const;

		/// @brief	초기화 상태와 파생 버퍼를 해제합니다.
		void cleanUp();

		/// @brief	demons 반복을 수행합니다. initialize() 후에 호출해야 합니다.
		void run();

	public:
		/// @brief	최종 변위장 u 를 반환합니다(finest 레벨 격자).
		///			규약: `rgImageWarpDeformationField(moving, u, out)` 이 out 을 fixed 프레임에 정렬합니다.
		DeformationFieldPointer getDisplacementField() const;

		///-------------------------------------------------------------------------------------------
		/// @brief	다른 정합 facade 와 동일한 표준 결과 객체(@ref RegistrationResult)를 반환합니다.
		/// @details
		///		@ref ImageRegistration / @ref PointSetRegistration / @ref PointSetNonRigidRegistration 과
		///		같은 방식으로, **최적(결과) 변환의 표준 획득 경로는 `getResult()->getTransform()`** 입니다.
		///		이 접근자는 @ref PointSetNonRigidRegistration 의 비강체 선례를 미러합니다:
		///		- `getResult()->getTransform()` 은 @ref getTransform 과 **동일 산출물**인
		///		  @ref DisplacementFieldTransform (fixed->moving, `T(x) = x + field(x)`; #424 negate 규약)의
		///		  복사본입니다.
		///		- `getResult()->hasPoseMatrix()` 는 false 입니다(비강체라 pose matrix 를 노출하지 않음).
		///		- `getResult()->getCorrespondenceDirectionUsed()` 는 @c FixedToMoving 로 고정됩니다.
		///		- 이력은 레벨별 MSE 를 coarse->fine 으로 이어붙인 값이며(`getValue(i)`),
		///		  `numOfIteration()` 은 전체 demons 반복 수, `getBestCost()` 는 최종 MSE 입니다.
		///		  변위장은 파라미터를 노출하지 않으므로 `getPosition(i)` 는 반복 인덱스 placeholder 이고
		///		  `getTransformAtIteration(i)` 는 지원하지 않습니다(CPD 와 동일한 제약).
		///
		///		다른 facade 관례와 동일하게 run() 이후에만 유효한 결과가 채워집니다. run() 전에 얻은
		///		결과 객체는 transform 이 비어 있어 `getResult()->getTransform()` 이 null 을 돌려줍니다.
		///
		///		@note	@ref cleanUp() 은 결과 객체를 리셋하지 않으므로, cleanUp() 후에도 이 접근자는 직전
		///		run() 의 결과를 계속 유지합니다(동작 변경 최소화 — 명시적으로 리셋하지 않습니다).
		typename RegistrationResult<Dim>::Pointer getResult() const;

		/// @brief	최종 변위장을 감싼 Transform(fixed->moving, `T(x) = x + field(x)`)을 반환합니다.
		/// @details
		///		@ref getDisplacementField 규약(`rgImageWarpDeformationField(moving, u, out)` 이 out 을
		///		fixed 프레임에 정렬; 즉 `T = x - u`)과 부호가 반대이므로, 이 접근자는 변위장을 @b 1회
		///		negate 한 복사본으로 @ref DisplacementFieldTransform 을 만듭니다. 따라서 반환 Transform 의
		///		`transformImage(moving)`(NegatedDisplacement 기본 모드)은 @ref getWarpedMovingImage 와
		///		동일한 정렬 결과를 냅니다(원본 강도 기준; 히스토그램 매칭은 반영하지 않음).
		///
		///		이는 표준 결과 경로 `getResult()->getTransform()` 과 @b 동일 산출물을 주는 편의 접근자입니다
		///		(내부적으로 같은 negate 규약을 공유합니다). 다른 정합과 코드를 통일하려면 `getResult()`
		///		경로를 쓰고, Demons 만 다룰 때는 이 접근자를 써도 됩니다.
		///
		///		@ref getDisplacementField 는 내부 필드를 공유하지만, 이 접근자는 호출마다 negate 한 @b 새
		///		복사본을 만들어 넘깁니다(계약이 다름). run() 이후에만 유효하며, 그 전에 호출하면 예외를 던집니다.
		std::shared_ptr<TransformBase<Dim, Dim>> getTransform() const;

		/// @brief	최종 변위장으로 warp 된 moving 이미지(fixed 프레임)를 반환합니다.
		/// @details
		///		@ref setHistogramMatchingEnabled 가 true 이면 fixed 히스토그램에 매칭된 moving 을 warp 한
		///		결과를 돌려줍니다(원본 강도가 아님). 원본 강도로 warp 하려면 원본 moving 과
		///		@ref getDisplacementField 를 @ref rgImageWarpDeformationField 에 직접 넣으십시오.
		ImagePointer getWarpedMovingImage() const;

		/// @brief	최종(finest) 레벨이 tolerance 로 종료했으면 true.
		bool converged() const;

		/// @brief	최종(finest) 레벨의 정지 사유.
		StopReason getStopReason() const;

		/// @brief	해당 레벨에서 수행한 반복 수. level 0 = finest.
		uint getNumOfIterations(uint level) const;

		/// @brief	해당 레벨의 MSE 이력(반복별). level 0 = finest.
		std::vector<double> getValueHistory(uint level) const;

		/// @brief	실제 사용한 레벨 수.
		uint numOfLevels() const;

	public:
		///-------------------------------------------------------------------------------------------
		/// @brief	변위장을 성분별 분리 가우시안(reflect border)으로 in-place 평활합니다(유틸리티).
		/// @details
		///		σ 는 voxel(index) 단위입니다. σ <= 0 이면 아무 것도 하지 않습니다. 성분 blur 의 입출력
		///		버퍼는 별칭(aliasing)하지 않습니다(3D 분리 컨볼루션이 output 을 staging 으로 쓰기 때문).
		static void smoothDisplacementField(DeformationFieldType* field, float sigmaVoxel);

	protected:
		DemonsRegistration();

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		DemonsRegistration(const DemonsRegistration& rhs) = delete;
		DemonsRegistration& operator=(const DemonsRegistration& rhs) = delete;

	private:
		std::unique_ptr<DemonsRegistrationImpl<Dim>> m_impl;
	};
}
