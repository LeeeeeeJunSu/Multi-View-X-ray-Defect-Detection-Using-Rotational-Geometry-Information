///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageMorphology.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 In image processing, morphology is a technique for handling images from a morphological 
	/// 		point of view. Morphology is used very usefully in the form of pre-processing or post-processing 
	/// 		in various image processing systems. 
	/// 		 A simple form of morphology technique is used to remove noise or holes in an image, or to describe 
	/// 		 the shape of an object.
	/// 		  Among the morphological techniques, the most basic operations are erosion and dilation operations. 
	/// 		 The erosion operation generally has an effect of eroding (carving) the shape of an object in an image, 
	/// 		 and dilation produces a result of expanding the object area. The rest of the operations can be created 
	/// 		 using a combination of erosion and dilation operations.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image.
	/// 			
	/// @sa @ref Ip3_10 "Morphology Operation"

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageMorphology
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute Erosion operation.
		/// 		
		/// @image html "ip_3_10_MorphologyErosion.jpg"
		/// @image latex "ip_3_10_MorphologyErosion.jpg" width=0.9\textwidth
		/// 
		/// @param          inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpErosionDilation "Erosion / Dilation Operations"

		static void erode(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute dilation operation.
		/// 		
		/// @image html "ip_3_10_MorphologyDilation.jpg"
		/// @image latex "ip_3_10_MorphologyDilation.jpg" width=0.9\textwidth
		///
		/// @param          inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpErosionDilation "Erosion / Dilation Operations"
		
		static void dilate(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute opening operation.
		/// 		The opening operation applies the dilation operation after the erosion operation.
		/// 
		/// @code{.cpp}
		///		output = dilate(erode(input));
		///	@endcode
		/// @image html "ip_3_10_MorphologyOpen.jpg"
		/// @image latex "ip_3_10_MorphologyOpen.jpg" width=1.0\textwidth
		///
		/// @param          inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param         	outputImage	The output image.
		/// 				
		/// @sa @ref MorpOpening "Opening operation"
		
		static void open(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute closing operation.
		/// 		The closing operation applies the erosion operation after the dilation operation.
		///
		/// @code{.cpp}
		///		output = erode(dilate(input));
		///	@endcode
		///	@image html "ip_3_10_MorphologyClosing.jpg"
		/// @image latex "ip_3_10_MorphologyClosing.jpg" width=1.0\textwidth
		///			
		/// @param          inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpClosing "Closing Operations"
		
		static void close(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute Tophats operation.
		/// 		It is used to isolate bright areas in an image. The following formula will help you understand the top-hat operation.
		/// 		
		/// @code{.cpp}
		///		top - hat = src - opening(src)
		///	@endcode
		///	@image html "ip_3_10_MorphologyTopHat.jpg"
		/// @image latex "ip_3_10_MorphologyTopHat.jpg" width=1.0\textwidth
		///		   
		/// @param          inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpTopHat "Top-Hat Operations"

		static void tophat(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute Blackhats operation.
		///
		/// @code{.cpp}
		///		black - hat = closing(src) - src
		///	@endcode
		///	@image html "ip_3_10_MorphologyBlackHat.jpg"
		///	@image latex "ip_3_10_MorphologyBlackHat.jpg" width=1.0\textwidth
		///		   
		/// @param         	inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpBlackHat "Black-Hat"


		static void blackhat(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	execute Gradients operation.
		///
		/// @code{.cpp}
		///		gradient = dilate(src) - erode(src)
		///	@endcode
		///			
		/// @param         	inputImage 	The input image.
		/// @param 		   	kernelSize 	Size of the kernel.
		/// @param 		   	iteration  	The iteration count of morphology operations.
		/// @param          outputImage	The output image.
		/// 				
		/// @sa @ref MorpGradient "Gradient Operations"


		static void gradient(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage);
	};
}




/// @ingroup IPEnum
/// @IPEnum
/// @brief	RgMorphologyOperationConstant
enum RgMorphologyOperationConstant { 
	Erode, 		///< Erode
	Dilate, 	///< Dilate
	Open, 		///< Open
	Close, 		///< Close
	TopHat, 	///< TopHat
	BlackHat, 	///< BlackHat
	Gradient	///< Gradient
};

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 In image processing, morphology is a technique for handling images from a morphological 
/// 		point of view. Morphology is used very usefully in the form of pre-processing or post-processing 
/// 		in various image processing systems. 
/// 		 A simple form of morphology technique is used to remove noise or holes in an image, or to describe 
/// 		 the shape of an object.
/// 		  Among the morphological techniques, the most basic operations are erosion and dilation operations. 
/// 		 The erosion operation generally has an effect of eroding (carving) the shape of an object in an image, 
/// 		 and dilation produces a result of expanding the object area. The rest of the operations can be created 
/// 		 using a combination of erosion and dilation operations.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	method	  	The method.
/// @param 		   	kernelSize	Size of the kernel.
/// @param 		   	iteration 	The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 		
/// @sa ImageMorphology
/// @sa @ref Ip3_10 "Morphology Operation"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorphology(
	rg::Image<T, Dim>* inputImage, RgMorphologyOperationConstant method, const rg::Size<uint, Dim>& kernelSize, int iteration)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	switch (method)
	{
	case Erode:
		rg::ImageMorphology<T, Dim>::erode(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case Dilate:
		rg::ImageMorphology<T, Dim>::dilate(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case Open:
		rg::ImageMorphology<T, Dim>::open(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case Close:
		rg::ImageMorphology<T, Dim>::close(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case TopHat:
		rg::ImageMorphology<T, Dim>::tophat(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case BlackHat:
		rg::ImageMorphology<T, Dim>::blackhat(inputImage, kernelSize, iteration, outputImage.get());
		break;
	case Gradient:
		rg::ImageMorphology<T, Dim>::gradient(inputImage, kernelSize, iteration, outputImage.get());
		break;
	}
	
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	 In image processing, morphology is a technique for handling images from a morphological 
/// 		point of view. Morphology is used very usefully in the form of pre-processing or post-processing 
/// 		in various image processing systems. 
/// 		 A simple form of morphology technique is used to remove noise or holes in an image, or to describe 
/// 		 the shape of an object.
/// 		  Among the morphological techniques, the most basic operations are erosion and dilation operations. 
/// 		 The erosion operation generally has an effect of eroding (carving) the shape of an object in an image, 
/// 		 and dilation produces a result of expanding the object area. The rest of the operations can be created 
/// 		 using a combination of erosion and dilation operations.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage 	The input image.
/// @param 		   	method	   	The method.
/// @param 		   	kernelSize 	Size of the kernel.
/// @param 		   	iteration  	The iteration count of morphology operations.
/// @param          outputImage	The output image.
/// 				
/// @sa ImageMorphology
/// @sa @ref Ip3_10 "Morphology Operation"

template <typename T, uint Dim>
void rgImageMorphology(rg::Image<T, Dim>* inputImage, RgMorphologyOperationConstant method, const rg::Size<uint, Dim>& kernelSize, int iteration, rg::Image<T, Dim>* outputImage)
{
	switch (method)
	{
	case Erode:
		rg::ImageMorphology<T, Dim>::erode(inputImage, kernelSize, iteration, outputImage);
		break;
	case Dilate:
		rg::ImageMorphology<T, Dim>::dilate(inputImage, kernelSize, iteration, outputImage);
		break;
	case Open:
		rg::ImageMorphology<T, Dim>::open(inputImage, kernelSize, iteration, outputImage);
		break;
	case Close:
		rg::ImageMorphology<T, Dim>::close(inputImage, kernelSize, iteration, outputImage);
		break;
	case TopHat:
		rg::ImageMorphology<T, Dim>::tophat(inputImage, kernelSize, iteration, outputImage);
		break;
	case BlackHat:
		rg::ImageMorphology<T, Dim>::blackhat(inputImage, kernelSize, iteration, outputImage);
		break;
	case Gradient:
		rg::ImageMorphology<T, Dim>::gradient(inputImage, kernelSize, iteration, outputImage);
		break;
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Erosion operation.
/// @image html "ip_3_10_MorphologyErosion.jpg"
/// @image latex "ip_3_10_MorphologyErosion.jpg" width=0.9\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpErosionDilation "Erosion / Dilation Operations"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageErode(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint,Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::erode(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute dilation operation.
/// 		
/// @image html "ip_3_10_MorphologyDilation.jpg"
/// @image latex "ip_3_10_MorphologyDilation.jpg" width=0.9\textwidth
/// 	   
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpErosionDilation "Erosion / Dilation Operations"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageDilate(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::dilate(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute opening operation.
/// 		The opening operation applies the dilation operation after the erosion operation.
/// 
/// @code{.cpp}
///		output = dilate(erode(input));
///	@endcode
/// @image html "ip_3_10_MorphologyOpen.jpg"
/// @image latex "ip_3_10_MorphologyOpen.jpg" width=1.0\textwidth
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpOpening "Opening operation"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorpOpen(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::open(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute closing operation.
/// 		The closing operation applies the erosion operation after the dilation operation.
///
/// @code{.cpp}
///		output = erode(dilate(input));
///	@endcode
///	@image html "ip_3_10_MorphologyClosing.jpg"
/// @image latex "ip_3_10_MorphologyClosing.jpg" width=1.0\textwidth
///	
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpClosing "Closing Operations"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorpClose(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::close(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Tophats operation.
/// 		It is used to isolate bright areas in an image. The following formula will help you understand the top-hat operation.
/// 		
/// @code{.cpp}
///		top - hat = src - opening(src)
///	@endcode
///	@image html "ip_3_10_MorphologyTopHat.jpg"
/// @image latex "ip_3_10_MorphologyTopHat.jpg" width=1.0\textwidth
///		   
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpTopHat "Top-Hat Operations"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorpTopHat(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::tophat(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Blackhats operation.
///
/// @code{.cpp}
///		black - hat = closing(src) - src
///	@endcode
///	@image html "ip_3_10_MorphologyBlackHat.jpg"
/// @image latex "ip_3_10_MorphologyBlackHat.jpg" width=1.0\textwidth
/// 
///		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpBlackHat "Black-Hat"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorpBlackHat(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::blackhat(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Gradients operation.
///
/// @code{.cpp}
///		gradient = dilate(src) - erode(src)
///	@endcode
///		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage	The input image.
/// @param 		   	kernelSize	(Optional) Size of the kernel.
/// @param 		   	parameter3	The third parameter.
/// @param 		   	iteration 	(Optional) The iteration count of morphology operations.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer.
/// 				
/// @sa @ref MorpGradient "Gradient Operations"

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageMorpGradient(rg::Image<T, Dim>* inputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	auto outputImage = inputImage->copy(RgCopyNoPixels);
	rg::ImageMorphology<T, Dim>::gradient(inputImage, kernelSize, iteration, outputImage.get());
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Erosion operation.
/// 		
/// @image html "ip_3_10_MorphologyErosion.jpg"
/// @image latex "ip_3_10_MorphologyErosion.jpg" width=0.9\textwidth
/// 
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          	inputImage 	The input image.
/// @param          	outputImage	The output image.
/// @param 		   	kernelSize 	(Optional) Size of the kernel.
/// @param 		   	iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageErode(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{rg::ImageMorphology<T, Dim>::erode(inputImage, kernelSize, iteration, outputImage);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute dilation operation.
/// 		
/// @image html "ip_3_10_MorphologyDilation.jpg"
/// @image latex "ip_3_10_MorphologyDilation.jpg" width=0.9\textwidth
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          	inputImage 	The input image.
/// @param          	outputImage	The output image.
/// @param 		   	kernelSize 	(Optional) Size of the kernel.
/// @param 		   	iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageDilate(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::dilate(inputImage, kernelSize, iteration, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute opening operation.
/// 		The opening operation applies the dilation operation after the erosion operation.
/// 
/// @code{.cpp}
///		output = dilate(erode(input));
///	@endcode
/// @image html "ip_3_10_MorphologyOpen.jpg"
/// @image latex "ip_3_10_MorphologyOpen.jpg" width=1.0\textwidth
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param  inputImage 	The input image.
/// @param  outputImage	The output image.
/// @param 	kernelSize 	(Optional) Size of the kernel.
/// @param 	iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageMorpOpen(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::open(inputImage, kernelSize, iteration, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute closing operation.
/// 		The closing operation applies the erosion operation after the dilation operation.
///
/// @code{.cpp}
///		output = erode(dilate(input));
///	@endcode
///	@image html "ip_3_10_MorphologyClosing.jpg"
/// @image latex "ip_3_10_MorphologyClosing.jpg" width=1.0\textwidth
///		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param      inputImage 	The input image.
/// @param      outputImage	The output image.
/// @param 		kernelSize 	(Optional) Size of the kernel.
/// @param 		iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageMorpClose(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::close(inputImage, kernelSize, iteration, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Tophats operation.
/// 		It is used to isolate bright areas in an image. The following formula will help you understand the top-hat operation.
/// 		
/// @code{.cpp}
///		top - hat = src - opening(src)
///	@endcode
///	@image html "ip_3_10_MorphologyTopHat.jpg"
/// @image latex "ip_3_10_MorphologyTopHat.jpg" width=1.0\textwidth
///		   
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param  inputImage 	The input image.
/// @param	outputImage	The output image.
/// @param 	kernelSize 	(Optional) Size of the kernel.
/// @param 	iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageMorpTopHat(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::tophat(inputImage, kernelSize, iteration, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Blackhats operation.
///
/// @code{.cpp}
///		black - hat = closing(src) - src
///	@endcode
///	@image html "ip_3_10_MorphologyBlackHat.jpg"
/// @image latex "ip_3_10_MorphologyBlackHat.jpg" width=1.0\textwidth
///		   
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param          inputImage 	The input image.
/// @param          outputImage	The output image.
/// @param 		   	kernelSize 	(Optional) Size of the kernel.
/// @param 		   	iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageMorpBlackHat(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::blackhat(inputImage, kernelSize, iteration, outputImage);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	execute Gradients operation.
///
/// @code{.cpp}
///		gradient = dilate(src) - erode(src)
///	@endcode
///			
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param       inputImage 	The input image.
/// @param       outputImage	The output image.
/// @param 		 kernelSize 	(Optional) Size of the kernel.
/// @param 		 iteration  	(Optional) The iteration count of morphology operations.

template <typename T, uint Dim>
void rgImageMorpGradient(rg::Image<T, Dim>* inputImage, rg::Image<T, Dim>* outputImage, const rg::Size<uint, Dim>& kernelSize = rg::Size<uint, Dim>(3), int iteration = 1)
{
	rg::ImageMorphology<T, Dim>::gradient(inputImage, kernelSize, iteration, outputImage);
}