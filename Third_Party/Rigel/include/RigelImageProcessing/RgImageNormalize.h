///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageNormalize.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Normalize the image to have a given mean and standard deviation.
	///
	/// @tparam	T  	Generic type parameter of image
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageNormalize
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Normalize the image to have a given mean and standard deviation.
		///
		/// @param         	input		 	The input image
		/// @param 		   	imposedMean  	The imposed mean.
		/// @param 		   	imposedStddev	The imposed stddev.
		/// @param         	output			 The normalized output image

		static void execute(Image<T, Dim>* input, float imposedMean, float imposedStddev, Image<T, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Normalize the image to have a given mean and standard deviation.
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param 		   	imposedMean  	The imposed mean.
/// @param 		   	imposedStddev	The imposed stddev.
/// @param         	output		 	The normalized output image

template <typename T, uint Dim>
void rgImageNormalize(rg::Image<T, Dim>* input, float imposedMean, float imposedStddev, rg::Image<T, Dim>* output)
{
	rg::ImageNormalize<T, Dim>::execute(input, imposedMean, imposedStddev, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Normalize the image to have a given mean and standard deviation.
///
/// @tparam	T  	Generic type parameter of image
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	input		 	The input image
/// @param 		   	imposedMean  	The imposed mean.
/// @param 		   	imposedStddev	The imposed stddev.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of normalized image

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageNormalize(rg::Image<T, Dim>* input, float imposedMean, float imposedStddev)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageNormalize<T, Dim>::execute(input, imposedMean, imposedStddev, output.get());
	return output;
}