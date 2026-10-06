#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A DesignFilter api.
		/// 		A kernel to be applied to the filtering procedure, which is an essential procedure of the FBP algorithm, is created.
		/// 		From the Ram-Lak filter that reflects the unique characteristics of the algorithm as it is, various types of filters that can produce smooth 
		/// 		images through the reduction of high-frequency components can be created.
		/// 		
		/// @image html "rad4.2_RampFilterType.png"
		/// @image latex "rad4.2_RampFilterType.png" width=1.0\textwidth
		/// @sa @ref RampFilter "Ramp Filter"
		class RIGELRAD_API DesignFilter
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param	type		   	The type.
			/// @param	projWidth	   	Width of the projection image.
			/// @param	projSpacingX   	The project spacing x (mm).
			/// @param	cutoffFrequency	The cutoff frequency. (0.0 ~ 1.0)
			/// @param	memType		   	Type of the memory.(GPU or Host)
			/// @param	devID		   	Identifier for the device.
			///
			/// @return	A RgImage1fPtr.

			static RgImage1fPtr execute(RampFilterType type, uint projWidth, float projSpacingX, float cutoffFrequency, RgMemType memType, int devID);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Design filter
///
/// @param	type		   	The ramp filter type.
/// @param	projWidth	   	Width of the projection image.
/// @param	projSpacingX   	The project spacing x (mm).
/// @param	memType		   	Type of the memory.(GPU or Host)
/// @param	devID		   	Identifier for the device.
/// @param	cutoffFrequency	(Optional) The cutoff frequency. (0.0 ~ 1.0)
///
/// @return	A RgImage1fPtr.

inline RgImage1fPtr rgDesignFilter(rg::rad::RampFilterType type, uint projWidth, float projSpacingX, RgMemType memType, int devID, float cutoffFrequency = 1.0f) { return rg::rad::DesignFilter::execute(type, projWidth, projSpacingX, cutoffFrequency, memType, devID); }

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Design filter
///
/// @param 		   	type		   	The type.
/// @param        inputImage	   	The input image.
/// @param 		   	cutoffFrequency	(Optional) The cutoff frequency.
///
/// @return	A RgImage1fPtr.

inline RgImage1fPtr rgDesignFilter(rg::rad::RampFilterType type, rg::BufferedImage<2>* inputImage, float cutoffFrequency = 1.0f){	return rg::rad::DesignFilter::execute(type, inputImage->Size[0], inputImage->Spacing[0], cutoffFrequency, inputImage->getMemType(), inputImage->getDeviceID());}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Design filter
///
/// @param 		   	type		   	The type.
/// @param        inputImage	   	The input image.
/// @param 		   	cutoffFrequency	(Optional) The cutoff frequency.
///
/// @return	A RgImage1fPtr.

inline RgImage1fPtr rgDesignFilter(rg::rad::RampFilterType type, rg::BufferedImage<3>* inputImage, float cutoffFrequency = 1.0f){	return rg::rad::DesignFilter::execute(type, inputImage->Size[0], inputImage->Spacing[0], cutoffFrequency, inputImage->getMemType(), inputImage->getDeviceID());}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Design filter
///
/// @param	type		   	The type.
/// @param	inputImage	   	The input image.
/// @param	cutoffFrequency	(Optional) The cutoff frequency.
///
/// @return	A RgImage1fPtr.

inline RgImage1fPtr rgDesignFilter(rg::rad::RampFilterType type, rg::BufferedImage2Ptr inputImage, float cutoffFrequency = 1.0f){	return rg::rad::DesignFilter::execute(type, inputImage->Size[0], inputImage->Spacing[0], cutoffFrequency, inputImage->getMemType(), inputImage->getDeviceID());}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Design filter
///
/// @param	type		   	The type.
/// @param	inputImage	   	The input image.
/// @param	cutoffFrequency	(Optional) The cutoff frequency.
///
/// @return	A RgImage1fPtr.

inline RgImage1fPtr rgDesignFilter(rg::rad::RampFilterType type, rg::BufferedImage3Ptr inputImage, float cutoffFrequency = 1.0f){	return rg::rad::DesignFilter::execute(type, inputImage->Size[0], inputImage->Spacing[0], cutoffFrequency, inputImage->getMemType(), inputImage->getDeviceID());}