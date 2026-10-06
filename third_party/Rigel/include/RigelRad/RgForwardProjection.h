#pragma once
#include "RigelCore/RgPointSet.h"
#include "RigelCore/RgImageTexture.h"


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A ForwardProjection api. @n
		/// 		A projection image is generated from the CT reconstruction Volume / Slice 
		/// 		representing the linear attenuation coefficient.
		/// 		It is used as a key element in X-ray simulation or iterative reconstruction.
		/// 		
		/// @image html "RgForwardProjection.png"
		/// @image latex "RgForwardProjection.png" width=0.8\textwidth
		/// @sa @ref Rad4_1_1 "X-ray simulation"
		
		template <typename T>
		class RIGELRAD_API ForwardProjection
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Conebeam
			///
			/// @param       inputVolume		The input volume.
			/// @param       geometry			The geometry.
			/// @param       outputProjection	The output projection.

			static void execute(Image<T, 3>* inputVolume, ThreeDGeometry* geometry, Image<T, 2>* outputProjection, ProjectionAlgorithmConstants algorithm, bool additive, Stream* stream = nullptr);

			static void execute(ImageTexture<T, 3>* inputVolume, ThreeDGeometry* geometry, Image<T, 2>* outputProjection, ProjectionAlgorithmConstants algorithm, bool additive, Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Fanbeam
			///
			/// @param       inputImage	The input image.
			/// @param       geometry  	The geometry.
			/// @param       sinogram  	The sinogram.

			static void execute(Image<T, 2>* inputImage, FanbeamGeometry* geometry, Image<T, 2>* sinogram, ProjectionAlgorithmConstants algorithm, bool additive);

			static void execute(ImageTexture<T, 2>* inputImage, FanbeamGeometry* geometry, Image<T, 2>* sinogram, ProjectionAlgorithmConstants algorithm, bool additive);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Fanbeam
			///
			/// @param       inputImage	The input image.
			/// @param       geometry  	The geometry.
			/// @param       sinogram  	The sinogram.

			static void execute(Image<T, 2>* inputImage, FanbeamGeometry* geometry, Image<T, 1>* sinogram, ProjectionAlgorithmConstants algorithm, bool additive);

			static void execute(ImageTexture<T, 2>* inputImage, FanbeamGeometry* geometry, Image<T, 1>* sinogram, ProjectionAlgorithmConstants algorithm, bool additive);



			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Conebeam
			/// 		It performs ForwardProjection for the specified pixel position list, not the entire image, and returns the projection value list.
			///
			/// @param			inputVolume	  	The input volume.
			/// @param			geometry	   		The geometry.
			/// @param			projInfo	   		Information describing the projection.
			/// @param 			projIndex	   		Zero-based index of the project.
			/// @param			pixelCoord	   		The pixel coordinate.
			/// @param [out]	projectedValues	The projected values.

			static void execute(Image<T, 3>* inputVolume,
				ThreeDGeometry* geometry,
				ImageBase<2>* projInfo, 
				uint projIndex,
				RgPointSet2* pixelCoord,
				T* projectedValues);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Fanbeam
			///
			/// @param       inputImage	The input image.
			/// @param       geometry  	The geometry.
			/// @param       sinogram  	The sinogram.
			static void preview_execute(Image<T, 3>* sliceStack, FanbeamGeometry* geometry, Image<T, 2>* sinogramRowStack, bool additive);
		};







		template <typename T1, typename T2>
		class RIGELRAD_API BinaryForwardProjection
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes forward-projection for Conebeam
			///
			/// @param       inputVolume		The input volume.
			/// @param       geometry			The geometry.
			/// @param       outputProjection	The output projection.

			static void execute(Image<T1, 3>* inputVolume, ThreeDGeometry* geometry, Image<T2, 2>* outputProjection, ProjectionAlgorithmConstants algorithm, bool additive = false, Stream* stream = nullptr);

			static void execute(ImageTexture<T1, 3>* inputVolume, ThreeDGeometry* geometry, Image<T2, 2>* outputProjection, ProjectionAlgorithmConstants algorithm, bool additive = false, Stream* stream = nullptr);
		};
	}
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Forward projection
///
/// @param       inputVolume		The input volume.
/// @param       geometry			The geometry.
/// @param       outputProjection	The output projection.
template <typename T>
inline void rgForwardProjection(rg::Image<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{ rg::rad::ForwardProjection<T>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);
}



