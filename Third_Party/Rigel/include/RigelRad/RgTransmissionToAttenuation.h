#pragma once




namespace rg
{
	namespace rad
	{
		template <typename InputPixelType, typename OutputPixelType>
		class RIGELRAD_API TransmissionToAttenuation
		{
		public:
			static void execute(Image<InputPixelType, 2>* transmissionImage, Image<OutputPixelType, 2>* attenuationImage, Stream* s = nullptr);
		};
	}
}



template <typename InputPixelType, typename OutputPixelType>
inline void rgTransmissionToAttenuation(rg::Image<InputPixelType, 2>* transmissionImage, rg::Image<OutputPixelType, 2>* attenuationImage, rg::Stream* s = nullptr)
{
	rg::rad::TransmissionToAttenuation<InputPixelType, OutputPixelType>::execute(transmissionImage, attenuationImage, s);
}

template <typename InputPixelType>
inline typename rg::Image<float, 2>::Pointer rgTransmissionToAttenuation(rg::Image<InputPixelType, 2>* transmissionImage, rg::Stream* s = nullptr)
{
	typename rg::Image<float, 2>::Pointer attenuationImage = rg::Image<float, 2>::New(transmissionImage->getMemType(), transmissionImage->getSize(), transmissionImage->getDeviceID());
	rg::rad::TransmissionToAttenuation<InputPixelType, float>::execute(transmissionImage, attenuationImage.get(), s);
	return attenuationImage;
}