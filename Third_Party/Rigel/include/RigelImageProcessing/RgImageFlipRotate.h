///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageFlipRotate.h

#pragma once


namespace rg
{
	/// @ingroup IPEnum
	/// @brief Constant for FlipRotate .
	/// @image html "ip_3_9_Transform_FlipRotate.jpg"
	/// @image latex "ip_3_9_Transform_FlipRotate.jpg" width=0.7\textwidth
	/// @sa rg::ImageFlipRotate
	enum FlipRotateConstants	
	{
		FlipRotateNone,		///< An enum constant representing the none option
		HorizontalFlip,		///< An enum constant representing the horizontal flip option
		VerticalFlip,		///< An enum constant representing the vertical flip option
		Rotate90,			///< An enum constant representing the rotate 90 degrees option on clockwise
		Rotate180,			///< An enum constant representing the rotate 180 degrees option on clockwise
		Rotate270,			///< An enum constant representing the rotate 270 degrees option on clockwise
		FlipAndRotate90,	///< An enum constant representing the flip and rotate 90 degrees option on clockwise
		FlipAndRotate270,	///< An enum constant representing the flip and rotate 270 degrees option on clockwise
		RotateX90,			///< An enum constant representing the rotate 90 degrees regard to x axis option on clockwise
		RotateX270,			///< An enum constant representing the rotate 270 degrees regard to x axis option on clockwise
		RotateY90,			///< An enum constant representing the rotate 90 degrees regard to y axis option on clockwise
		RotateY270,			///< An enum constant representing the rotate 270 degrees regard to y axis option on clockwise
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A ImageFlipRotate api.
	///
	/// @tparam	T	Generic type parameter for input / output image
	/// 			
	/// @sa rg::FlipRotateConstants 

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageFlipRotate
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes flip and rotate for 2D image
		///
		/// @param		input	   	The input.
		/// @param		output	   	The output.
		/// @param		orientation	The orientation for flip and rotation .
		/// 							
		/// @image html "ip_3_9_Transform_FlipRotate.jpg"
		/// @image latex "ip_3_9_Transform_FlipRotate.jpg" width=0.7\textwidth

		static void execute(rg::Image<T, 2>* input, rg::Image<T, 2>* output, FlipRotateConstants orientation);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes flip and rotate for 3D image
		///
		/// @param		input	   	The input.
		/// @param		output	   	The output.
		/// @param		orientation	The orientation for flip and rotation 

		static void execute(rg::Image<T, 3>* input, rg::Image<T, 3>* output, FlipRotateConstants orientation);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes flip and rotate for 2D image
///
/// @tparam	T	Generic type parameter for input / output image
/// 			
/// @param		inputImage	   	The input.
/// @param		outputImage	   	The output.
/// @param		orientation	The orientation for flip and rotation 

template <typename T>
void rgImageFlipRotate(rg::Image<T, 2>* inputImage, rg::FlipRotateConstants orientation, rg::Image<T, 2>* outputImage)
{rg::ImageFlipRotate<T>::execute(inputImage, outputImage, orientation);}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes flip and rotate for 2D image
///
/// @tparam	T	Generic type parameter for input / output image
/// 			
/// @param		inputImage	   	The input.
/// @param		orientation	The orientation for flip and rotation 
///
/// @return		A rg::Image&lt;T,2&gt; object pointer.

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageFlipRotate(rg::Image<T, 2>* inputImage, rg::FlipRotateConstants orientation)
{
	typename rg::Image<T, 2>::Pointer output;
	switch (orientation)
	{
	case rg::Rotate90:
	case rg::Rotate270:
	case rg::FlipAndRotate90:
	case rg::FlipAndRotate270:
		output = rg::Image<T, 2>::New(inputImage->getMemType(), rgSize2u(inputImage->Size[1], inputImage->Size[0]), inputImage->getDeviceID());
		break;
	default:
		output = inputImage->copy(RgCopyNoPixels);
		break;
	}
	rg::ImageFlipRotate<T>::execute(inputImage, output.get(), orientation);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes flip and rotate for 3D image
///
/// @tparam	T	Generic type parameter for input / output image
/// 			
/// @param			inputImage	   	The input.
/// @param 		   	orientation	The orientation.
/// @param        	outputImage	The output image.

template <typename T>
void rgImageFlipRotate(rg::Image<T, 3>* inputImage, rg::FlipRotateConstants orientation, rg::Image<T, 3>* outputImage)
{
	rg::ImageFlipRotate<T>::execute(inputImage, outputImage, orientation);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Executes flip and rotate for 3D image
///
/// @tparam	T		Generic type parameter for input / output image
/// 			
/// @param			inputImage	   	The input.
/// @param 		   	orientation	The orientation.
///
/// @return	A rg::Image&lt;T,3&gt; object pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageFlipRotate(rg::Image<T, 3>* inputImage, rg::FlipRotateConstants orientation)
{
	typename rg::Image<T, 3>::Pointer output;
	RgSize3u OutputSize = inputImage->Size;
	switch (orientation)
	{
	case rg::Rotate90:
	case rg::Rotate270:
	case rg::FlipAndRotate90:
	case rg::FlipAndRotate270:
		OutputSize = rgSize3u(inputImage->Size[1], inputImage->Size[0], inputImage->Size[2]);
		break;
	case rg::RotateX90:
	case rg::RotateX270:
		OutputSize = rgSize3u(inputImage->Size[0], inputImage->Size[2], inputImage->Size[1]);
		break;
	case rg::RotateY90:
	case rg::RotateY270:
		OutputSize = rgSize3u(inputImage->Size[1], inputImage->Size[2], inputImage->Size[0]);
		break;
	default:
		OutputSize = inputImage->Size;
		break;
	}
	output = rg::Image<T, 3>::New(inputImage->getMemType(), OutputSize, inputImage->getDeviceID());
	rgImageFlipRotate(inputImage, orientation, output.get());
	return output;
}

