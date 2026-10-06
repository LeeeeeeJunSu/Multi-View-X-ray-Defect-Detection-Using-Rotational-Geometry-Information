#pragma once
#include "RgDesignFilter.h"




namespace rg
{
	class Stream;

	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A RampFilter api.
		/// 		Ramp Filtering, one of the essential procedures of FBP, is performed. In order to perform this procedure, 
		/// 		the pre-made Kernel must be passed to the execution function. Also, in this step, Projection Truncation is handled together.
		/// 		If you look at the picture on the left below, you can see that the image is truncated to the left and right of the projection image. 
		/// 		When the size of the object is not included in the detector in the horizontal direction, when this image is reconstructed, a bright 
		/// 		color band appears on the outside like the image in the center below. 
		/// 		
		/// @image html "rad4.3_LocalScanRes.png"
		/// @image latex "rad4.3_LocalScanRes.png" width=1.0\textwidth
		/// @tparam	T  	Generic type parameter for image.
		/// @sa rg::rad::DesignFilter
		/// @sa rg::rad::RampFilterType

		template <typename T>
		class RIGELRAD_API RampFilter
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param			inputImage			 	The input attenuation image (projection image).
			/// @param			filter				 	Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
			/// @param 		  	truncation_correction	The truncation correction.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
			/// @param			outputImage			 	The output filtered projection.

			static void execute(Image<T, 2>* inputImage, Image<float, 1>* filter, float truncation_correction, Image<T, 2>* outputImage, Stream* s = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param       inputImage			 	The input attenuation image (projection image).
			/// @param       filter				 	Specifies the filter. . This filter object can be obtained through the rg::rad::DesignFilter function.
			/// @param 		 truncation_correction	The truncation correction.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
			/// @param       outputImage			The output filtered projection.

			static void execute(Image<T, 3>* inputImage, Image<float, 1>* filter, float truncation_correction, Image<T, 3>* outputImage, Stream* s = nullptr);

			static void clearCache(Stream* s);

			static void clearAllCache();
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
/// 		
/// @param      inputImage			 	The input attenuation image (projection image).
/// @param		filterType				Type of the Ramp filter.
/// @param 		truncation_correction	True to truncation correction.
/// @param      outputImage				The output filtered projection.
/// 									
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
template <typename T>
void rgRampFilter(rg::Image<T, 2>* inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Image<T, 2>* outputImage, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage, s);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
/// 		
/// @param      inputImage			 	The input attenuation image (projection image).
/// @param		filterType				Type of the Ramp filter.
/// @param 		truncation_correction_factor	The truncation correction.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
/// @param      outputImage				The output filtered projection.
/// 									
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
template <typename T>
void rgRampFilter(rg::Image<T, 2>* inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Image<T, 2>* outputImage, rg::Stream* s = nullptr)
{
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage, s);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
/// 		After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed.
/// 		The efficiency is low for repeated use.
/// 		
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param	truncationCorrection	True to truncation correction.
///
/// @return	A RgImage2fPtr.
/// 		
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter

template <typename T>
typename rg::Image<T, 2>::Pointer rgRampFilter(rg::Image<T, 2>* inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rgRampFilter(inputImage, filterType, truncationCorrection, outputImage.get(), s);
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
/// 		After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed.
/// 		The efficiency is low for repeated use.
/// 		
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param 		truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
///
/// @return	A RgImage2fPtr.
/// 		
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter

template <typename T>
typename rg::Image<T, 2>::Pointer rgRampFilter(rg::Image<T, 2>* inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rgRampFilter(inputImage, filterType, truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param	truncationCorrection	True to truncation correction.
/// @param	outputImage				The output image.
/// 							
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
void rgRampFilter(rg::Image<T, 2>* inputImage, RgImage1f* filter, bool truncationCorrection, rg::Image<T, 2>* outputImage, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage, s);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param 		truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
/// @param	outputImage				The output image.
/// 							
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
void rgRampFilter(rg::Image<T, 2>* inputImage, RgImage1f* filter, float truncation_correction_factor, rg::Image<T, 2>* outputImage, rg::Stream* s = nullptr)
{
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage, s);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param	truncationCorrection	True to truncation correction.
///
/// @return	A RgImage2fPtr.
/// 		
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
typename rg::Image<T, 2>::Pointer rgRampFilter(rg::Image<T, 2>* inputImage, RgImage1f* filter, bool truncationCorrection, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	typename rg::Image<T, 2>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param 	truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
///
/// @return	A RgImage2fPtr.
/// 		
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
typename rg::Image<T, 2>::Pointer rgRampFilter(rg::Image<T, 2>* inputImage, RgImage1f* filter, float truncation_correction_factor, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param	truncationCorrection	True to truncation correction.
/// @param	outputImage				The output image.
/// 								
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 								
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
void rgRampFilter(rg::Image<T, 3>* inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Image<T, 3>* outputImage, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage, s);
}







///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param 	truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
/// @param	outputImage				The output image.
/// 								
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
/// 								
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
void rgRampFilter(rg::Image<T, 3>* inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Image<T, 3>* outputImage, rg::Stream* s = nullptr)
{
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param	truncationCorrection	True to truncation correction.
/// 								
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
///
/// @return	A typename rg::Image<T, 3>::Pointer .

template <typename T>
typename rg::Image<T, 3>::Pointer  rgRampFilter(rg::Image<T, 3>* inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	typename rg::Image<T, 3>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}






///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filterType				Type of the filter.
/// @param 	truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
/// 								
/// @warning	After creating a kernel by calling DesignFilter internally according to the given filterType, RampFilter is executed. The efficiency is low for repeated use.
///
/// @return	A typename rg::Image<T, 3>::Pointer .

template <typename T>
typename rg::Image<T, 3>::Pointer  rgRampFilter(rg::Image<T, 3>* inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr)
{
	RgImage1fPtr filter = rgDesignFilter(filterType, inputImage);
	typename rg::Image<T, 3>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter.get(), truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param	truncationCorrection	True to truncation correction.
/// @param	outputImage				The output image.

template <typename T>
void rgRampFilter(rg::Image<T, 3>* inputImage, RgImage1f* filter, bool truncationCorrection, rg::Image<T, 3>* outputImage, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param 	truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
/// @param	outputImage				The output image.

template <typename T>
void rgRampFilter(rg::Image<T, 3>* inputImage, RgImage1f* filter, float truncation_correction_factor, rg::Image<T, 3>* outputImage, rg::Stream* s = nullptr)
{
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage, s);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param	truncationCorrection	True to truncation correction.
///
/// @return	A typename rg::Image<T, 3>::Pointer .
/// 		
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
typename rg::Image<T, 3>::Pointer  rgRampFilter(rg::Image<T, 3>* inputImage, RgImage1f* filter, bool truncationCorrection, rg::Stream* s = nullptr)
{
	float truncation_correction_factor = true == truncationCorrection ? 0.1f : 0.0f;
	typename rg::Image<T, 3>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Ramp filter
///
/// @param	inputImage				The input attenuation image (projection image).
/// @param	filter					Specifies the filter. This filter object can be obtained through the rg::rad::DesignFilter function.
/// @param 	truncation_correction_factor	The truncation correction factor.  When not using truncation correction, input a value of 0.0, and when using it, generally use a value of 0.1~0.3. Larger values may reduce Artifacts, but may take longer to process.
///
/// @return	A typename rg::Image<T, 3>::Pointer .
/// 		
/// @sa rg::rad::DesignFilter
/// @sa rg::rad::RampFilter
///

template <typename T>
typename rg::Image<T, 3>::Pointer  rgRampFilter(rg::Image<T, 3>* inputImage, RgImage1f* filter, float truncation_correction_factor, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 3>::Pointer  outputImage = inputImage->copy(RgCopyNoPixels);
	rg::rad::RampFilter<T>::execute(inputImage, filter, truncation_correction_factor, outputImage.get(), s);
	return outputImage;
}







inline void rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncationCorrection, outputImage.get(), s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncationCorrection, s); }
inline void rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, outputImage.get(), s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncationCorrection, outputImage.get(), s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncationCorrection, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, outputImage.get(), s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, s); }


inline void rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, outputImage.get(), s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, s); }
inline void rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, outputImage.get(), s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, outputImage.get(), s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, outputImage.get(), s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, s); }



inline void rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filterType, false, outputImage, s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, rg::rad::RampFilterType filterType, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filterType, false, s); }
inline void rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, RgImage2hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filter, false, outputImage, s); }
inline RgImage2hPtr rgRampFilter(RgImage2hPtr inputImage, RgImage1fPtr filter, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filter, false, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filterType, false, outputImage, s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, rg::rad::RampFilterType filterType, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filterType, false, s); }
inline void rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, RgImage3hPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filter, false, outputImage, s); }
inline RgImage3hPtr rgRampFilter(RgImage3hPtr inputImage, RgImage1fPtr filter, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filter, false, s); }







