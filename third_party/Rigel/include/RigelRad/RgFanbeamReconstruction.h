#pragma once
#include "RigelCore/RgImage.h"
#include "RgFanbeamGeometry.h"
#include "RgRadDef.h"


namespace rg
{
	namespace rad
	{
		/**
		 * @ingroup RadEnum
		 * @brief Fan-beam 2D 재구성 방법입니다.
		 */
		enum class FanbeamReconstructionMethod
		{
			FBP, ///< 투영 영역 ramp filtering 후 역투영합니다.
			BPF  ///< 미분 역투영 후 유한 Hilbert 역변환합니다.
		};

		/**
		 * @ingroup RadClass
		 * @brief Fan-beam sinogram으로부터 2D slice를 재구성합니다.
		 *
		 * @details FBP와 Noo-Clackdoyle-Pack의 two-step Hilbert BPF를 런타임에
		 * 선택합니다. FBP는 기존 RigelRad의 fan-beam weighting, ramp filtering,
		 * pixel-driven backprojection을 사용합니다. BPF는 현재 중심 정렬된 등간격
		 * 360도 equilinear fan-beam geometry와 축 정렬된 slice를 지원합니다. BPF의
		 * 유한 Hilbert 구간은 출력 slice 경계이며, 객체가 그 경계 밖에서 0이라는
		 * support 조건과 각 Hilbert line의 projection consistency로 적분상수를 정합니다.
		 * Truncation 데이터에서는 region A 안에 있고 해당 수직 Hilbert line이 region B를
		 * 만나지 않는 ROI만 정확한 복원 대상입니다. 입력 영상은 attenuation sinogram이어야 합니다.
		 *
		 * @code{.cpp}
		 * auto reconstruction = rg::rad::FanbeamReconstruction::New();
		 * reconstruction->setMethod(rg::rad::FanbeamReconstructionMethod::BPF);
		 * reconstruction->execute(sinogram.get(), geometry.get(), slice.get());
		 * @endcode
		 */
		class RIGELRAD_API FanbeamReconstruction : public Object
		{
		public:
			using Self = FanbeamReconstruction; ///< 현재 클래스 형식입니다.
			using Pointer = std::shared_ptr<Self>; ///< 공유 소유 포인터 형식입니다.
			rgClassNameMacro(FanbeamReconstruction);
			rgNewMacro(Self);

		public:
			/** @brief 객체를 소멸합니다. */
			virtual ~FanbeamReconstruction();

			/**
			 * @brief 재구성 방법을 설정합니다.
			 * @param method 사용할 FBP 또는 BPF 방법입니다.
			 */
			void setMethod(FanbeamReconstructionMethod method);

			/**
			 * @brief 현재 재구성 방법을 반환합니다.
			 * @return 설정된 재구성 방법입니다.
			 */
			FanbeamReconstructionMethod getMethod() const;

			/**
			 * @brief FBP에 사용할 ramp filter를 설정합니다.
			 * @param filterType ramp filter 종류입니다. BPF에는 적용되지 않습니다.
			 */
			void setRampFilterType(RampFilterType filterType);

			/**
			 * @brief 현재 FBP ramp filter를 반환합니다.
			 * @return 설정된 ramp filter 종류입니다.
			 */
			RampFilterType getRampFilterType() const;

			/**
			 * @brief FBP ramp filter의 정규화 차단 주파수를 설정합니다.
			 * @param cutoffFrequency 0보다 크고 1 이하인 차단 주파수입니다.
			 */
			void setRampFilterCutoffFrequency(float cutoffFrequency);

			/**
			 * @brief 현재 FBP ramp filter 차단 주파수를 반환합니다.
			 * @return 정규화 차단 주파수입니다.
			 */
			float getRampFilterCutoffFrequency() const;

			/**
			 * @brief attenuation sinogram을 2D slice로 재구성합니다.
			 * @param sinogram detector coordinate가 첫 번째 축인 입력 sinogram입니다.
			 * @param geometry sinogram 각 행과 일대일 대응하는 fan-beam geometry입니다.
			 * @param outputSlice 호출자가 할당하고 위치 정보를 설정한 출력 slice입니다.
			 * @throw InvalidArgument 입력 크기 또는 BPF geometry/support 조건이 맞지 않으면 발생합니다.
			 */
			void execute(Image<float, 2>* sinogram, FanbeamGeometry* geometry,
				Image<float, 2>* outputSlice) const;

		private:
			FanbeamReconstruction();

		private:
			FanbeamReconstructionMethod m_method;
			RampFilterType m_rampFilterType;
			float m_rampFilterCutoffFrequency;
		};
	}
}
