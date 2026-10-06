#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Convert Attenuation image to raw image
		/// 		In general, this filter is mainly used when simulating X-ray images. 
		/// 		It can be used when you want to convert an X-ray raw image after creating a projection image.
		/// 		When you want to convert the projected image back to the raw image, you need a Dark/White image as in RawToAttenuation.
		/// 		
		/// @sa rg::rad::RawToAttenuation
		template <typename AttPixelType, typename RawPixelType>
		class RIGELRAD_API AttenuationToRaw
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param        attenuationImage	The attenuation image. (projection image)
			/// @param        offset				The offset image.
			/// @param        airraw				The airraw image.
			/// @param        rawImage			The raw image.

			static void execute(Image<AttPixelType, 2>* attenuationImage, Image<RawPixelType, 2>* offset, Image<RawPixelType, 2>* airraw, Image<RawPixelType, 2>* rawImage);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param        attenuationImage	The attenuation image.
			/// @param 		   	offset				The constant offset value (Dark value).
			/// @param 		   	airraw				The constant airraw value (White value).
			/// @param        rawImage			The raw image.

			static void execute(Image<AttPixelType, 2>* attenuationImage, float offset, float airraw, Image<RawPixelType, 2>* rawImage);
		};
	}
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Convert Attenuation image to raw image
///
/// @param        attenuationImage	The attenuation image. (projection image)
/// @param        offset				The offset image.
/// @param        airraw				The airraw image.
/// @param        rawImage			The raw image.
/// 				
/// @sa rg::rad::AttenuationToRaw
/// @sa rg::rad::RawToAttenuation
/// @sa @ref Rad4_0_2 Raw image and Attenuation image conversion

template <typename AttPixelType, typename RawPixelType>
void rgAttenuationToRaw(rg::Image<AttPixelType, 2>* attenuationImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw, rg::Image<RawPixelType, 2>* rawImage)
{
	rg::rad::AttenuationToRaw<AttPixelType, RawPixelType>::execute(attenuationImage, offset, airraw, rawImage);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Convert Attenuation image to raw image and return result (raw image)
///
/// @param        attenuationImage	The attenuation image.
/// @param        offset				The offset image.
/// @param        airraw				The airraw image.
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// 		
/// @sa rg::rad::AttenuationToRaw
/// @sa rg::rad::RawToAttenuation
/// @sa @ref Rad4_0_2 Raw image and Attenuation image conversion


template <typename AttPixelType, typename RawPixelType>
typename rg::Image<RawPixelType, 2>::Pointer rgAttenuationToRaw(rg::Image<AttPixelType, 2>* attenuationImage, rg::Image<RawPixelType, 2>* offset, rg::Image<RawPixelType, 2>* airraw)
{
	typename rg::Image<RawPixelType, 2>::Pointer rawImage = rg::Image<RawPixelType, 2>::New(attenuationImage->getMemType(), attenuationImage->getSize(), attenuationImage->getDeviceID());
	rg::rad::AttenuationToRaw<AttPixelType, RawPixelType>::execute(attenuationImage, offset, airraw, rawImage.get());
	return rawImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Convert Attenuation image to raw image
///
/// @param        attenuationImage	The attenuation image.
/// @param 		   	offset				The offset.
/// @param 		   	airraw				The airraw.
/// @param        rawImage			The raw image.
/// 		
/// @sa rg::rad::AttenuationToRaw
/// @sa rg::rad::RawToAttenuation
/// @sa @ref Rad4_0_2 Raw image and Attenuation image conversion


template <typename AttPixelType, typename RawPixelType>
void rgAttenuationToRaw(rg::Image<AttPixelType, 2>* attenuationImage, float offset, float airraw, rg::Image<RawPixelType, 2>* rawImage)
{
	rg::rad::AttenuationToRaw<AttPixelType, RawPixelType>::execute(attenuationImage, offset, airraw, rawImage);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Convert Attenuation image to raw image
///
/// @tparam	T	Generic type parameter.
/// @param        attenuationImage	The attenuation image.
/// @param 		   	offset				The constant offset value (Dark value).
/// @param 		   	airraw				The constant airraw value (White value)
///
/// @return	A rg::Image&lt;T,2&gt; object pointer
/// 		
/// @sa rg::rad::AttenuationToRaw
/// @sa rg::rad::RawToAttenuation
/// @sa @ref Rad4_0_2 Raw image and Attenuation image conversion

template <typename AttPixelType, typename RawPixelType>
typename rg::Image<RawPixelType, 2>::Pointer rgAttenuationToRaw(rg::Image<AttPixelType, 2>* attenuationImage, float offset, float airraw)
{
	typename rg::Image<RawPixelType, 2>::Pointer rawImage = rg::Image<RawPixelType, 2>::New(attenuationImage->getMemType(), attenuationImage->getSize(), attenuationImage->getDeviceID());
	rg::rad::AttenuationToRaw<AttPixelType, RawPixelType>::execute(attenuationImage, offset, airraw, rawImage.get());
	return rawImage;
}