inline void rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncationCorrection, outputImage.get(), s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncationCorrection, s); }
inline void rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, outputImage.get(), s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncationCorrection, outputImage.get(), s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncationCorrection, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, outputImage.get(), s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, bool truncationCorrection, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncationCorrection, s); }



inline void rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, outputImage.get(), s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, s); }
inline void rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, outputImage.get(), s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, outputImage.get(), s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filterType, truncation_correction_factor, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, outputImage.get(), s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, float truncation_correction_factor, rg::Stream* s = nullptr) { return rgRampFilter(inputImage.get(), filter.get(), truncation_correction_factor, s); }


inline void rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filterType, false, outputImage, s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, rg::rad::RampFilterType filterType, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filterType, false, s); }
inline void rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, RgImage2fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filter, false, outputImage, s); }
inline RgImage2fPtr rgRampFilter(RgImage2fPtr inputImage, RgImage1fPtr filter, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filter, false, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filterType, false, outputImage, s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, rg::rad::RampFilterType filterType, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filterType, false, s); }
inline void rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, RgImage3fPtr outputImage, rg::Stream* s = nullptr) { rgRampFilter(inputImage, filter, false, outputImage, s); }
inline RgImage3fPtr rgRampFilter(RgImage3fPtr inputImage, RgImage1fPtr filter, rg::Stream* s = nullptr) { return rgRampFilter(inputImage, filter, false, s); }





