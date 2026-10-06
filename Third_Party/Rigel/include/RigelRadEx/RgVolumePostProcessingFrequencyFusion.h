#pragma once
#include "RgIVolumePostProcessing.h"





namespace rg
{
	namespace rad
	{
		template <typename InternalType>
		class RIGELRADEX_API VolumePostProcessingFrequencyFusion : public IVolumePostProcessing<InternalType>
		{
		public:
			using Self = VolumePostProcessingFrequencyFusion<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(VolumePostProcessingFrequencyFusion);
			rgNewMacro(Self);

		public:
			virtual ~VolumePostProcessingFrequencyFusion();

		public:
			IterativeReconPostProcessingAlgorithm getAlgorithm() const;
			void setAlgorithm(IterativeReconPostProcessingAlgorithm val);

			float getFDKIntensityScale() const;
			void setFDKIntensityScale(float val);

			float getFilterIntensity() const;
			void setFilterIntensity(float val);

			void setInitialVolume(typename VolumeList<InternalType>::Pointer val);

		public:
			void execute(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams) override;

		private:
			void detail_enhancement(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams);
			void fdk_high_freq_fusion(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams);
			void fdk_mixing(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams);

		private:
			VolumePostProcessingFrequencyFusion();

		private:
			IterativeReconPostProcessingAlgorithm m_algorithm;
			float m_FdkIntensityScale;
			float m_filterIntensity;
			typename VolumeList<InternalType>::Pointer m_initialHostVolList;
		};
	}
}
