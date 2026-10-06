#pragma once
#include "RigelCore/RgVectorX.h"
#include "RigelCore/RgPointSet.h"
#include "RgRegistrationResult.h"
#include "RigelRegistration/RgRegistrationDef.h"


namespace rg
{
	template <typename T, uint InputDim, uint OutputDim>
	class Transform;

	template <uint Dim>
	class PointSetNonRigidRegistrationImpl;

	///-----------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	비강체 점집합 정합.
	/// @details
	///		BGA/기판 휨(warpage)처럼 "전역 similarity + 완만한 국소 변형"인 측정 격자를 위해
	///		변위장을 직접 추정합니다. 결과 변환은 @ref GaussianDisplacementFieldTransform 입니다.
	///
	///		@b 점집합_역할 (중요):
	///		- @b fixed = **변형되는 쪽**입니다(제어점이 여기서 나옵니다).
	///		- @b moving = 변형되지 않는 목표 점집합입니다.
	///
	///		이 배치는 Rigel 의 결과 노출 규약 `getResult()->getTransform()` 이 fixed->moving
	///		이라는 계약을 **역변환 없이** 성립시키기 위한 것입니다. 이 변위장은 닫힌 형식
	///		역변환이 없으므로 반대로 두면 결과 변환을 노출할 방법이 없습니다.
	///
	///		@b 대응_방향_규약: `getResult()->getCorrespondenceDirectionUsed()` 는 기본값
	///		@c FixedToMoving 로 **의도적으로 고정**합니다. @c MovingToFixed 면 시각화가
	///		`getInverseTransform()` 을 호출하는데 변위장은 이를 제공할 수 없어(nullptr) fixed 점이
	///		미변환 상태로 렌더되는 오해를 부릅니다. 기본값 의존이 아니라 고정된 설계 결정입니다.
	///
	///		@b 비지원 (@ref PointSetRegistration 의 선형 전용 기능):
	///		poseMatrix(선형 아님), bounds/multi-start/centroid 초기화, 공분산 추정.
	///		점집합 그래픽스(@c rgBuildPointSetRegistrationGraphics)와 이미지 오버레이
	///		(@c rgBuildImageRegistrationOverlay)는 정상 동작합니다 - 변위장도 float 2D 변환
	///		인터페이스를 구현하므로 워프됩니다. 오버레이는 결과의 @c getImageWarpTransform() 을
	///		쓰므로 초기 선형변환을 주입한 경우에도 그 성분이 반영됩니다.
	///
	/// @tparam	Dim	점집합 차원 (2 또는 3).
	template <uint Dim>
	class RIGELREGISTRATION_API PointSetNonRigidRegistration : public Object
	{
	public:
		using Self = PointSetNonRigidRegistration;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(PointSetNonRigidRegistration);

	public:
		using PointValueType = float;
		using PointSetType = PointSet<PointValueType, Dim>;
		using PointSetPointer = typename PointSetType::Pointer;
		using TransformType = Transform<float, Dim, Dim>;
		using TransformPointer = std::shared_ptr<TransformType>;

	public:
		virtual ~PointSetNonRigidRegistration();

	public:
		/// @brief	fixed(변형되는 쪽) 점집합을 설정합니다.
		///			제어점 개수가 여기서 결정되며 getMaxControlPoints() 이하여야 합니다.
		void setFixedPointSet(PointSetPointer val);
		PointSetPointer getFixedPointSet() const;

		/// @brief	moving(목표) 점집합을 설정합니다.
		void setMovingPointSet(PointSetPointer val);
		PointSetPointer getMovingPointSet() const;

	public:
		/// @brief	커널 폭 beta (정규화 좌표계 기준). 기본 2.0, > 0.
		void setBeta(float val);
		float getBeta() const;

		/// @brief	변위장 평활 정칙화 lambda (정규화 좌표계 기준). 기본 3.0, > 0.
		void setLambda(float val);
		float getLambda() const;

		/// @brief	이상치 비율 w. 기본 0.0, [0, 1).
		void setOutlierWeight(float val);
		float getOutlierWeight() const;

		/// @brief	최대 반복 수. 기본 200, > 0.
		void setMaxIteration(uint val);
		uint getMaxIteration() const;

		/// @brief	종료 판정 tolerance(수렴 지표의 상대 변화). 기본 1e-8, > 0.
		void setTolerance(double val);
		double getTolerance() const;

		/// @brief	제어점 수 상한. 기본 2000. 내부 계산량이 제어점 수에 민감하므로 두는 가드입니다.
		void setMaxControlPoints(size_t val);
		size_t getMaxControlPoints() const;

	public:
		///-------------------------------------------------------------------------------------------
		/// @brief	전역 선형 정합 결과를 초기 변환으로 주입합니다(선택).
		/// @details
		///		주입한 변환을 fixed 점집합에 먼저 적용한 뒤 그 결과를 변형 대상으로 씁니다.
		///		즉 "전역 similarity 로 대충 맞춘 뒤 잔여 휨만 비강체 정합으로" 라는 2 단 흐름을 사용자가
		///		직접 구성할 수 있게 합니다. **자동 연쇄는 하지 않습니다** - 선형 정합을 내부에서
		///		돌리지 않고, 사용자가 넘긴 변환만 사용합니다.
		///
		///		주의: 결과 변환(@c getResult()->getTransform())은 **주입한 초기 변환을 포함하지
		///		않은** 순수 변위장입니다. 원본 fixed 점에서 최종 위치를 얻으려면 초기 변환을 먼저
		///		적용하십시오. 최종 변형 점집합은 @c getTransformedFixedPointSet() 으로 바로 얻을
		///		수 있습니다.
		///
		/// @param	val	fixed 점집합에 적용할 초기 변환. nullptr 이면 주입하지 않습니다.
		void setInitialTransform(TransformPointer val);
		TransformPointer getInitialTransform() const;

