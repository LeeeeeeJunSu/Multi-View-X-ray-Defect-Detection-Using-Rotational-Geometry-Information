#pragma once



namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRAD_API PhotonStarvationCorrection
		{
		public:
			static void execute(Image<T, 2>* transmissionImage, float AirLevel, float factor, Image<T, 2>* output, ScratchBuffer<T, 2>* scratchBuffer, Stream* s = nullptr);
		};
	}
}

template <typename T>
void rgPhotonStarvationCorrection(rg::Image<T, 2>* transmissionImage, float AirLevel, float factor, rg::Image<T, 2>* output, rg::Stream* s = nullptr)
{rg::rad::PhotonStarvationCorrection<T>::execute(transmissionImage, AirLevel, factor, output, s);}


template <typename T>
void rgPhotonStarvationCorrection(rg::Image<T, 2>* transmissionImage, float AirLevel, float factor, rg::Image<T, 2>* output, rg::ScratchBuffer<T, 2>* scratchBuffer, rg::Stream* s = nullptr)
{rg::rad::PhotonStarvationCorrection<T>::execute(transmissionImage, AirLevel, factor, output, scratchBuffer, s);}