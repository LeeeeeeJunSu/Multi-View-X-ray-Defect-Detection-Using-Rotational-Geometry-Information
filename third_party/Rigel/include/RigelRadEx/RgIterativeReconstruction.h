#pragma once
#include "RigelRadEx/RgRecon.h"
#include "RigelRadEx/RgFDK.h"



namespace internals
{
	class ReconstructionProgress;
}

/**
 * @namespace rg::rad
 * CT 재구성 및 관련 작업을 위한 클래스와 함수들을 포함하는 네임스페이스입니다.
 */
namespace rg
{
	namespace rad
	{
		/**
		 * @ingroup RadClass
		 * @class IterativeReconstruction
		 * @brief 반복적 재구성을 수행하기 위한 기본 클래스입니다.
		 *
		 * 이 클래스는 Algebraic Iterative Reconstruction, Statistical Iterative Reconstruction 등의
		 * 구체적인 반복적 재구성 알고리즘을 구현하기 위한 상위 클래스입니다.
		 * 적절한 파라미터를 통해 반복적 재구성을 수행하면, FDK(Feldkamp-Davis-Kress) 알고리즘보다
		 * 높은 품질의 결과를 얻을 수 있습니다. 다만, 반복적 재구성은 계산량이 많아 더 긴 시간이
		 * 소요될 수 있습니다. 따라서, 성능과 품질 간의 균형을 고려하여 파라미터를 설정하는 것이 중요합니다.
		 *
		 * @tparam T 재구성 데이터의 타입
		 */
		template <typename T>
		class RIGELRADEX_API IterativeReconstruction : public Recon<T>
		{
		public:
			using Self = IterativeReconstruction;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(IterativeReconstruction);
			using VolumeListPtr = typename rg::rad::VolumeList<T>::Pointer;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;

		public:
			/**
			 * @brief 소멸자
			 */
			virtual ~IterativeReconstruction();

		public:
			/**
			 * @brief 현재 설정된 반복 횟수를 반환합니다.
			 *
			 * 반복적 재구성의 주요 파라미터 중 하나로, 반복 횟수는 결과 품질에 큰 영향을 미칩니다.
			 * 적절한 반복 횟수를 설정하지 않으면 예상치 못한 품질 문제가 발생할 수 있습니다.
			 * 반복 횟수가 많을 경우, Regularization 없이 수행하면 잡음이 증가할 수 있으며,
			 * 반복 횟수가 적을 경우에는 세부사항 복원이 부족하여 흐릿한 이미지를 생성할 수 있습니다.
			 *
			 * @return 반복 횟수
			 */
			int getNumberOfIteration() const;

			/**
			 * @brief 반복 횟수를 설정합니다.
			 *
			 * 적절한 반복 횟수를 설정하면, 영상의 세부사항을 복원하면서 잡음을 최소화할 수 있습니다.
			 * 반복 횟수가 과도하게 많으면 결과 영상의 잡음이 증가할 수 있고,
			 * 반복 횟수가 너무 적으면 복원이 충분히 이루어지지 않아 흐릿한 이미지를 생성할 수 있습니다.
			 * Regularization 기법과 함께 적절한 값을 설정하는 것이 권장됩니다.
			 *
			 * @param val 설정할 반복 횟수
			 */
			void setNumberOfIteration(int val);

			/**
			 * @brief 현재 설정된 Subset의 개수를 반환합니다.
			 *
			 * 반복적 재구성을 수행할 때, Ordered Subset 기법을 사용하여 수렴 속도를 크게 증가시킬 수 있습니다.
			 * Subset의 크기는 수렴 속도와 안정성에 영향을 미칩니다. Subset 크기가 클수록 빠른 수렴을 보장하지만,
			 * 동시에 불안정성을 유발할 가능성도 있습니다.
			 *
			 * @return Subset의 개수
			 */
			int getNumberOfSubset() const;

			/**
			 * @brief Subset의 개수를 설정합니다.
			 *
			 * Ordered Subset 기법을 통해 수렴 속도를 조절할 수 있습니다. Subset 크기를 조정하여
			 * 재구성 과정의 효율성과 안정성을 관리할 수 있습니다. 큰 Subset 크기는 빠른 수렴을 가능하게
			 * 하지만 불안정성을 초래할 수 있으므로 적절한 값을 선택하는 것이 중요합니다.
			 *
			 * @param val 설정할 Subset의 개수
			 */
			void setNumberOfSubset(int val);

			/**
			 * @brief ROI 기반 재구성이 활성화되어 있는지 확인합니다.
			 *
			 * 일반적으로 반복적 재구성은 전체 볼륨에 대해 수행됩니다. 그러나 재구성하려는 영역이 전체를 포함하지 못하는 경우,
			 * (투영 영상에서의 Truncation 혹은 재구성 영역이 일부로 제한되는 경우) 결과 품질에 큰 영향을 미칠 수 있습니다.
			 * ROI 재구성 옵션을 활성화하여 왜곡을 줄이고 개선된 결과를 얻을 수 있습니다.
			 *
			 * @return ROI 기반 재구성 활성화 여부
			 */
			bool getRoiReconstruction() const;

