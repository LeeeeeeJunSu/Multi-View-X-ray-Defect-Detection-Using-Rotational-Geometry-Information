#pragma once



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A RawToAttenuation api.
		/// 		Convert raw image to attenuation image.
		/// 		The image acquired by the X-ray device is a raw image and generally has a value in the 16-bit unsigned short data range.
		/// 		For CT reconstruction, it is necessary to change to a projection image according to Lambert-Beer's law.
		/// 		The converted value means the result of linear integration of the material's linear attenuation coefficient value in the ideal case.
		/// 		Black / White image is required to convert to Attenuation image. In order to convert to an Attenuation image, it is necessary to take a 
		/// 		Dark / White image, but if there is no shooting data, it provides a method to convert it by replacing it with a constant value.
		/// 	    As the density of the X-ray image increases, the number of transmitted X-ray photons decreases and appears darker in the image. 
		/// 	    However, since the projection image appears as a linear function with respect to the attenuation coefficient related to the density 
		/// 	    of the object as shown in the figure below, air without attenuation has a value of 0, and the higher the density, the higher the value.
		/// 	    
		/// @image html "RgRawToAttenuation.png"
		/// @image latex "RgRawToAttenuation.png" width=1.0\textwidth
		/// 	    
		/// @sa @ref SubSecRawToAttenuation

		template <typename RawPixelType, typename OutputPixelType>
		class RIGELRAD_API RawToAttenuation
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Convert raw image to attenuation image.
			///
			/// @param 		   	rawImage			The raw image.
			/// @param 		   	offset				The offset image (dark image).
			/// @param 		   	airraw				The airraw image (white image).
			/// @param 		   	attenuationImage	The attenuation image.

			static void execute(Image<RawPixelType, 2>* rawImage, Image<RawPixelType, 2>* offset, Image<RawPixelType, 2>* airraw, Image<OutputPixelType, 2>* attenuationImage, Stream* s = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Convert raw image to attenuation image.
			///
			/// @param 		   	raw_sinogram		The raw sinogram.
			/// @param 		   	offset				The offset image (dark image).
			/// @param 		   	airraw				The airraw image (white image).
			/// @param 		   	attenuationImage	The attenuation image.

			static void execute(Image<RawPixelType, 2>* raw_sinogram, Image<RawPixelType, 1>* offset, Image<RawPixelType, 1>* airraw, Image<OutputPixelType, 2>* attenuationImage, Stream* s = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Convert raw image to attenuation image.
			///			A version that uses a representative constant value of the Dark / White image to be used instead if there is no Dark/White image.
			/// @param 		   	rawImage			The raw image.
			/// @param 		   	offset				The offset image (dark value).
			/// @param 		   	airraw				The airraw image (white value).
			/// @param 		   	attenuationImage	The attenuation image.

			static void execute(Image<RawPixelType, 2>* rawImage, float offset, float airraw, Image<OutputPixelType, 2>* attenuationImage, Stream* s = nullptr);
		};
	}
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
///
/// @param 		   	rawImage			The raw image.
/// @param 		   	offset				The offset.
/// @param 		   	airraw				The airraw.
/// @param 		   	attenuationImage	The attenuation image.
/// 				
/// @sa rg::rad::RawToAttenuation
template <typename RawPixelType, typename OutputPixelType>
void rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw, rg::Image<OutputPixelType, 2>* attenuationImage, rg::Stream* s = nullptr)
{
	rg::rad::RawToAttenuation<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, attenuationImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
///
/// @param			rawImage			The raw image.
/// @param 		   	offset				The offset image (dark image).
/// @param 		   	airraw				The airraw image (white image).
///
/// @return	A RgImage2fPtr.
/// 		
/// @sa rg::rad::RawToAttenuation
/// 	

template <typename RawPixelType>
typename RgImage2fPtr rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw, rg::Stream* s = nullptr)
{
	RgImage2fPtr attenuationImage = RgImage2f::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToAttenuation<RawPixelType, float>::execute(rawImage, offset, airraw, attenuationImage.get(), s);
	return attenuationImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
///
/// @param 		   	rawImage			The raw image.
/// @param 		   	offset				The offset image (dark image).
/// @param 		   	airraw				The airraw image (white image).
/// @param 		   	attenuationImage	The attenuation image.
/// 		
/// @sa rg::rad::RawToAttenuation
/// 	

template <typename RawPixelType, typename OutputPixelType>
void rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 1>* offset, rg::Image<RawPixelType, 1>* airraw, rg::Image<OutputPixelType, 2>* attenuationImage, rg::Stream* s = nullptr)
{
	rg::rad::RawToAttenuation<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, attenuationImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
///
/// @param 		   	rawImage			The raw image.
/// @param 		   	offset				The offset image (dark image).
/// @param 		   	airraw				The airraw image (white image).
///
/// @return	A RgImage2fPtr.
/// 		
/// @sa rg::rad::RawToAttenuation
///
///
template <typename RawPixelType>
RgImage2fPtr rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, rg::Image<RawPixelType, 1>* offset, rg::Image<RawPixelType, 1>* airraw, rg::Stream* s = nullptr)
{
	RgImage2fPtr attenuationImage = RgImage2f::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToAttenuation<RawPixelType, float>::execute(rawImage, offset, airraw, attenuationImage.get(), s);
	return attenuationImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
/// 		A version that uses a representative constant value of the Dark / White image to be used instead if there is no Dark/White image.
///			
/// @param 		   	rawImage			The raw image.
/// @param 		   	offset				The offset image (dark image).
/// @param 		   	airraw				The airraw image (white image).
/// @param 		   	attenuationImage	The attenuation image.
/// 		
/// @sa rg::rad::RawToAttenuation
/// 	


template <typename RawPixelType, typename OutputPixelType>
void rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, float offset, float airraw, rg::Image<OutputPixelType, 2>* attenuationImage, rg::Stream* s = nullptr)
{
	rg::rad::RawToAttenuation<RawPixelType, OutputPixelType>::execute(rawImage, offset, airraw, attenuationImage, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Raw to attenuation
/// 		Convert raw image to attenuation image.
/// 		A version that uses a representative constant value of the Dark / White image to be used instead if there is no Dark/White image.
///	
/// @tparam	T	Generic type parameter.
/// @param			rawImage	The raw image.
/// @param 		   	offset  	The offset.
/// @param 		   	airraw  	The airraw.
///
/// @return	A RgImage2fPtr.
/// 		
/// @sa rg::rad::RawToAttenuation
/// 	

template <typename RawPixelType>
RgImage2fPtr rgRawToAttenuation(rg::Image<RawPixelType, 2>* rawImage, float offset, float airraw, rg::Stream* s = nullptr)
{
	RgImage2fPtr attenuationImage = RgImage2f::New(rawImage->getMemType(), rawImage->getSize(), rawImage->getDeviceID());
	rg::rad::RawToAttenuation<RawPixelType, float>::execute(rawImage, offset, airraw, attenuationImage.get(), s);
	return attenuationImage;
}



