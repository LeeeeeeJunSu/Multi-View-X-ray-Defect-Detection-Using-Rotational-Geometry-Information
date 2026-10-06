#pragma once




namespace rg
{
	namespace rad
	{
		template <typename RawPixelType, typename OutputPixelType>
		class RIGELRAD_API RawToTransmission
		{
		public:
			static void execute(Image<RawPixelType, 2>* rawImage, Image<RawPixelType, 2>* offset, Image<RawPixelType, 2>* airraw, Image<OutputPixelType, 2>* transmissionImage);
			static void execute(Image<RawPixelType, 2>* raw_sinogram, Image<RawPixelType, 1>* offset, Image<RawPixelType, 1>* airraw, Image<OutputPixelType, 2>* transmissionImage);
			static void execute(Image<RawPixelType, 2>* rawImage, float offset, float airraw, Image<OutputPixelType, 2>* transmissionImage);
		};
	}
}




template <typename RawPixelType, typename OutputPixelType>
void rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw, rg::Image<OutputPixelType, 2>* transmissionImage)
{
	rg::rad::RawToTransmission<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, transmissionImage);
}

template <typename RawPixelType, typename OutputPixelType>
void rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 1>* offset, rg::Image<RawPixelType, 1>* airraw, rg::Image<OutputPixelType, 2>* transmissionImage)
{
	rg::rad::RawToTransmission<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, transmissionImage);
}

template <typename RawPixelType, typename OutputPixelType>
void rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, float offset, float airraw, rg::Image<OutputPixelType, 2>* transmissionImage)
{
	rg::rad::RawToTransmission<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, transmissionImage);
}





template <typename RawPixelType>
RgImage2usPtr rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw)
{
	typename rg::Image<ushort, 2>::Pointer transmissionImage = rg::Image<ushort, 2>::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToTransmission<RawPixelType, ushort>::execute(rawImage, offset, airraw, transmissionImage.get());
	return transmissionImage;
}

template <typename RawPixelType>
RgImage2usPtr rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 1>* offset, rg::Image<RawPixelType, 1>* airraw)
{
	typename rg::Image<ushort, 2>::Pointer transmissionImage = rg::Image<ushort, 2>::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToTransmission<RawPixelType, ushort>::execute(rawImage, offset, airraw, transmissionImage.get());
	return transmissionImage;
}

template <typename RawPixelType>
RgImage2usPtr rgRawToTransmission(rg::Image<RawPixelType, 2>* rawImage, float offset, float airraw)
{
	typename rg::Image<ushort, 2>::Pointer transmissionImage = rg::Image<ushort, 2>::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToTransmission<RawPixelType, ushort>::execute(rawImage, offset, airraw, transmissionImage.get());
	return transmissionImage;
}