			/**
			 * @brief ROI 기반 재구성 활성화 여부를 설정합니다.
			 *
			 * ROI 기반 재구성을 활성화하면, Truncation으로 인한 품질 저하를 완화하고
			 * 대상 영역에 대해 더 나은 재구성 결과를 제공할 수 있습니다. 이 옵션은
			 * 특정 부분 영역에서 재구성 정확도를 높이고 왜곡을 줄이는 데 유용합니다.
			 *
			 * @param val 활성화 여부 (true: 활성화, false: 비활성화)
			 */
			void setRoiReconstruction(bool val);


			rg::rad::ProjectionAlgorithmConstants getProjectionAlgorithm() const;

			void setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);

			/**
			 * @brief matched(전치) backprojection 사용 여부 (기본 false = 기존 보간형 BP).
			 *
			 * true 이고 ProjectionAlgorithm 이 DistanceDriven 이면 backprojection 에
			 * FP 의 정확한 adjoint 인 DistanceDrivenTranspose 를 사용한다.
			 * 다른 FP 알고리즘에서는 무시된다.
			 */
			bool getMatchedBackprojectionEnabled() const;

			void setMatchedBackprojectionEnabled(bool val);

			/**
			 * @brief 초기 FDK(Feldkamp-Davis-Kress) 재구성을 설정합니다.
			 *
			 * 반복 재구성 알고리즘은 초기값 설정에 따라 결과 품질과 수렴 속도가 크게 달라집니다.
			 * FDK를 초기값으로 설정하면, 더 빠르게 수렴하며, 높은 품질의 결과를 얻을 수 있습니다.
			 * FDK는 계산 효율성과 초기 데이터의 적합성을 제공하여 반복적 재구성 과정에서
			 * 안정적인 시작점을 제공합니다.
			 *
			 * @param val 설정할 FDK 객체
			 */
			void setInitialFDK(rg::rad::FDK<T>* val);

			/**
			 * @brief 현재 설정된 초기 FDK(Feldkamp-Davis-Kress) 재구성을 반환합니다.
			 *
			 * 초기 FDK 설정은 반복 재구성 과정의 시작점으로 사용됩니다. 적절한 FDK 초기값을 통해
			 * 재구성 과정의 품질과 성능을 극대화할 수 있습니다. 반환된 객체를 통해 초기값을 확인하거나
			 * 조정할 수 있습니다.
			 *
			 * @return 설정된 FDK 객체 포인터
			 */
			rg::rad::FDK<T>* getInitialFDK() const;

			/**
			 * @brief 반복 재구성의 초기 볼륨을 직접 주입합니다 (warm start).
			 *
			 * setInitialFDK 미설정(flat) 경로에서 1.0 균일 초기화 대신 이 볼륨을 초기값으로 사용합니다.
			 * HelicalFBP 결과를 헬리컬 SIR 의 초기값으로 넣는 등에 쓰입니다. nullptr(기본)이면 기존
			 * 균일 초기화가 유지됩니다. setInitialFDK 가 설정되면 FDK 초기화가 우선합니다.
			 *
			 * @param val 초기 볼륨 (sink 출력과 동일한 ImageInfo). host/GPU 무관.
			 */
			void setInitialVolume(Image3DPtr val);
			Image3DPtr getInitialVolume() const;

			void setPostProcessingAlgorithm(IterativeReconPostProcessingAlgorithm val);
			IterativeReconPostProcessingAlgorithm getPostProcessingAlgorithm() const;

			void setFDKIntensityScale(float val);
			float getFDKIntensityScale() const;

			void setFreqFusionIntensity(float val);
			float getFreqFusionIntensity() const;

		public:
			void setFixedNumberOfPass(int val); // Internal Use !!!
			int getFixedNumberOfPass() const; // Internal Use !!!

		protected:
			ReconReportPtr internal_execute(Win32Event& stopEvent) override;
			BackprojectionAlgorithmConstants getBackprojectionAlgorithm();

		protected:
			virtual ReconReportPtr reconstruction(Image3DPtr projectionStack,
				VolumeListPtr volList,
				internals::ReconstructionProgress& progress,
				Win32Event& stopEvent) = 0;

		protected:
			IterativeReconstruction();

		private:
			virtual IVolumeSinkCallback<T>* getFdkCompletedEventHandler(bool initialize) { return nullptr; };

		protected:
			internals::ReconParam<T>* m_reconParam;
			rg::rad::FDK<T>* m_initialFDK;
			Image3DPtr m_initialVolume;
			rg::float2 m_progressRange;
			bool m_shuffleIndex;
			bool m_roiReconstruction;
			int m_numOfIteration;
			int m_numOfSubset;
			int m_numOfFixedPass;
			bool m_enableFDKMixing;

			IterativeReconPostProcessingAlgorithm m_postProcAlgorithm;
			float m_fdkIntensityScale;
			float m_freqFusionIntensity;
			rg::rad::ProjectionAlgorithmConstants m_fp_algorithm;
			bool m_matchedBackprojection;
		};


	}
}
