#pragma once





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A OffsetScanWeightFilter api.@n
		/// 		Three steps are required to compensate for the offset scan.@n
		/// 		The OffsetScanWeightFilter class provides static functions to handle the above steps for Conebeam/Fanbeam respectively.
		/// 		
		/// 			1. Create a weight kernel for offset scan.  
		/// 			2. Create an extended Projection using the created Kernel.
		///				3. An extended projection is constructed using the input projection and weight as factors.   
		///				This extended projection is then used for backprojection operation.
		///			
		///	@sa @ref SubSecOffsetScan "Offset Scan"
		///		
		///	@note For offset-scan, In the figure below, set the overlapping region to be at least 10%.
		///		  
		/// @image html "rad4.3_OffsetScan.png"
		/// @image latex "rad4.3_OffsetScan.png" width=0.8\textwidth
		///


		template <typename T>
		class RIGELRAD_API OffsetScanWeightFilter
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Builds the weights
			///
			/// @param 		   	memType 	Type of the memory.
			/// @param 		   	DevID   	Identifier for the device.
			/// @param 		   	sinoInfo	Information describing the sino.
			/// @param [in,out]	geo			The geometry.
			///
			/// @return	The weight table

			static typename Image<T, 2>::Pointer buildWeights(RgMemType memType, int DevID, ImageInfo<2>::Pointer sinoInfo, FanbeamGeometry* geo);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Builds the weights
			///
			/// @param 		   	memType 	Type of the memory.
			/// @param 		   	DevID   	Identifier for the device.
			/// @param 		   	projInfo	Information describing the projection image.
			/// @param			geo			The geometry.
			///
			/// @return		The weight table

			static typename Image<T, 2>::Pointer buildWeights(RgMemType memType, int DevID, ImageInfo<2>::Pointer projInfo, ThreeDGeometry* geo);




			static typename ImageInfo<2>::Pointer getExpandedProjectionInfo(ImageInfo<2>*  sinoInfo, FanbeamGeometry* geo);

			static typename ImageInfo<2>::Pointer getExpandedProjectionInfo(ImageInfo<2>*  projInfo, ThreeDGeometry* geo);

			static typename ImageInfo<3>::Pointer getExpandedProjectionInfo(ImageInfo<3>*  projInfo, ThreeDGeometry* geo);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates expanded projection
			///
			/// @param attenuationImage		The attenuation image.
			/// @param weight				The weight.
			///
			/// @return	The new expanded projection.

			static typename Image<T, 2>::Pointer createExpandedProjection(Image<T, 2>* attenuationImage, Image<T, 2>* weight);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates expanded projection
			///
			/// @param attenuationImage		The attenuation image.
			/// @param weight				The weight.
			///
			/// @return	The new expanded projection.

			static typename Image<T, 3>::Pointer createExpandedProjection(Image<T, 3>* attenuationImage, Image<T, 2>* weight);



			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight projection
			///
			/// @param attenuationImage		The attenuation image.
			/// @param weight				The weight.
			/// @param weightedImage		The weighted image. (expanded projection)

			static void weightProjection(Image<T, 2>* attenuationImage, Image<T, 2>* weight, Image<T, 2>* weightedImage, rg::Stream* stream);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight projection
			///
			/// @param attenuationImage		The attenuation image.
			/// @param weight				The weight.
			/// @param weightedImage   		The weighted image. (expanded projection)

			static void weightProjection(Image<T, 3>* attenuationImage, Image<T, 2>* weight, Image<T, 3>* weightedImage, rg::Stream* stream);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Weight sinogram
			///
			/// @param sinogram				The sinogram.
			/// @param weight				The weight.
			/// @param weightedSinogram		The weighted sinogram. (expanded sinogram)

			static void weightSinogram(Image<T, 2>* sinogram, Image<T, 2>* weight, Image<T, 2>* weightedSinogram, rg::Stream* stream);
		};
	}
}




template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(RgMemType memType, int DevID, rg::ImageInfo<2>::Pointer sinoInfo, rg::rad::FanbeamGeometry* geo)
{
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(memType, DevID, sinoInfo, geo);
}

template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(RgMemType memType, int DevID, rg::ImageInfo<2>::Pointer projInfo, rg::rad::ThreeDGeometry* geo)
{
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(memType, DevID, projInfo, geo);
}

template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(RgMemType memType, int DevID, rg::ImageInfo<3>::Pointer projInfo, rg::rad::ThreeDGeometry* geo)
{
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(memType, DevID, projInfo->getSliceInfo(0), geo);
}






