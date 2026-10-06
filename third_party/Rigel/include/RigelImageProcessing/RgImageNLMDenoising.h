///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageNLMDenoising.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	/// @ingroup IPEnum
	/// @brief	Searching Window size for Non-local means filter
	enum NLMWindowSize { 
		NLM_3x3 = 1,		///< 3x3 window
		NLM_5x5 = 2,		///< 5x5 window
		NLM_7x7 = 3,		///< 7x7 window 
		NLM_9x9 = 4, 		///< 9x9 window
		NLM_11x11 = 5, 		///< 11x11 window
		NLM_13x13 = 6		///< 13x13 window
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A Non-local means denoising image filter.
	/// 		 Non-local means filters remove noise very effectively while preserving detail.
	///			The Non-Local Means (NLM) filter is an advanced image processing technique used for reducing noise while preserving the essential structures and details of an image.
	///			The underlying principle of the NLM filter is that there are repetitive patterns and textures in many parts of an image. Therefore, even distant parts of an image can contribute to the denoising process of any given area.
	/// 
	///			**Advantages:**
	/// 
	///			@li Effective Noise Reduction : NLM is particularly effective at removing noise while preserving edgesand fine details.
	///			@li Adaptive : It adapts to the variable structure across the image, as the filtering strength varies depending on the textureand structure of the image regions.
	/// 
	///			**Disadvantages :**
	/// 
	///			@li Computational Intensity : Searching for similar patches over large areasand computing weights for each can be computationally expensive.
	///			@li Parameter Sensitivity : The performance of the NLM depends heavily on the right settings for parameters like patch sizeand the size of the searching window.
	/// 		 
	/// @image html "ip_nlm_example.png"
	/// @image latex "ip_nlm_example.png" width=1.0\textwidth
	///
	/// @tparam	T  	Generic type parameter for input/output image.
	/// @tparam	Dim	Dimension of Image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageNLMDenoising
	{	
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates scratch buffer to improve performance.
		///
		/// @param         	inputImage	The input image.
		///
		/// @return	The new scratch buffer.

		static ScratchBuffer<T, Dim> createScratchBuffer(Image<T, Dim>* inputImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Non-local means filtering
		///
		/// @param  inputImage   	The input image
		/// @param 	noise		 	Enter the level to be judged as noise. Generally, a standard deviation value of flat areas within an image is adequate.
		/// @param 	filterStrenth	The filter strenth. It has a value between 0 and 1.
		/// @param 	WindowSize   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
		///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
		///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
		/// 
		/// @param  outputImage  	The output image.
		/// @param  buffer		 	The scratch buffer to improve performance.

		static void execute(Image<T, Dim>* inputImage, float noise, float filterStrenth, NLMWindowSize WindowSize, Image<T, Dim>* outputImage, ScratchBuffer<T, Dim>* buffer, Stream* s);



		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Naive Non-local means filtering
		///			A version of the function that receives both the window size and the patch size as input arguments.
		///
		/// @param  inputImage   	The input image
		/// @param 	noise		 	Enter the level to be judged as noise. Generally, a standard deviation value of flat areas within an image is adequate.
		/// @param 	filterStrenth	The filter strenth. It has a value between 0 and 1.
		/// @param 	WindowRadius   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
		///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
		///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
		/// 
		/// @param 	PatchRadius   	The "patch size" refers to the dimensions of the small block or area around each pixel that is considered for noise reduction. This patch is used to compare with other patches in the image to determine the similarity between them. The idea is that similar patches (even if they are far apart in the image) can be used to reconstruct or denoise the current patch. Typically, the patch size might be a small square (e.g., 5x5, 7x7 pixels), and this size affects the granularity of comparison:
		///							@li LSmaller patch sizes can adapt better to fine details in the image but might be less effective in removing noise because they include less image information.
		///							@li LLarger patch sizes can encapsulate more details, leading to better noise reduction, but they might also blur fine detailsand edges.
		/// @param  outputImage  	The output image.
		/// @param  buffer		 	The scratch buffer to improve performance.
		static void execute(Image<T, Dim>* inputImage, float noise, float filterStrenth, const rg::Vector<int, Dim>& WindowRadius, const rg::Vector<int, Dim>& PatchRadius, Image<T, Dim>* outputImage, Stream* s);
	};


	enum NLMAxis { 
		NLMAxisX,
		NLMAxisY 
	};


	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageNLMDenoising1D
	{
	public:
		static void execute(Image<T, 2>* inputImage, float noise, float filterStrenth, NLMWindowSize WindowSize, NLMAxis ProcessingAxis, Image<T, 2>* outputImage, Stream* s);
	};
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A Non-local means denoising image filter.
/// 		 Non-local means filters remove noise very effectively while preserving detail.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	inputImage   	The input image
/// @param 		   	noise		 	The noise.
/// @param 		   	filterStrenth	The filter strenth. It has a value between 0 and 1.
/// @param 			WindowRadius   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
/// 
/// @param         	outputImage  	The output image.
/// @param         	buffer		 	(Optional) The buffer.
/// 								
/// @sa ImageNLMDenoising

template <typename T, uint Dim>
void rgImageNLMDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, rg::NLMWindowSize WindowSize, rg::Image<T, Dim>* outputImage, rg::ScratchBuffer<T, Dim>* buffer = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageNLMDenoising<T, Dim>::execute(inputImage, noise, filterStrenth, WindowSize, outputImage, buffer, s);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A Non-local means denoising image filter.
/// 		 Non-local means filters remove noise very effectively while preserving detail.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	inputImage   	The input image
/// @param 		   	noise		 	The noise.
/// @param 		   	filterStrenth	The filter strenth. It has a value between 0 and 1.
/// @param 			WindowRadius   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
/// 
/// @param 			PatchRadius   	The "patch size" refers to the dimensions of the small block or area around each pixel that is considered for noise reduction. This patch is used to compare with other patches in the image to determine the similarity between them. The idea is that similar patches (even if they are far apart in the image) can be used to reconstruct or denoise the current patch. Typically, the patch size might be a small square (e.g., 5x5, 7x7 pixels), and this size affects the granularity of comparison:
///							@li LSmaller patch sizes can adapt better to fine details in the image but might be less effective in removing noise because they include less image information.
///							@li LLarger patch sizes can encapsulate more details, leading to better noise reduction, but they might also blur fine detailsand edges.
/// @param         	outputImage  	The output image.
/// @param         	s		 		(Optional) CUDA stream.
/// 								
/// @sa ImageNLMDenoising

template <typename T, uint Dim>
void rgImageNLMDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, const rg::Vector<int, Dim>& WindowRadius, const rg::Vector<int, Dim>& PatchRadius, rg::Image<T, Dim>* outputImage, rg::Stream* s = nullptr)
{
	rg::ImageNLMDenoising<T, Dim>::execute(inputImage, noise, filterStrenth, WindowRadius, PatchRadius, outputImage, s);
}





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A Non-local means denoising image filter.
/// 		 Non-local means filters remove noise very effectively while preserving detail.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	inputImage   	The input image
/// @param 		   	noise		 	The noise.
/// @param 		   	filterStrenth	The filter strenth. It has a value between 0 and 1.
/// @param 			WindowRadius   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
/// 
/// @param         	buffer		 	(Optional) The buffer.
/// @param         	s		 		(Optional) CUDA stream.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image
/// 								
/// @sa ImageNLMDenoising


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer 
	rgImageNLMDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, rg::NLMWindowSize WindowSize = rg::NLMWindowSize::NLM_7x7, rg::ScratchBuffer<T, Dim>* buffer = nullptr, rg::Stream* s = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageNLMDenoising<T, Dim>::execute(inputImage, noise, filterStrenth, WindowSize, output.get(), buffer, s);
	return output;
}





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A Non-local means denoising image filter.
/// 		 Non-local means filters remove noise very effectively while preserving detail.
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	inputImage   	The input image
/// @param 		   	noise		 	The noise.
/// @param 		   	filterStrenth	The filter strenth. It has a value between 0 and 1.
/// @param 			WindowRadius   	The "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
/// 
/// @param 			PatchRadius   	The "patch size" refers to the dimensions of the small block or area around each pixel that is considered for noise reduction. This patch is used to compare with other patches in the image to determine the similarity between them. The idea is that similar patches (even if they are far apart in the image) can be used to reconstruct or denoise the current patch. Typically, the patch size might be a small square (e.g., 5x5, 7x7 pixels), and this size affects the granularity of comparison:
///							@li LSmaller patch sizes can adapt better to fine details in the image but might be less effective in removing noise because they include less image information.
///							@li LLarger patch sizes can encapsulate more details, leading to better noise reduction, but they might also blur fine detailsand edges.
/// @param         	s		 		(Optional) CUDA stream.
/// 
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of output image
/// 								
/// @sa ImageNLMDenoising

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer
rgImageNLMDenoising(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, const rg::Vector<int, Dim>& WindowRadius, const rg::Vector<int, Dim>& PatchRadius, rg::Stream* s = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageNLMDenoising<T, Dim>::execute(inputImage, noise, filterStrenth, WindowRadius, PatchRadius, output.get(), s);
	return output;
}







template <typename T, uint Dim>
void rgImageNLMDenoising1D(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, rg::NLMWindowSize WindowSize, rg::NLMAxis axis, rg::Image<T, Dim>* outputImage, rg::Stream* s = nullptr)
{
	rg::ImageNLMDenoising1D<T>::execute(inputImage, noise, filterStrenth, WindowSize, axis, outputImage, s);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer
rgImageNLMDenoising1D(rg::Image<T, Dim>* inputImage, float noise, float filterStrenth, rg::NLMWindowSize WindowSize, rg::NLMAxis axis, rg::Stream* s = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageNLMDenoising1D<T>::execute(inputImage, noise, filterStrenth, WindowSize, axis, output.get(), s);
	return output;
}