/// @file	RigelImageProcessing\RgColorMap.h
#ifndef __RIGEL_COLOR_MAP__
#define __RIGEL_COLOR_MAP__



namespace rg
{
	/// @ingroup IPEnum
	/// @brief	A ColorMapType.
	enum class ColorMapType 
	{ 
		Default,	///< Default
		Invert,		///< Invert		
		Rainbow,	///< Rainbow
		CyanHot,	///< CyanHot	
		Glow,		///< Glow	
		Sepia		///< Sepia		
	};


	/// @ingroup IPClass
	/// @brief	A ColorMap api.
	class RIGELIMAGEPROCESSING_API ColorMap
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new RgImage1rgbPtr
		///
		/// @param	mapType 	Type of the color map.
		/// @param	memType 	Type of the memory.
		/// @param	deviceID	(Optional) Identifier for the device.
		///
		/// @return	A RgImage1rgbPtr.

		static RgImage1rgbPtr create(ColorMapType mapType, RgMemType memType, int deviceID = 0);
	};
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	create Color-map
///
/// @param	mapType 	Type of the color map
/// 					enum class ColorMapType { Default, Invert, Rainbow, CyanHot, Glow, Sepia};
/// 					
/// @param	memType 	Type of the memory (host or gpu).
/// @param	deviceID	(Optional) Identifier for the gpu-device.
///
/// @return	A RgImage1rgbPtr.

RIGELIMAGEPROCESSING_API RgImage1rgbPtr rgColorMap(rg::ColorMapType mapType, RgMemType memType, int deviceID = 0);

#endif