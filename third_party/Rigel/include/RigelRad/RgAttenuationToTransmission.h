#pragma once

namespace rg
{
	namespace rad
	{
		template <typename InputPixelType, typename OutputPixelType>
		class RIGELRAD_API AttenuationToTransmission
		{
		public:
			static void execute(Image<InputPixelType, 2>* attenuationImage, Image<OutputPixelType, 2>* transmissionImage, Stream* s = nullptr);
		};
	}
}


template <typename InputPixelType, typename OutputPixelType>
inline void rgAttenuationToTransmission(rg::Image<InputPixelType, 2>* attenuationImage, rg::Image<OutputPixelType, 2>* transmissionImage, rg::Stream* s = nullptr)
{
	rg::rad::AttenuationToTransmission<InputPixelType, OutputPixelType>::execute(attenuationImage, transmissionImage, s);
}