#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Convert Attuenuation image to HU (CT number) image
		/// 		The Attenuation Coefficient, the CT reconstruction result, 
		/// 		is converted into a CT Number through the following equation.
		/// 		
		/// 		@image html "rad4.2_CT_Number.png"
		///			@image latex "rad4.2_CT_Number.png" width=0.6\textwidth
		/// 			   
		/// @tparam	InputPixelType	Input pixel type (float or RgHalf)
		/// @tparam	OutputPixelType	Output pixel type. (short or ushort)
		/// 						
		/// @sa @ref SubSecCTNumber "CT Number Conversion"
		/// 	
		template <typename InputPixelType, typename OutputPixelType>
		class RIGELRAD_API AttenuationToHU
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Convert attenuation coefficient to CT number
			///
			/// @param 		   	attenuationImage	The attenuation image. The resulting volume of Backprojection
			/// @param 		   	waterAttenuation	The water attenuation coefficient.
			/// @param 		   	outputImage			The output image converted to CT number.

			static void execute(Image<InputPixelType, 2>* attenuationImage, float waterAttenuation, Image<OutputPixelType, 2>* outputImage, Stream* s = nullptr);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Convert attenuation coefficient to CT number
			///
			/// @param 		   	attenuationImage	The attenuation image. The resulting volume of Backprojection
			/// @param 		   	waterAttenuation	The water attenuation coefficient.
			/// @param 		   	outputImage			The output image converted to CT number.

			static void execute(Image<InputPixelType, 3>* attenuationImage, float waterAttenuation, Image<OutputPixelType, 3>* outputImage, Stream* s = nullptr);
		};
	}
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Attenuation to HU
/// @tparam	InputPixelType	Input pixel type (float or RgHalf)
/// @tparam	OutputPixelType	Output pixel type. (short or ushort)
/// 						
/// @param 		   	attenuationImage	The attenuation image. The resulting volume of Backprojection
/// @param 		   	waterAttenuation	The water attenuation coefficient.
/// @param 		   	outputImage			The output image converted to CT number.


template <typename InputPixelType, typename OutputPixelType>
static inline void rgAttenuationToHU(rg::Image<InputPixelType, 2>* attenuationImage, float waterAttenuation, rg::Image<OutputPixelType, 2>* outputImage, rg::Stream* s = nullptr)
{
	rg::rad::AttenuationToHU<InputPixelType, OutputPixelType>::execute(attenuationImage, waterAttenuation, outputImage, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Attenuation to HU
/// @tparam	InputPixelType	Input pixel type (float or RgHalf)
/// @tparam	OutputPixelType	Output pixel type. (short or ushort)
/// 						
/// @param 		   	attenuationImage	The attenuation image. The resulting volume of Backprojection
/// @param 		   	waterAttenuation	The water attenuation coefficient.
/// @param 		   	outputImage			The output image converted to CT number.


template <typename InputPixelType, typename OutputPixelType>
static inline void rgAttenuationToHU(rg::Image<InputPixelType, 3>* attenuationImage, float waterAttenuation, rg::Image<OutputPixelType, 3>* outputImage, rg::Stream* s = nullptr)
{
	rg::rad::AttenuationToHU<InputPixelType, OutputPixelType>::execute(attenuationImage, waterAttenuation, outputImage, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Attenuation to HU
/// 		In the 3D attenuation volume, the slice at a specific idx position is converted into a CT number and
///			saved in the resulting image.
///
/// @tparam	InputPixelType	Input pixel type (float or RgHalf)
/// @tparam	OutputPixelType	Output pixel type. (short or ushort)
/// @param 		   	attenuationImage	The attenuation image. The resulting volume of Backprojection
/// @param 		   	waterAttenuation	The water attenuation coefficient.
/// @param 		   	idx					Zero-based index of the volume.
/// @param 		   	outputImage			The output image converted to CT number.

template <typename InputPixelType, typename OutputPixelType>
static inline void rgAttenuationToHU(rg::Image<InputPixelType, 3>* attenuationImage, float waterAttenuation, uint idx, rg::Image<OutputPixelType, 2>* outputImage, rg::Stream* s = nullptr)
{
	rg::rad::AttenuationToHU<InputPixelType, OutputPixelType>::execute(attenuationImage->createSlice(idx).get(), waterAttenuation, outputImage, s);
}