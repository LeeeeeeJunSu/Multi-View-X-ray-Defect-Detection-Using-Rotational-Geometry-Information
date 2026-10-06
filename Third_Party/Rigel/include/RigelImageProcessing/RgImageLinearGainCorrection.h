///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageLinearGainCorrection.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Flat field correction is the methods for performing detector calibration based on difference of each pixel characteristics.
	/// 		But in fact, flat field correction solves many other things, including the heel effect of source, incident angle of x-ray on detector etc.
	/// 		Linear Flat field Correction is based on the assumption that the response of each pixel of the detector is linear with respect to the input.
	/// 		Flat fielding refers to the process of compensating for different gains and dark currents in a detector. Once a detector has been appropriately flat-fielded, 
	/// 		a uniform signal will create a uniform output (hence flat-field).
	/// 		A flat-field image is acquired by imaging a uniformly-illuminated screen, thus producing an image of uniform brightness across the image frame.
	/// 		Once the images are acquired, processing can begin.
	/// 		A flat-field consists of two numbers for each pixel, the pixel's gain and its dark current (or dark frame). The pixel's gain is how the amount of 
	/// 		signal given by the detector varies as a function of the amount of x-ray photon. The gain is almost always a linear variable, as such the gain is 
	/// 		given simply as the ratio of the input and output signals. The dark-current is the amount of signal given out by the detector when there is no 
	/// 		incident x-ray photon (hence dark frame).
	/// 		
	/// @image html "ip_linear_ffc_formula.png"
	/// @image latex "ip_linear_ffc_formula.png" width=0.8\textwidth
	/// @image html "ip_linear_ffc_image.png"
	/// @image latex "ip_linear_ffc_image.png" width=1.0\textwidth
	/// 	   
	/// @tparam	T	Generic pixel type parameter.
	/// 			
	/// @sa @ref Ip3_Xray_FFC "Field Field Correction"

	template <typename T> class RIGELIMAGEPROCESSING_API ImageLinearGainCorrection
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Linear (Single gain) flat field correction
		///
		/// @param        	input 	The input image.
		/// @param        	offset	The dark image.
		/// @param        	gain  	The gain image.
		/// @param        	output	The output image.

		static void execute(Image<T, 2>* input, Image<T, 2>* offset, Image<T, 2>* gain, Image<T, 2>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Linear (Single gain) flat field correction
		/// 		If you already have an mean for Offset/Gain images, this function works more efficiently.
		///
		/// @param        	input	  	The input image.
		/// @param        	offset	  	The offset image.
		/// @param        	gain	  	The gain image.
		/// @param 		   	offsetMean	The mean value of dark(offset) image.
		/// @param 		   	gainMean  	The mean value of gain image.
		/// @param        	output	  	The output image.

		static void execute(Image<T, 2>* input, Image<T, 2>* offset, Image<T, 2>* gain, float offsetMean, float gainMean, Image<T, 2>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	linear gain correction
/// 		Executes Linear (Single gain) flat field correction
///
/// @tparam	T	Generic type parameter.
/// @param        	input 	The input image.
/// @param        	offset	The dark image.
/// @param        	gain  	The gain image.
/// @param        	output	The output image.
/// 						
/// @sa ImageLinearGainCorrection
/// @sa @ref Ip3_Xray_FFC "Field Field Correction"

template <typename T> 
inline void rgImageLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, rg::Image<T, 2>* output)
{rg::ImageLinearGainCorrection<T>::execute(input, offset, gain, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	linear gain correction
/// 		Executes Linear (Single gain) flat field correction.
/// 		If you already have an mean for Offset/Gain images, this function works more efficiently.
///
/// @tparam	T	Generic type parameter.
/// @param        	input	  	The input image.
/// @param        	offset	  	The offset image.
/// @param        	gain	  	The gain image.
/// @param 		   	offsetMean	The mean value of dark(offset) image.
/// @param 		   	gainMean  	The mean value of gain image.
/// @param        	output	  	The output image.
/// 						
/// @sa ImageLinearGainCorrection
/// @sa @ref Ip3_Xray_FFC "Field Field Correction"


template <typename T> 
inline void rgImageLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, float offsetMean, float gainMean, rg::Image<T, 2>* output)
{rg::ImageLinearGainCorrection<T>::execute(input, offset, gain, offsetMean, gainMean, output);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	linear gain correction
/// 		Executes Linear (Single gain) flat field correction.
///
/// @tparam	T	Generic type parameter.
/// @param        	input 	The input image.
/// @param        	offset	The dark image.
/// @param        	gain  	The gain image.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// 						
/// @sa ImageLinearGainCorrection
/// @sa @ref Ip3_Xray_FFC "Field Field Correction"


template <typename T> 
inline typename rg::Image<T, 2>::Pointer rgImageLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageLinearGainCorrection<T>::execute(input, offset, gain, output.get());
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	linear gain correction
/// 		If you already have an mean for Offset/Gain images, this function works more efficiently.
///
/// @tparam	T	Generic type parameter.
/// 			
/// @param        	input	  	The input image.
/// @param        	offset	  	The offset image.
/// @param        	gain	  	The gain image.
/// @param 		   	offsetMean	The mean value of dark(offset) image.
/// @param 		   	gainMean  	The mean value of gain image.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// 						
/// @sa ImageLinearGainCorrection
/// @sa @ref Ip3_Xray_FFC "Field Field Correction"


template <typename T> 
inline typename rg::Image<T, 2>::Pointer rgImageLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, float offsetMean, float gainMean)
{
	typename rg::Image<T, 2>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageLinearGainCorrection<T>::execute(input, offset, gain, offsetMean, gainMean, output.get());
	return output;
}









template <typename T>inline void rgLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, rg::Image<T, 2>* output){rgImageLinearGainCorrection(input, offset, gain, output);}

template <typename T>inline void rgLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, float offsetMean, float gainMean, rg::Image<T, 2>* output){rgImageLinearGainCorrection(input, offset, gain, offsetMean, gainMean, output);}

template <typename T>inline typename rg::Image<T, 2>::Pointer rgLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain){return rgImageLinearGainCorrection(input, offset, gain);}

template <typename T>inline typename rg::Image<T, 2>::Pointer rgLinearGainCorrection(rg::Image<T, 2>* input, rg::Image<T, 2>* offset, rg::Image<T, 2>* gain, float offsetMean, float gainMean){	return rgImageLinearGainCorrection(input, offset, gain, offsetMean, gainMean);}
