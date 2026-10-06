///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageAIE.h

#pragma once




namespace rg
{
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageAIE
	{
	public:
		static void execute(rg::Image<T, 2>* src, rg::Image<T, 2>* dst,
			float gaussianSigma,	// 0.5f ~ 3.0f
			float contrastEq,		// ~1.0 ~ 1.0
			float imageDetails,		// 0.0 ~ 1.0
			float contrastEnhance	// 0.0 ~ 1.0
		);
	};
}

template <typename T>
void rgImageAIE(rg::Image<T, 2>* input, rg::Image<T, 2>* output, float gaussianSigma, float contrast, float imageDetails, float contrastEnhance)
{rg::ImageAIE<T>::execute(input, output, gaussianSigma, contrast, imageDetails, contrastEnhance);}


template <typename T>
typename rg::Image<T, 2>::Pointer rgImageAIE(rg::Image<T, 2>* input, float gaussianSigma, float contrast, float imageDetails, float contrastEnhance)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageAIE<T>::execute(input, output.get(), gaussianSigma, contrast, imageDetails, contrastEnhance);
	return output;
}