template <typename T>
inline void rgForwardProjection(rg::ImageTexture<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{rg::rad::ForwardProjection<T>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);}









///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Forward projection
///
/// @param       inputSlice	  	The input slice.
/// @param       geometry	  	The geometry.
/// @param       outputSinogram	The output sinogram.
template <typename T>
inline void rgForwardProjection(rg::Image<T, 2>* inputSlice, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 2>* outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false)
{ rg::rad::ForwardProjection<T>::execute(inputSlice, geometry, outputSinogram, algorithm, additive);}


template <typename T>
inline void rgForwardProjection(rg::ImageTexture<T, 2>* inputSlice, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 2>* outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false)
{rg::rad::ForwardProjection<T>::execute(inputSlice, geometry, outputSinogram, algorithm, additive);}
///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Forward projection
///
/// @param       inputSlice	  	The input slice.
/// @param       geometry	  	The geometry.
/// @param       outputSinogram	The output sinogram.
template <typename T>
inline void rgForwardProjection(rg::Image<T, 2>* inputSlice, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 1>* outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false)
{ 
	rg::rad::ForwardProjection<T>::execute(inputSlice, geometry, outputSinogram, algorithm, additive);
}

template <typename T>
inline void rgForwardProjection(rg::ImageTexture<T, 2>* inputSlice, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 1>* outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false)
{
	rg::rad::ForwardProjection<T>::execute(inputSlice, geometry, outputSinogram, algorithm, additive);
}



template <typename T>
inline void rgForwardProjection(rg::Image<T, 3>* inputSliceStack, rg::rad::FanbeamGeometry* geometry, rg::Image<T, 2>* outputSinogramStack, bool additive = false)
{
	rg::rad::ForwardProjection<T>::preview_execute(inputSliceStack, geometry, outputSinogramStack, additive);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Forward projection
///
/// @param       inputVolume	   	The input volume.
/// @param       geometry	   		The geometry.
/// @param       projInfo	   		Information describing the project.
/// @param 		 projIndex	   		Zero-based index of the project.
/// @param       pixelCoord	   		The pixel coordinate to be projected.
/// @param       projectedValues	The projected values.
template <typename T>
inline void rgForwardProjection(rg::Image<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::ImageBase<2>* projInfo, uint projIndex, RgPointSet2* pixelCoord, T* projectedValues){rg::rad::ForwardProjection<T>::execute(inputVolume, geometry, projInfo, projIndex, pixelCoord, projectedValues);}


inline void rgForwardProjection(RgImage3fPtr inputVolume, rg::rad::ThreeDGeometryPtr geometry, RgImage2fPtr outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr) { rg::rad::ForwardProjection<float>::execute(inputVolume.get(), geometry.get(), outputProjection.get(), algorithm, additive, stream); }
inline void rgForwardProjection(RgImage2fPtr inputSlice, rg::rad::FanbeamGeometryPtr geometry, RgImage2fPtr outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false) { rg::rad::ForwardProjection<float>::execute(inputSlice.get(), geometry.get(), outputSinogram.get(), algorithm, additive); }
inline void rgForwardProjection(RgImage2fPtr inputSlice, rg::rad::FanbeamGeometryPtr geometry, RgImage1fPtr outputSinogram, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false) { rg::rad::ForwardProjection<float>::execute(inputSlice.get(), geometry.get(), outputSinogram.get(), algorithm, additive); }




// ------------------------------------------------------------
//					Binary Forward Projection
// ------------------------------------------------------------



template <typename T>
inline void rgBinaryForwardProjection(rg::Image<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{
	rg::rad::BinaryForwardProjection<T, T>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);
}
template <typename T>
inline void rgBinaryForwardProjection(rg::Image<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<uchar, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{
	rg::rad::BinaryForwardProjection<T, uchar>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);
}


template <typename T>
inline void rgBinaryForwardProjection(rg::ImageTexture<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{
	rg::rad::BinaryForwardProjection<T, T>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);
}

template <typename T>
inline void rgBinaryForwardProjection(rg::ImageTexture<T, 3>* inputVolume, rg::rad::ThreeDGeometry* geometry, rg::Image<uchar, 2>* outputProjection, rg::rad::ProjectionAlgorithmConstants algorithm = rg::rad::ProjectionAlgorithmConstants::ExactRayDriven, bool additive = false, rg::Stream* stream = nullptr)
{
	rg::rad::BinaryForwardProjection<T, uchar>::execute(inputVolume, geometry, outputProjection, algorithm, additive, stream);
}