///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgDesignConvolutionKernel.h

#pragma once
#include "RgConvolutionKernel.h"




namespace rg
{
	/// @ingroup IPClass
	/// @brief	A DesignBoxKernel for smoothing
	/// 		A box blur (also known as a box linear filter) is a spatial domain linear filter in which each pixel in the resulting image has a value equal to the average value of its neighboring pixels in the input image. It is a form of low-pass ("blurring") filter. A 3 by 3 box blur ("radius 1") can be written as matrix

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignBoxKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @param        	size	 	The size.
		/// @param 		   	normalize	True to normalize.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> execute(Size<uint, Dim>& size, bool normalize);
	};



	/// @ingroup IPClass
	/// @brief	A DesignLaplacianKernel api.
	/// 		The Laplacian is a isotropic measure of the 2nd spatial derivative of an image. 
	/// 		The Laplacian of an image highlights regions of rapid intensity change and is therefore often used for edge detection. 
	/// 		The Laplacian is often applied to an image that has first been smoothed with something approximating a Gaussian smoothing filter in order to reduce its sensitivity to noise, 
	/// 		and hence the two variants will be described together here. The operator normally takes a single graylevel image as input and produces another graylevel image as output.
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignLaplacianKernel
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Discrete Laplacian kernel parameters.
		///
		/// The kernel is assembled from neighbor groups around the center pixel.
		/// In 2D:
		/// - axialWeight    : 4-neighbor contribution
		/// - diagonalWeight : diagonal 4-neighbor contribution
		///
		/// In 3D:
		/// - axialWeight    : 6 face-neighbor contribution
		/// - edgeWeight     : 12 edge-neighbor contribution
		/// - cornerWeight   : 8 corner-neighbor contribution
		///
		/// When @c normalize is true, all coefficients are scaled so that the sum of positive
		/// neighbor weights becomes 1 while preserving zero-sum behavior.
		struct Param
		{
			float axialWeight = 1.0f;
			float diagonalWeight = 0.0f;
			float edgeWeight = 0.0f;
			float cornerWeight = 0.0f;
			bool normalize = false;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel using the legacy default coefficients.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> execute();

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel with configurable neighbor weights.
		///
		/// @param	param	Laplacian kernel parameters.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;
		static ConvolutionKernel<Dim> execute(const Param& param);
	};

	/// @ingroup IPClass
	/// @brief	A DesignRobertsKernel api.
	/// 		The Roberts Cross operator performs a simple, quick to compute, 2-D spatial gradient measurement on an image. 
	/// 		It thus highlights regions of high spatial frequency which often correspond to edges. In its most common usage, 
	/// 		the input to the operator is a grayscale image, as is the output. Pixel values at each point in the output represent 
	/// 		the estimated absolute magnitude of the spatial gradient of the input image at that point.
	/// 		
	/// 		
	class RIGELIMAGEPROCESSING_API DesignRobertsKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @param	dim	The direction of kernel.
		/// 			0 : for direction x
		/// 			1 : for direction y 
		///
		/// @return	A ConvolutionKernel&lt;2&gt;

		static ConvolutionKernel<2> execute(int dim);
	};

	/// @ingroup IPClass
	/// @brief	A DesignPrewittKernel api.
	/// 		Prewitt is method of edge detection in image processing which calculates the maximum response of a set of convolution kernels to find the local edge 
	/// 		orientation for each pixel. The Prewitt edge detector is an appropriate way to estimate the magnitude and orientation of an edge.
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignPrewittKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @param	dim	The direction of kernel.
		/// 			0 : for direction x
		/// 			1 : for direction y 
		/// 			2 : for directoin z
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> execute(int dim);
	};

	/// @ingroup IPClass
	/// @brief	A DesignFreiChenKernel api.
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API DesignFreiChenKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @param	dim	The direction of kernel.
		///
		/// @return	A ConvolutionKernel&lt;Dim&gt;

		static ConvolutionKernel<Dim> execute(int dim);
	};

	/// @ingroup IPClass
	/// @brief	A DesignUnsharpMaskKernel api.
	/// 		The unsharp filter is a simple sharpening operator which derives its name from the fact that 
	/// 		it enhances edges (and other high frequency components in an image) via a procedure which 
	/// 		subtracts an unsharp, or smoothed, version of an image from the original image.
	/// 		
	/// 		dst(x, y) = org(x,y) - laplacian(x,y)
	///
	/// @note
	/// This fixed 3x3 kernel is kept for compatibility only.
	/// For practical sharpening, prefer [rgImageUnsharpMask] which provides scale-aware
	/// spatial-domain unsharp masking with Gaussian blur and tunable parameters.
	/// 		
	class RIGELIMAGEPROCESSING_API DesignUnsharpMaskKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @return	A ConvolutionKernel&lt;2&gt;

		static ConvolutionKernel<2> execute();
	};

	/// @ingroup IPClass
	/// @brief	A DesignEmbossingKernel api.
	/// 		Image embossing is a technique in which each pixel of an image is replaced either by a highlight or a shadow, 
	/// 		depending on light/dark boundaries on the original image. Low contrast areas are replaced by a gray background. 
	/// 		The filtered image will represent the rate of color change at each location of the original image. Applying an 
	/// 		embossing filter to an image often results in an image resembling a paper or metal embossing of the original image, hence the name.
	class RIGELIMAGEPROCESSING_API DesignEmbossingKernel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create convolution kernel
		///
		/// @return	A ConvolutionKernel&lt;2&gt;

		static ConvolutionKernel<2> execute();
	};
}
