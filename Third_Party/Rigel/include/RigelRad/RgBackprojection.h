#pragma once
#include "RgProjectionGeometry.hpp"



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A Backprojection api.
		/// 		Backprojection, the latter part of FBP (Filtered Backprojection), is performed.
		/// 		Back-projects the specified Projection accordingto the geometry passed as an argument.
		/// 		Therefore, the Projection delivered to Backprojection must explicitly designate 
		/// 		the index of projections on the set geometry.
		/// 		
		/// @tparam	T	Image pixel type (float or RgHalf)
		/// 						
		/// @image html "rad4.2_BackProjection.png"
		/// @image latex "rad4.2_BackProjection.png" width=0.7\textwidth
		/// 		
		/// @sa @ref SubSecBackprojection
		
		template <typename T>
		class RIGELRAD_API Backprojection
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param	inputImage 	The input image. (projection)
			/// @param	geometry   	The geometry.
			/// @param	outputImage	The output volume.
			/// @param	mask	   	(Optional) mask==0 voxel 은 backprojection 을 건너뛴다.
			/// 					outputImage 와 같은 size/memtype/device 여야 하며 PixelDriven + float 만 지원.

			static void execute(Image<T, 2>* inputImage, ProjectionGeometry<3>* geometry, Image<T, 3>* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm, bool zeroOutOfRegion, rg::Stream* stream = nullptr, bool showExtraFOV = false, Image<uchar, 3>* mask = nullptr);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param	sinogram   	The sinogram. (projection)
			/// @param	geometry   	The geometry.
			/// @param	outputSlice	The output slice.

			static void execute(Image<T, 2>* sinogram, ProjectionGeometry<2>* geometry, Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm, bool zeroOutOfRegion, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param	sinogram   	The sinogram. (projection)
			/// @param	geometry   	The geometry.
			/// @param	outputSlice	The output slice.

			static void execute(Image<T, 1>* sinogram, ProjectionGeometry<2>* geometry, Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm, bool zeroOutOfRegion);


			static void backprojectionOfOnes(ImageInfo<1>* sinogramInfo, ProjectionGeometry<2>* geometry, Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm, rg::Stream* stream);

			static void backprojectionOfOnes(ImageInfo<2>* inputImageInfo, ProjectionGeometry<3>* geometry, Image<T, 3>* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm, rg::Stream* stream, bool showExtraFOV = false);



			
			// Internal Use
			static void execute_preview(Image<T, 2>* sinogramRowSet, ProjectionGeometry<2>* geometry, Image<T, 3>* outputSliceList);

			// Internal Use
			static void backprojectionOfOnes_preview(ImageInfo<1>* sinogramInfo, ProjectionGeometry<2>* geometry, Image<T, 3>* outputSlice);
		};
	}
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Backprojections
/// @tparam	T	Image pixel type (float or RgHalf)
/// @param	inputImage 	The input image. (filtered projection)
/// @param	geometry   	The geometry.
/// @param	outputImage	The output volume. (reconstruction result)
template <typename T>
inline void rgBackprojection(rg::Image<T, 2>* inputImage, rg::rad::ProjectionGeometry<3>* geometry, rg::Image<T, 3>* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, bool zeroOutOfRegion = true, rg::Stream* stream = nullptr, bool showExtraFOV = false, rg::Image<uchar, 3>* mask = nullptr)
{
	rg::rad::Backprojection<T>::execute(inputImage, geometry, outputImage, algorithm, zeroOutOfRegion, stream, showExtraFOV, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Backprojections
/// @tparam	T	Image pixel type (float or RgHalf)
/// @param	sinogram   	The sinogram. (filtered projection)
/// @param	geometry   	The geometry.
/// @param	outputSlice	The output slice.(reconstruction result)
template <typename T>
inline void rgBackprojection(rg::Image<T, 2>* sinogram, rg::rad::ProjectionGeometry<2>* geometry, rg::Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, bool zeroOutOfRegion = true, bool showExtraFOV = false)
{
	rg::rad::Backprojection<T>::execute(sinogram, geometry, outputSlice, algorithm, zeroOutOfRegion, nullptr);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Backprojections
/// @tparam	T	Image pixel type (float or RgHalf)
/// @param	sinogram   	The sinogram. (filtered projection)
/// @param	geometry   	The geometry.
/// @param	outputSlice	The output slice.(reconstruction result)
template <typename T>
inline void rgBackprojection(rg::Image<T, 1>* sinogram, rg::rad::ProjectionGeometry<2>* geometry, rg::Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, bool zeroOutOfRegion = true)
{
	rg::rad::Backprojection<T>::execute(sinogram, geometry, outputSlice, algorithm, zeroOutOfRegion);
}


template <typename T>
inline void rgBackprojectionOfOnes(rg::ImageInfo<1>* sinogramInfo, rg::rad::ProjectionGeometry<2>* geometry, rg::Image<T, 2>* outputSlice, rg::rad::BackprojectionAlgorithmConstants algorithm, rg::Stream* s = nullptr) 
{
	rg::rad::Backprojection<T>::backprojectionOfOnes(sinogramInfo, geometry, outputSlice, algorithm, s);
}

template <typename T>
inline void rgBackprojectionOfOnes(rg::ImageInfo<2>* inputImageInfo, rg::rad::ProjectionGeometry<3>* geometry, rg::Image<T, 3>* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm, rg::Stream* s = nullptr)
{
	rg::rad::Backprojection<T>::backprojectionOfOnes(inputImageInfo, geometry, outputImage, algorithm, s);
}

