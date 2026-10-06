#pragma once
#include "RgIVolumePostProcessing.h"
#include "RigelImageProcessing/RgImageNLMDenoising.h"


namespace rg
{
	namespace rad
	{
		template <typename InternalType>
		class RIGELRADEX_API VolumePostProcessingNLM : public IVolumePostProcessing<InternalType>
		{
		public:
			using Self = VolumePostProcessingNLM<InternalType>;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(VolumePostProcessingNLM);
			rgNewMacro(Self);

		public:
			virtual ~VolumePostProcessingNLM();

		public:
			float getNoiseLevel() const;
			void setNoiseLevel(float val);
			float getFilterIntensity() const;
			void setFilterIntensity(float val);
			rg::NLMWindowSize getWinSize() const;
			void setWinSize(rg::NLMWindowSize val);

		public:
			void execute(typename VolumeList<InternalType>::Pointer gpuVolList, StreamPtr* streams, uint numOfStreams) override;

		private:
			void internal_execute(rg::Image<InternalType, 3>* volume, StreamPtr* streams, uint numOfStreams);

		private:
			VolumePostProcessingNLM();

		private:
			float NoiseLevel;
			float FilterIntensity;
			rg::NLMWindowSize WinSize;
		};
	}
}
