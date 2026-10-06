///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImagePolynomialGainCorrection.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	When using polynomial gain correction, do not pass the gain image directly. Instead, 
	/// 		gain coefficients constituting the optimal polynomial coefficients should be obtained using these gain images.
	/// 		Therefore, when a reference image for Flat Field Correction is taken, PolynomialGainCoefficientEstimator is called 
	/// 		to obtain the Gain Coefficient, and then this coefficient is used to correct the acquired image.
	///
	/// @tparam	T	Generic type parameter.
	/// @remark @li Gain coefficient is a 3D image type, and X,Y have the same size as the input image. The Z size means the order of 
	/// 		the polynomial for estimating the detector response. That is, in order to estimate the detector response with a 
	/// 		third-order polynomial, the Z size of GainCoefficient must be 3.
	///			@li The order of the estimation polynomial can only be used up to the fourth order. An exception occurs when a polynomial
	/// 		of degree 5 is estimated and used.
	/// 		
	/// @sa ImagePolynomialGainCorrection
	/// @sa @ref Ip3_Xray_FFC "Field Field Correction"
	

	template <typename T>
	class RIGELIMAGEPROCESSING_API PolynomialGainCoefficientEstimator
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Estimate polynomial gain coefficients
		///
		/// @param         	gainImageStack 	Stack of gain images.
		/// @param         	darkImage	   	The dark image.
		/// @param         	gainCoefficient	Estimated the gain coefficient.

		static void execute(Image<T, 3>* gainImageStack, Image<T, 2>* darkImage, Image<float, 3>* gainCoefficient);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Flat field correction is the methods for performing detector calibration based on difference of each pixel characteristics.
	/// 		But in fact, flat field correction solves many other things, including the heel effect of source, incident angle of x-ray on detector etc.
	/// 		Depending on the type of detector or the range of irradiated X-rays, the response of a single pixel may not have a linear relationship with 
	/// 		the incident X-ray photons. In this case, polynomial gain correction, not linear gain correction, should be used for this response curve.
	/// 		Polynomial Gain Correction requires multiple gain images and single dark image. Once a detector has been appropriately flat-fielded, 
	/// 		a uniform signal will create a uniform output (hence flat-field).
	/// 		A flat-field image is acquired by imaging a uniformly-illuminated screen, thus producing an image of uniform brightness across the image frame.
	/// 		Once the images are acquired, processing can begin.
	/// 		A flat-field requires several numbers for each pixel, the pixel's several level of gains and its dark current (or dark frame). 
	/// 		The pixel's gain is how the amount of signal given by the detector varies as a function of the amount of x-ray photon. The gain 
	/// 		is almost always a linear variable, as such the gain is  given simply as the ratio of the input and output signals. The dark-current 
	/// 		is the amount of signal given out by the detector when there is no incident x-ray photon (hence dark frame).
	/// 		
	/// @tparam	T1	Generic type parameter for input and reference(dark) images
	/// @tparam	T2	Generic type parameter for output image
	/// 			
	/// @remark If the response of the detector shows a linear characteristic in the energy range of irradiating X-rays, use LinearGainCorrection. Simple is always better than complex.
	/// 			
	/// @sa ImageLinearGainCorrection
	/// @sa PolynomialGainCoefficientEstimator

	template <typename T1, typename T2>
	class RIGELIMAGEPROCESSING_API ImagePolynomialGainCorrection
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes polynomial gain correction
		///
		/// @param         	input		   	the input image.
		/// @param         	offset		   	the offset image.
		/// @param         	gainCoefficient	the gain coefficient. After obtaining the Gain Coefficient using several acquired Gain Images, it must be passed. To obtain the gain coefficient, PolynomialGainCoefficientEstimator is used.
		/// @param         	output		   	the output image.

		static void execute(Image<T1, 2>* input, Image<T1, 2>* offset, Image<float, 3>* gainCoefficient, Image<T2, 2>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Estimate polynomial gain coefficient
///
/// @tparam	T	Generic type parameter.
/// @param         	gainStack	   	stack of gains.
/// @param         	offset		   	the offset.
/// @param         	gainCoefficient	the gain coefficient.
/// 				
/// @sa PolynomialGainCoefficientEstimator

template <typename T>
inline void rgEstimatePolynomialGainCoefficient(rg::Image<T, 3>* gainStack, rg::Image<T, 2>* offset, rg::Image<float, 3>* gainCoefficient)
{
	rg::PolynomialGainCoefficientEstimator<T>::execute(gainStack, offset, gainCoefficient);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Estimate polynomial gain coefficient
///
/// @tparam	T	Generic type parameter.
/// @param         	gainStack	   	stack of gains.
/// @param         	offset		   	the offset.
/// @param 		   	polynomialOrder	The polynomial order.
///
/// @return	A RgImage3fPtr.
/// 				
/// @sa PolynomialGainCoefficientEstimator

template <typename T>
inline RgImage3fPtr rgEstimatePolynomialGainCoefficient(rg::Image<T, 3>* gainStack, rg::Image<T, 2>* offset, uint polynomialOrder /*1 or 2*/)
{
	RgSize3u sz = rgSize3u(gainStack->Size[0], gainStack->Size[1], polynomialOrder);
	RgImage3fPtr gainCoefficient = RgImage3f::New(gainStack->MemType, sz, gainStack->DeviceID);
	rgEstimatePolynomialGainCoefficient(gainStack, offset, gainCoefficient.get());
	return gainCoefficient;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image polynomial gain correction
///
/// @tparam	T1	Generic type parameter for input and reference(dark) images
/// @tparam	T2	Generic type parameter for output image
/// 			
/// @param         	input		   	the input image.
/// @param         	offset		   	the offset image.
/// @param         	gainCoefficient	the gain coefficient. After obtaining the Gain Coefficient using several acquired Gain Images, it must be passed. To obtain the gain coefficient, PolynomialGainCoefficientEstimator is used.
/// @param         	output		   	the output image.
/// 				
/// @sa ImagePolynomialGainCorrection

template <typename T1, typename T2>
inline void rgImagePolynomialGainCorrection(rg::Image<T1, 2>* input, rg::Image<T1, 2>* offset, rg::Image<float, 3>* gainCoefficient, rg::Image<T2, 2>* output)
{
	rg::ImagePolynomialGainCorrection<T1,T2>::execute(input, offset, gainCoefficient, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Image polynomial gain correction
///
/// @tparam	T	Generic type parameter.
/// 			
/// @param         	input		   	the input image.
/// @param         	offset		   	the offset image.
/// @param         	gainCoefficient	the gain coefficient. After obtaining the Gain Coefficient using several acquired Gain Images, it must be passed. To obtain the gain coefficient, PolynomialGainCoefficientEstimator is used.
///
/// @return	A rg::Image&lt;T,2&gt;::Pointer. Corrected output image.
/// 				
/// @sa ImagePolynomialGainCorrection


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImagePolynomialGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<float, 3>* gainCoefficient)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rgImagePolynomialGainCorrection<T, T>(input, offset, gainCoefficient, output.get());
	return output;
}