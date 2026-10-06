///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLuminance.h

#pragma once


namespace rg
{
	enum class LuminanceType { CIE, LUMA, WARD, MEAN };


	template <typename T>
	class RIGELIMAGEPROCESSING_API MapLuminance
	{
	public:
		static void execute(RgImage2rgb* img, LuminanceType type, Image<T, 2>* output);

		static void execute(RgImage2rgba* img, LuminanceType type, Image<T, 2>* output);
	};
}



template <typename T>
void rgImageLuminance(RgImage2rgb* img, rg::LuminanceType type, rg::Image<T, 2>* output)
{
	rg::MapLuminance<T>::execute(img, type, output);
}


template <typename T>
void rgImageLuminance(RgImage2rgba* img, rg::LuminanceType type, rg::Image<T, 2>* output)
{
	rg::MapLuminance<T>::execute(img, type, output);
}





template <typename T>
typename rg::Image<T, 2>::Pointer rgImageLuminance(RgImage2rgb* img, rg::LuminanceType type)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(img->getMemType(), img->Size, img->getDeviceID());
	rg::MapLuminance<T>::execute(img, type, output.get());
	return output;
}

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageLuminance(RgImage2rgba* img, rg::LuminanceType type)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(img->getMemType(), img->Size, img->getDeviceID());
	rg::MapLuminance<T>::execute(img, type, output.get());
	return output;
}



template <typename T>
typename rg::Image<T, 2>::Pointer rgImageLuminance(RgImage2rgbPtr img, rg::LuminanceType type) { return rgImageLuminance<T>(img.get(), type); }
template <typename T>
typename rg::Image<T, 2>::Pointer rgImageLuminance(RgImage2rgbaPtr img, rg::LuminanceType type) { return  rgImageLuminance<T>(img.get(), type); }