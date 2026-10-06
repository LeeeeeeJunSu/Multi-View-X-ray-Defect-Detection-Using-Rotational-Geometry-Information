#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	By using the given gain and offset values, the range of values of the input image if linearly transformed
		/// 		according to the following equations.
		/// 		
		/// 		out = (gain * in) + offset
		///
		/// @tparam	T  	Generic type parameter of image
		/// @tparam	Dim	Dimension of the image
		/// @sa rg::rad::RawToAttenuation
		template <typename AttPixelType, typename RawPixelType, uint Dim>
		class RIGELRAD_API AttenuationGainOffset
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param        attenuationImage	The attenuation image. (projection image)
			/// @param        gain				The gain value.
			/// @param        offset			The offset value.
			/// @param        output			The output image.
			static void execute(Image<AttPixelType, Dim>* attenuationImage, float gain, float offset, Image<RawPixelType, Dim>* output, rg::Stream* s);
		};
	}
}


template <typename AttPixelType, typename RawPixelType, uint Dim>
void rgAttenuationGainOffset(
	rg::Image<AttPixelType, Dim>* attenuationImage, float gain, float offset,rg::Image<RawPixelType, Dim>* output, rg::Stream* s = nullptr)
{
	rg::rad::AttenuationGainOffset<AttPixelType, RawPixelType, Dim>::execute(attenuationImage, gain, offset, output, s);
}
