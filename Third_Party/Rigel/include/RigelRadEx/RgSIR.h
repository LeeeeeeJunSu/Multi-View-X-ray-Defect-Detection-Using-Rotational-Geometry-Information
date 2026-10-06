#pragma once
#include "RgIterativeReconstruction.h"

namespace internals
{
	template <typename T> class ReconEngineGroup;
}




namespace rg
{
	namespace rad
	{
		/**
		 * @ingroup RadClass
		 * @class SIR
		 * @brief Statistical Iterative Reconstruction(SIR)을 수행하는 클래스입니다.
		 *
		 * SIR 클래스는 IterativeReconstruction의 확장으로, 통계적 모델 기반의 반복적 재구성 기법을 구현합니다.
		 * 이 클래스는 Regularization 기법과 λ(람다) 파라미터를 통해 재구성 결과의 품질과 안정성을 조정할 수 있습니다.
		 * 통계적 노이즈 감소 및 향상된 영상 품질이 요구되는 경우에 효과적으로 사용됩니다.
		 *
		 * @tparam T 재구성 데이터의 타입
		 */
		template <typename T>
		class RIGELRADEX_API SIR : public IterativeReconstruction<T>
		{
		public:
			using Self = SIR<T>;
			using Pointer = std::shared_ptr<Self>;
			using SuperClass = IterativeReconstruction<T>;
			rgClassNameMacro(SIR);
			rgNewMacro(Self);

		public:
			using Image3DPtr = SuperClass::Image3DPtr;
			using VolumeListPtr = SuperClass::VolumeListPtr;

		public:
			/**
			 * @brief 소멸자
			 */
			virtual ~SIR();

		public:
			/**
			 * @brief 현재 Regularization 타입을 반환합니다.
			 * @return Regularization 타입
			 */
			RegularizationType getRegularizationType() const;

			/**
			 * @brief Regularization 타입을 설정합니다.
			 *
			 * Regularization은 재구성 과정에서 노이즈를 줄이고 안정성을 높이는 데 사용됩니다.
			 * 특히, 반복적 재구성에서 발생할 수 있는 Oscillation 현상을 억제하여
			 * 결과 품질을 더욱 안정적으로 유지합니다. 적절한 Regularization 타입을
			 * 선택하여 영상 품질을 최적화할 수 있습니다.
			 *
			 * @param val 설정할 Regularization 타입
			 */
			void setRegularizationType(RegularizationType val);

			/**
			 * @brief 현재 설정된 λ(람다) 값을 반환합니다.
			 *
			 * λ는 Regularization의 강도를 제어하며, 영상의 매끄러움과 디테일 보존 간의
			 * 균형을 조절합니다.
			 *
			 * @return 설정된 λ 값
			 */
			float getLambda() const;

			/**
			 * @brief λ(람다) 값을 설정합니다.
			 *
			 * λ 값을 증가시키면 노이즈 감소 효과가 커지지만, 디테일이 손실될 수 있습니다.
			 * 반대로 λ 값을 줄이면 디테일이 보존되지만, 노이즈가 증가할 수 있습니다.
			 * 또한, λ는 반복적 재구성 과정에서 발생할 수 있는 Oscillation 현상을
			 * 효과적으로 억제하는 역할을 합니다. 적절한 값을 설정하여 영상 품질을
			 * 최적화하십시오.
			 *
			 * @param val 설정할 λ 값
			 */
			void setLambda(float val);

			/**
			 * @brief Huber 정규화의 에지 임계 δ 를 반환합니다 (기본 0.001).
			 * @return 설정된 δ 값 (재구성 값 단위)
			 */
			float getDelta() const;

			/**
			 * @brief Huber 정규화의 에지 임계 δ 를 설정합니다 (RegularizationType::Huber 에서만 사용).
			 *
			 * 이웃 voxel 차이 |Δ| 가 δ 이하이면 잡음으로 보고 평활, 초과이면 에지로 보고 보존합니다.
			 * 단위는 재구성 값(감쇠 계수 μ)과 같습니다. Quadratic/TotalVariation 에서는 무시됩니다.
			 *
			 * @param val 설정할 δ 값
			 */
			void setDelta(float val);

			/**
			 * @brief 데이터 항 분모 B[1] 의 평균값 (읽기 전용, 진단용).
			 *
			 * 사용자가 설정하는 값이 아니라 execute() 중 iter0/subset0 에서 자동 계산된다.
			 * setLambda 의 [0,1] 값을 실제 penalty 세기로 환산할 때 스케일 기준으로 쓰인다.
			 * execute() 이후에만 유효하다.
			 */
			double getDataTermDenominatorMean() const;

			/**
			 * @brief 뷰 윈도우 계층의 정적 절감 비율 (읽기 전용, 진단용).
			 *
			 * 헬리컬 기하 + multi-pass 경로에서 z-슬랩 기여 창 밖이라 스킵된 (pass×뷰) 비율입니다.
			 * execute() 이후에만 유효하며, 비헬리컬 기하나 single-pass 경로에서는 0 입니다.
			 */
			double getViewWindowSkipFraction() const;


			bool getSubsetSizeOptimization() const;
			void setSubsetSizeOptimization(bool val);


		public:
			void clipNegativeValuesOfFDKVolume();
			void offsetNegativeValuesOfFDKVolume();

		protected:
			ReconReportPtr reconstruction(Image3DPtr projectionStack, VolumeListPtr volList, internals::ReconstructionProgress& progress, Win32Event& stopEvent) override;

			IVolumeSinkCallback<T>* getFdkCompletedEventHandler(bool initialize) override;

		protected:
			SIR();
			SIR(const SIR& rhs) = delete;
			SIR& operator=(const SIR& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}