///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds offset scan weight
///
/// @param attenuationImage		The attenuation image.
/// @param geo					The geometry.
///
/// @return	A weight table
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(rg::Image<T, 2>* attenuationImage, rg::rad::ThreeDGeometry* geo)
{
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(attenuationImage->getMemType(), attenuationImage->getDeviceID(), attenuationImage->getImageInfo(), geo);
}
///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds offset scan weight
///
/// @param attenuationImage		The attenuation image.
/// @param geo					The geometry.
///
/// @return	A weight table.
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(rg::Image<T, 3>* attenuationImage, rg::rad::ThreeDGeometry* geo)
{
	//typename rg::Image<T, 2>::Pointer slice = attenuationImage->createSlice(0);
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(attenuationImage->getMemType(), attenuationImage->getDeviceID(), 
		attenuationImage->createSlice(0)->getImageInfo(), geo);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Builds offset scan weight
///
/// @param sinogram		The sinogram.
/// @param geo			The geometry.
///
/// @return	A weight table.
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 2>::Pointer rgBuildOffsetScanWeight(rg::Image<T, 2>* sinogram, rg::rad::FanbeamGeometry* geo)
{
	return rg::rad::OffsetScanWeightFilter<T>::buildWeights(sinogram->getMemType(), sinogram->getDeviceID(), sinogram->getImageInfo(), geo);
}






///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight filter
///
/// @param attenuationImage	The attenuation image.
/// @param weight				The weight.
///
/// @return	A expanded projection.
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 2>::Pointer rgOffsetScanWeightFilter(rg::Image<T, 2>* attenuationImage, rg::Image<T, 2>* weight, rg::Stream* stream = nullptr)
{
	typename rg::Image<T, 2>::Pointer outputImage = rg::rad::OffsetScanWeightFilter<T>::createExpandedProjection(attenuationImage, weight);
	rg::rad::OffsetScanWeightFilter<T>::weightProjection(attenuationImage, weight, outputImage.get(), stream);
	return outputImage;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight filter
///
/// @param attenuationImage	The attenuation image.
/// @param weight			The weight.
/// @param weightedImage   	The weighted image. (expanded projection)
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
void rgOffsetScanWeightFilter(rg::Image<T, 2>* attenuationImage, rg::Image<T, 2>* weight, rg::Image<T, 2>* weightedImage, rg::Stream* stream = nullptr)
{
	rg::rad::OffsetScanWeightFilter<T>::weightProjection(attenuationImage, weight, weightedImage, stream);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight filter
///
/// @param attenuationImage	The attenuation image.
/// @param weight				The weight.
///
/// @return	A expanded projection.
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 3>::Pointer rgOffsetScanWeightFilter(rg::Image<T, 3>* attenuationImage, rg::Image<T, 2>* weight, rg::Stream* stream = nullptr)
{
	typename rg::Image<T, 3>::Pointer outputImage = rg::rad::OffsetScanWeightFilter<T>::createExpandedProjection(attenuationImage, weight);
	rg::rad::OffsetScanWeightFilter<T>::weightProjection(attenuationImage, weight, outputImage.get(), stream);
	return outputImage;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight filter
///
/// @param attenuationImage	The attenuation image.
/// @param weight				The weight.
/// @param weightedImage   	The weighted image. (expanded projection)
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
void rgOffsetScanWeightFilter(rg::Image<T, 3>* attenuationImage, rg::Image<T, 2>* weight, rg::Image<T, 3>* weightedImage, rg::Stream* stream = nullptr)
{
	rg::rad::OffsetScanWeightFilter<T>::weightProjection(attenuationImage, weight, weightedImage, stream);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight sinogram filter
///
/// @param sinogram	The sinogram.
/// @param weight  	The weight.
///
/// @return	A expanded sinogram.
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
typename rg::Image<T, 2>::Pointer rgOffsetScanWeightSinogramFilter(rg::Image<T, 2>* sinogram, rg::Image<T, 2>* weight, rg::Stream* stream = nullptr)
{
	typename rg::Image<T, 2>::Pointer weightedSinogram = sinogram->copy(RgCopyNoPixels, stream);
	rg::rad::OffsetScanWeightFilter<T>::weightSinogram(sinogram, weight, weightedSinogram.get(), stream);
	return weightedSinogram;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Offset scan weight sinogram filter
///
/// @param sinogram			The sinogram.
/// @param weight			The weight.
/// @param weightedSinogram	The weighted sinogram. (expanded sinogram)
///	@sa @ref rg::rad::OffsetScanWeightFilter
template <typename T>
void rgOffsetScanWeightSinogramFilter(rg::Image<T, 2>* sinogram, rg::Image<T, 2>* weight, rg::Image<T, 2>* weightedSinogram, rg::Stream* stream = nullptr)
{
	rg::rad::OffsetScanWeightFilter<T>::weightSinogram(sinogram, weight, weightedSinogram, stream);
}