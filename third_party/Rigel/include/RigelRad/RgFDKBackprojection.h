#pragma once
#include "RgProjectionGeometry.hpp"



namespace rg
{
	class Stream;

	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Declares the FDK backprojection class
		/// 		The latter part of FDK, is performed.
		/// 		Back-projects the specified Projection accordingto the geometry passed as an argument.
		/// 		Therefore, the Projection delivered to Backprojection must explicitly designate
		/// 		the index of projections on the set geometry.
		/// 		
		/// 		FDKBackprojection is different from simple backprojection in that it allows more accurate results 
		/// 		to be obtained in the conebeam environment, such as correction of the weighting factor and rotation 
		/// 		angle in the conebeam geometry environment.
		/// 		
		/// @image html "rad4.2_BackProjection.png"
		/// @image latex "rad4.2_BackProjection.png" width=0.8\textwidth
		/// 		
		/// @sa @ref SubSecBackprojection "Backprojection",  rg::rad::Backprojection
		
		class RIGELRAD_API FDKBackprojection
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param 		   	inputImage 	The input image. (filtered projection)
			/// @param			geometry   	The geometry.
			/// @param 		   	outputImage	The output image.
			/// @param 		   	mask	   	(Optional) mask==0 voxel 은 backprojection 을 건너뛴다.
			/// 							outputImage 와 같은 size/memtype/device 여야 하며 PixelDriven 알고리즘만 지원.

			static void execute(RgImage2f* inputImage, ProjectionGeometry<3>* geometry, RgImage3f* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm, Stream* stream = nullptr, bool showExtraFOV = false, Image<uchar, 3>* mask = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param 		   	inputImage 	The input image. (filtered projection)
			/// @param			geometry   	The geometry.
			/// @param 		   	outputImage	The output volume.
			/// @param 		   	mask	   	(Optional) half 이미지에서는 아직 지원하지 않는다.

			static void execute(RgImage2h* inputImage, ProjectionGeometry<3>* geometry, RgImage3h* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm, Stream* stream = nullptr, bool showExtraFOV = false, Image<uchar, 3>* mask = nullptr);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk backprojection
///
/// @param 		   	inputImage 	The input image. (filtered projection)
/// @param        geometry   	The geometry.
/// @param 		   	outputImage	The output volume.

inline void rgFDKBackprojection(RgImage2fPtr inputImage, typename rg::rad::ProjectionGeometry<3>::Pointer geometry, RgImage3fPtr outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, rg::Stream* stream = nullptr, bool showExtraFOV = false, rg::Image<uchar, 3>* mask = nullptr)
{
	rg::rad::FDKBackprojection::execute(inputImage.get(), geometry.get(), outputImage.get(), algorithm, stream, showExtraFOV, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk backprojection
///
/// @param 		   	inputImage 	The input image. (filtered projection)
/// @param        geometry   	The geometry.
/// @param 		   	outputImage	The output volume.

inline void rgFDKBackprojection(RgImage2hPtr inputImage, typename rg::rad::ProjectionGeometry<3>::Pointer geometry, RgImage3hPtr outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, rg::Stream* stream = nullptr, bool showExtraFOV = false, rg::Image<uchar, 3>* mask = nullptr)
{
	rg::rad::FDKBackprojection::execute(inputImage.get(), geometry.get(), outputImage.get(), algorithm, stream, showExtraFOV, mask);
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk backprojection
///
/// @param 		   	inputImage 	The input image. (filtered projection)
/// @param        geometry   	The geometry.
/// @param 		   	outputImage	The output volume.

inline void rgFDKBackprojection(RgImage2f* inputImage, rg::rad::ProjectionGeometry<3>* geometry, RgImage3f* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, rg::Stream* stream = nullptr, bool showExtraFOV = false, rg::Image<uchar, 3>* mask = nullptr)
{
	rg::rad::FDKBackprojection::execute(inputImage, geometry, outputImage, algorithm, stream, showExtraFOV, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk backprojection
///
/// @param 		   	inputImage 	The input image. (filtered projection)
/// @param        geometry   	The geometry.
/// @param 		   	outputImage	The output volume.

inline void rgFDKBackprojection(RgImage2h* inputImage, rg::rad::ProjectionGeometry<3>* geometry, RgImage3h* outputImage, rg::rad::BackprojectionAlgorithmConstants algorithm = rg::rad::BackprojectionAlgorithmConstants::PixelDriven, rg::Stream* stream = nullptr, bool showExtraFOV = false, rg::Image<uchar, 3>* mask = nullptr)
{
	rg::rad::FDKBackprojection::execute(inputImage, geometry, outputImage, algorithm, stream, showExtraFOV, mask);
}






