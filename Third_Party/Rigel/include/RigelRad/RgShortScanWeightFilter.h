

#pragma once


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);
		rgPointerDeclaration(FanbeamGeometry);


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A ShortScanWeightFilter api.
		/// 		Two steps are required to compensate for the short scan.@n
		/// 		The ShortScanWeightFilter class provides static functions to handle the above two steps for Conebeam/Fanbeam respectively.
		/// 		
		/// 			1. Create a weight kernel for short scan.@n
		///				2. Apply the created weight kernel to all projections.@n
		///			
		///	@sa @ref SubSecShortScan "Short Scan"
		///	@note For short-scan, it must have a rotation angle of at least 180°+ α (α : Fan-angle) .
		///	@image html "RgShortScanWeightFilter_FanAngle.png"
		/// @image latex "RgShortScanWeightFilter_FanAngle.png" width=0.6\textwidth
		
		template <typename T>
		class RIGELRAD_API ShortScanWeightFilter
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Builds the weights for fanbeam
			///
			/// @param			 geo				the fanbeam geometry object.
			/// @param 		   	projWidth   	Width of the projection or sinogram.
			/// @param 		   	projSpacingX	The detector spacing x (mm).
			/// @param 		   	memType			Type of the memory (GPU or Host).
			/// @param 		   	devID			Identifier for the device.
			///
			/// @return	A RgImage2fPtr.

			static typename Image<T, 2>::Pointer buildWeights(FanbeamGeometry* geo, const uint projWidth, const float projSpacingX, RgMemType memType, int devID);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight sinogram for fanbeam
			/// 		Apply the created weight Kernel to all projections
			///
			/// @param       sinogram			The input sinogram.
			/// @param       weight				The short scan weight kernel.
			/// @param       weightedSinogram	The output weighted sinogram.

			static void weightSinogram(Image<T, 2>* sinogram, Image<T, 2>* weight, Image<T, 2>* weightedSinogram, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Builds the weights for Conebeam
			///
			/// @param			geo				The conebeam geometry.
			/// @param 		   	projWidth   	Width of the projection or sinogram.
			/// @param 		   	projSpacingX	The detector spacing x (mm).
			/// @param 		   	memType			Type of the memory (GPU or Host).
			/// @param 		   	devID			Identifier for the device.
			///
			/// @return	A RgImage2fPtr.

			static typename Image<T, 2>::Pointer  buildWeights(ThreeDGeometry* geo, const uint projWidth, const float projSpacingX, RgMemType memType, int devID);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight projection for Conebeam
			///
			/// @param       attenuationImage	The input attenuation image.
			/// @param       weight				The short scan weight kernel.
			/// @param       weightedImage   	The output weighted image.

			static void weightProjection(Image<T, 2>* attenuationImage, Image<T, 2>* weight, Image<T, 2>* weightedImage, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight projection for Conebeam
			///
			/// @param       attenuationImage	The input attenuation image.
			/// @param       weight				The short scan weight kernel.
			/// @param       weightedImage   	The output weighted image.

			static void weightProjection(Image<T, 3>* attenuationImage, Image<T, 2>* weight, Image<T, 3>* weightedImage, rg::Stream* stream = nullptr);
		};
	}
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight
///
/// @param		geo				The geometry
/// @param 		projSizeX   	Width of the projection or sinogram.
/// @param 		projSpacingX	The detector spacing x (mm).
/// @param 		memType			Type of the memory (GPU or Host).
/// @param 		DeviceID		Identifier for the device.
///
/// @return	A  Image of Short-Scan Weighting factor
/// @sa @ref rg::rad::ShortScanWeightFilter
inline typename RgImage2fPtr rgBuildShortScanWeight(rg::rad::ThreeDGeometry* geo, uint projSizeX, float projSpacingX, RgMemType memType, int DeviceID){	return rg::rad::ShortScanWeightFilter<float>::buildWeights(geo, projSizeX, projSpacingX, memType, DeviceID);}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight
///
/// @tparam	T	Generic type parameter.
/// @param [in,out]	geo				The geometry
/// @param 		projSizeX   	Width of the projection or sinogram.
/// @param 		projSpacingX	The detector spacing x (mm).
/// @param 		memType			Type of the memory (GPU or Host).
/// @param 		DeviceID		Identifier for the device.
///
/// @return	A  Image of Short-Scan Weighting factor
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>inline typename rg::Image<T, 2>::Pointer rgBuildShortScanWeightT(rg::rad::ThreeDGeometry* geo, uint projSizeX, float projSpacingX, RgMemType memType, int DeviceID){	return rg::rad::ShortScanWeightFilter<T>::buildWeights(geo, projSizeX, projSpacingX, memType, DeviceID);}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight
///
/// @param       attenuationImage	The attenuation image.
/// @param       geo				The geometry
///
/// @return	A RgImage2fPtr.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline typename rg::Image<T, 2>::Pointer rgBuildShortScanWeight(rg::Image<T, 2>* attenuationImage, rg::rad::ThreeDGeometry* geo)
{
	const uint projSize = attenuationImage->getSize()[0];
	const float projSpacing = attenuationImage->getSpacing()[0];
	const RgMemType memType = attenuationImage->getMemType();
	const int DeviceID = attenuationImage->getDeviceID();
	return rg::rad::ShortScanWeightFilter<T>::buildWeights(geo, projSize, projSpacing, memType, DeviceID);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight
///
/// @param       attenuationImage	The attenuation image.
/// @param       geo				The geometry
///
/// @return	A RgImage2fPtr.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline typename rg::Image<T, 2>::Pointer rgBuildShortScanWeight(rg::Image<T, 3>* attenuationImage, rg::rad::ThreeDGeometry* geo)
{
	const uint projSize = attenuationImage->getSize()[0];
	const float projSpacing = attenuationImage->getSpacing()[0];
	const RgMemType memType = attenuationImage->getMemType();
	const int DeviceID = attenuationImage->getDeviceID();
	return rg::rad::ShortScanWeightFilter<T>::buildWeights(geo, projSize, projSpacing, memType, DeviceID);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply the created weight Kernel to Conebeam projection
///
/// @param       attenuationImage	The attenuation image.
/// @param       weight				The weight.
///
/// @return	A Weighted sinogram pointer
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline typename rg::Image<T, 2>::Pointer rgShortScanWeightFilter(rg::Image<T, 2>* attenuationImage, rg::Image<T, 2>* weight, rg::Stream* stream = nullptr)
{
	auto outputImage = attenuationImage->copy(RgCopyNoPixels, stream);
	rg::rad::ShortScanWeightFilter<T>::weightProjection(attenuationImage, weight, outputImage.get(), stream);
	return outputImage;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply the created weight Kernel to Conebeam projection
///
/// @param       attenuationImage	The attenuation image.
/// @param       weight				The weight.
/// @param       weightedImage   	The weighted image.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline void rgShortScanWeightFilter(rg::Image<T, 2>* attenuationImage, rg::Image<T, 2>* weight, rg::Image<T, 2>* weightedImage, rg::Stream* stream = nullptr)
{
	rg::rad::ShortScanWeightFilter<T>::weightProjection(attenuationImage, weight, weightedImage, stream);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply the created weight Kernel to Conebeam projection
///
/// @param       attenuationImage	The attenuation image.
/// @param       weight				The weight.
///
/// @return	A RgImage3fPtr.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline typename rg::Image<T, 3>::Pointer rgShortScanWeightFilter(rg::Image<T, 3>* attenuationImage, rg::Image<T, 2>* weight, rg::Stream* stream = nullptr)
{
	auto outputImage = attenuationImage->copy(RgCopyNoPixels, stream);
	rg::rad::ShortScanWeightFilter<T>::weightProjection(attenuationImage, weight, outputImage.get(), stream);
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply the created weight Kernel to Conebeam projection
///
/// @param       attenuationImage	The attenuation image.
/// @param       weight				The weight.
/// @param       weightedImage   	The weighted image.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline void rgShortScanWeightFilter(rg::Image<T, 3>* attenuationImage, rg::Image<T, 2>* weight, rg::Image<T, 3>* weightedImage, rg::Stream* stream = nullptr)
{
	rg::rad::ShortScanWeightFilter<T>::weightProjection(attenuationImage, weight, weightedImage, stream);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight for fanbeam
///
/// @param       geo				The geometry
/// @param 		   	projSizeX   	Width of the projection or sinogram.
/// @param 		   	projSpacingX	The detector spacing x (mm).
/// @param 		   	memType			Type of the memory (GPU or Host).
/// @param 		   	DeviceID		Identifier for the device.
///
/// @return	A Image of Short-scan weight factor.
/// @sa @ref rg::rad::ShortScanWeightFilter

inline RgImage2fPtr rgBuildShortScanWeight(rg::rad::FanbeamGeometry* geo, uint projSizeX, float projSpacingX, RgMemType memType, int DeviceID)	{return rg::rad::ShortScanWeightFilter<float>::buildWeights(geo, projSizeX, projSpacingX, memType, DeviceID);}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight for fanbeam
///
/// @tparam	T	Generic type parameter.
/// @param      geo				The geometry
/// @param 		projSizeX   	Width of the projection or sinogram.
/// @param 		projSpacingX	The detector spacing x (mm).
/// @param 		memType			Type of the memory (GPU or Host).
/// @param 		DeviceID		Identifier for the device.
///
/// @return	A Image of Short-scan weight factor.
/// @sa @ref rg::rad::ShortScanWeightFilter

template <typename T> inline typename rg::Image<T, 2>::Pointer  rgBuildShortScanWeightT(rg::rad::FanbeamGeometry* geo, uint projSizeX, float projSpacingX, RgMemType memType, int DeviceID){return rg::rad::ShortScanWeightFilter<T>::buildWeights(geo, projSizeX, projSpacingX, memType, DeviceID);}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds short scan weight for fanbeam
///
/// @param       sinogram	The sinogram.
/// @param       geo			The geometry
///
/// @return	A RgImage2fPtr.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline typename rg::Image<T, 2>::Pointer rgBuildShortScanWeight(rg::Image<T, 2>* sinogram, rg::rad::FanbeamGeometry* geo)
{
	const uint projSize = sinogram->getSize()[0];
	const float projSpacing = sinogram->getSpacing()[0];
	const RgMemType memType = sinogram->getMemType();
	const int DeviceID = sinogram->getDeviceID();
	return rg::rad::ShortScanWeightFilter<T>::buildWeights(geo, projSize, projSpacing, memType, DeviceID);
}
inline RgImage2fPtr rgBuildShortScanWeight(RgImage2fPtr sinogram, rg::rad::FanbeamGeometryPtr geo) { return rgBuildShortScanWeight(sinogram.get(), geo.get()); }
inline RgImage2hPtr rgBuildShortScanWeight(RgImage2hPtr sinogram, rg::rad::FanbeamGeometryPtr geo) { return rgBuildShortScanWeight(sinogram.get(), geo.get()); }



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply short scan weight to fanbeam sinogram
///
/// @param       sinogram	The sinogram.
/// @param       weight  	The weight.
///
/// @return	A typename Image<T, 2>::Pointer.
/// @sa @ref rg::rad::ShortScanWeightFilter


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgShortScanWeightSinogramFilter(rg::Image<T, 2>* sinogram, rg::Image<T, 2>* weight)
{
	auto weightedSinogram = sinogram->copy(RgCopyNoPixels);
	rg::rad::ShortScanWeightFilter<T>::weightSinogram(sinogram, weight, weightedSinogram.get());
	return weightedSinogram;
}
inline RgImage2fPtr rgShortScanWeightSinogramFilter(RgImage2fPtr attenuationImage, RgImage2fPtr weight) { return rgShortScanWeightSinogramFilter(attenuationImage.get(), weight.get()); }
inline RgImage2hPtr rgShortScanWeightSinogramFilter(RgImage2hPtr attenuationImage, RgImage2hPtr weight) { return rgShortScanWeightSinogramFilter(attenuationImage.get(), weight.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Apply short scan weight to fanbeam sinogram
///
/// @param       sinogram			The sinogram.
/// @param       weight				The weight.
/// @param       weightedSinogram	The weighted sinogram.
/// @sa @ref rg::rad::ShortScanWeightFilter
template <typename T>
inline void rgShortScanWeightSinogramFilter(rg::Image<T, 2>* sinogram, rg::Image<T, 2>* weight, rg::Image<T, 2>* weightedSinogram, rg::Stream* stream = nullptr)
{
	rg::rad::ShortScanWeightFilter<T>::weightSinogram(sinogram, weight, weightedSinogram, stream);
}
inline void rgShortScanWeightSinogramFilter(RgImage2fPtr attenuationImage, RgImage2fPtr weight, RgImage2fPtr weightedImage, rg::Stream* stream = nullptr) { rgShortScanWeightSinogramFilter(attenuationImage.get(), weight.get(), weightedImage.get(), stream); }
inline void rgShortScanWeightSinogramFilter(RgImage2hPtr attenuationImage, RgImage2hPtr weight, RgImage2hPtr weightedImage, rg::Stream* stream = nullptr) { rgShortScanWeightSinogramFilter(attenuationImage.get(), weight.get(), weightedImage.get(), stream); }