	public:
		/// @brief	정합을 준비합니다. fixed 점집합과 파라미터가 모두 설정된 뒤 호출합니다.
		void initialize();

		/// @brief	initialize() 가 완료되었는지 반환합니다.
		bool initialized() const;

		/// @brief	초기화 상태와 파생 버퍼를 해제합니다.
		void cleanUp();

		/// @brief	정합을 수행합니다. initialize() 후에 호출해야 합니다.
		void run();

		/// @brief	moving 점집합을 지정하고 곧바로 수행하는 편의 오버로드입니다.
		void run(PointSetPointer movingPointSet);

		/// @brief	다른 정합 facade 와 동일한 표준 결과 객체를 반환합니다.
		/// @details
		///		**최적 변환의 표준 획득 경로는 `getResult()->getTransform()`** 입니다. 이 경로는 **초기
		///		선형 변환을 포함하지 않은 순수 변위장**(@ref GaussianDisplacementFieldTransform)을 돌려줍니다.
		///
		///		@b 두_결과_접근자의_선택_기준:
		///		- @c getResult()->getTransform() : 초기 변환을 뺀 **순수 변위장**. 변위장 자체(잔여 휨)만
		///		  필요하거나, 초기 변환을 별도로 관리/합성할 때 씁니다. 초기 변환을 주입하지 않았다면 이 값이
		///		  곧 최종 변환입니다.
		///		- @ref getImageWarpTransform : 순수 변위장 복사본에 **주입한 초기 선형변환을 pre-transform
		///		  으로 합성**한 변환. 원본 fixed 격자의 이미지를 곧바로 warp 할 때(=초기 선형변환까지 반영해야
		///		  올바른 정렬) 씁니다.
		///		초기 변환을 주입하지 않았다면 두 접근자는 같은 순수 변위장을 돌려줍니다.
		///
		///		같은 합성본은 결과 객체에도 실려 있어 @c getResult()->getImageWarpTransform() 으로 얻을 수
		///		있습니다. 결과만 받는 소비자(@c rgBuildImageRegistrationOverlay 등)는 그 접근자를 쓰므로
		///		초기 선형변환이 빠지지 않습니다.
		typename RegistrationResult<Dim>::Pointer getResult() const;

	public:
		///-------------------------------------------------------------------------------------------
		/// @brief	변형된 fixed 점집합을 반환합니다.
		///			초기 변환을 주입했다면 그것까지 반영된 최종 위치입니다.
		PointSetPointer getTransformedFixedPointSet() const;

		///-------------------------------------------------------------------------------------------
		/// @brief	이미지 warp 에 바로 쓸 수 있는 변환을 반환합니다(변위장 복사본 + 초기변환 합성).
		/// @details
		///		@b 선택_기준: 순수 변위장(잔여 휨)만 필요하면 표준 경로 @c getResult()->getTransform() 을,
		///		원본 fixed 격자 이미지를 곧바로 warp 하려면(초기 선형변환까지 반영) 이 접근자를 씁니다.
		///
		///		@c getResult()->getTransform() 은 **초기 변환을 포함하지 않은 순수 변위장**이라는
		///		계약을 유지합니다(불변). 반면 이미지는 원본 fixed 격자에 있으므로 초기 선형변환까지
		///		반영해야 올바르게 warp 됩니다. 이 접근자는 결과 변위장의 **복사본**에 주입한 초기
		///		선형변환을 pre-transform 행렬로 세팅해 초기 선형변환과 변위장을 합성한 변환을 돌려줍니다.
		///		그 변환의 @c transformImage() 로 moving 이미지를 fixed 격자로 되끌어올 수 있습니다.
		///
		///		초기 변환이 행렬 기반 선형(@ref MatrixBasedTransform)이 아니면 예외를 던집니다
		///		(조용한 오동작 방지). 초기 변환을 주입하지 않았다면 순수 변위장 복사본을 돌려줍니다.
		///		@c run() 이 완료된 뒤에 호출해야 합니다.
		///
		///		합성 자체는 @c run() 이 수행해 결과에 실어 두며, 이 접근자는 그것을 concrete 타입으로
		///		노출합니다. 결과 객체만 가진 코드는 @c getResult()->getImageWarpTransform() 을 쓰십시오.
		TransformPointer getImageWarpTransform() const;

		/// @brief	내부 선형 시스템 풀이가 실패해 lambda 를 올려 재시도한 총 횟수.
		///			0 이 아니면 문제가 수치적으로 빡빡하다는 신호입니다(lambda/beta 상향 검토).
		uint getLambdaEscalationCount() const;

		/// @brief	종료 시점의 수렴 지표 값 (정규화 좌표계 기준).
		double getFinalSigmaSquared() const;

		/// @brief	tolerance 로 종료했으면 true, maxIteration 소진이면 false.
		bool converged() const;

	protected:
		PointSetNonRigidRegistration();

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		PointSetNonRigidRegistration(const PointSetNonRigidRegistration& rhs) = delete;
		PointSetNonRigidRegistration& operator=(const PointSetNonRigidRegistration& rhs) = delete;

	private:
		std::unique_ptr<PointSetNonRigidRegistrationImpl<Dim>> m_impl;
	};
}
