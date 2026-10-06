#pragma once



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);
		
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A FDKWeight api.
		/// 		For accurate FDK implementation, weight processing such as cosine weight is required in the projection area. 
		/// 		In addition, for operations such as processing a non-uniform angle in which the rotation angle is not uniformly divided, 
		/// 		an appropriate compensation according to the rotation angle interval is required to enable accurate reconstruction.
		///			The FDKWeight filter processes various weights that can be processed in the projection area during the implementation of 
		///			the FDK algorithm.
		///			
		
		template <typename T>
		class RIGELRAD_API FDKWeight
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets angular gaps for Conebeam
			/// 		Calculates and returns the angle difference of each Projection from the geometry object. 
			/// 		After that, when performing FDKWeight, the angle gap for the projection to be processed must be passed as a factor.
			///
			/// @param geo	The geometry.
			///
			/// @return	The angular gaps.

			//static std::vector<float> getAngularGaps(ThreeDGeometry* geo);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets angular gaps for fanbeam
			/// 		Calculates and returns the angle difference of each Projection from the geometry object.
			/// 		After that, when performing FDKWeight, the angle gap for the projection to be processed must be passed as a factor.
			///
			/// @param geo	The geometry.
			///
			/// @return	The angular gaps.

			//static std::vector<float> getAngularGaps(FanbeamGeometry* geo);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param attenuationImage	The input attenuation image.
			/// @param geo				The geometry.
			/// @param angularGapInRad 	The angular gap in radians.
			/// @param weightedImage   	The output weighted image.

			static void execute(Image<T, 2>* attenuationImage, ThreeDGeometry* geo, float angularGapInRad, Image<T, 2>* weightedImage, rg::Stream* stream = nullptr);


			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param attenuationImage	The input attenuation image.
			/// @param geo				The geometry.
			/// @param angularGapInRad 	The angular gap in radians.
			/// @param weightedImage   	The output weighted image.

			static void execute(Image<T, 3>* attenuationImage, ThreeDGeometry* geo, Image<T, 3>* weightedImage, rg::Stream* stream = nullptr);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes
			///
			/// @param sinogram			The input sinogram.
			/// @param geo				The geometry.
			/// @param weightedsinogram	The output weightedsinogram.

			static void execute(Image<T, 2>* sinogram, FanbeamGeometry* geo, Image<T, 2>* weightedsinogram, rg::Stream* stream = nullptr);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk weight
///
/// @param attenuationImage	The input attenuation image.
/// @param geo				The geometry.
/// @param angularGapInRad 	The angular gap in radians.
/// @param weightedImage   	The output weighted image.
template <typename T>
inline void rgFDKWeight(rg::Image<T, 2>* attenuationImage, rg::rad::ThreeDGeometry* geo, float angularGap, rg::Image<T, 2>* weightedImage, rg::Stream* stream = nullptr)
{ rg::rad::FDKWeight<T>::execute(attenuationImage, geo, angularGap, weightedImage, stream); }


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fdk weight
///
/// @param attenuationImage	The input attenuation image.
/// @param geo				The geometry.
/// @param angularGapInRad 	The angular gap in radians.
/// @param weightedImage   	The output weighted image.
template <typename T>
inline void rgFDKWeight(rg::Image<T, 3>* attenuationImage, rg::rad::ThreeDGeometry* geo, rg::Image<T, 3>* weightedImage, rg::Stream* stream = nullptr)
{ rg::rad::FDKWeight<T>::execute(attenuationImage, geo, weightedImage, stream); }

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Fanbeam weight
///
/// @param sinogram			The input sinogram.
/// @param geo				The geometry.
/// @param weightedsinogram	The output weightedsinogram.
template <typename T>
inline void rgFanbeamWeight(rg::Image<T, 2>* sinogram, rg::rad::FanbeamGeometry* geo, rg::Image<T, 2>* weightedsinogram, rg::Stream* stream = nullptr)
{
	rg::rad::FDKWeight<T>::execute(sinogram, geo, weightedsinogram, stream);
}



inline void rgFDKWeight(RgImage2fPtr attenuationImage, rg::rad::ThreeDGeometryPtr geo, float angularGap, RgImage2fPtr weightedImage, rg::Stream* stream = nullptr){rgFDKWeight(attenuationImage.get(), geo.get(), angularGap, weightedImage.get(), stream);}
inline void rgFDKWeight(RgImage3fPtr attenuationImage, rg::rad::ThreeDGeometryPtr geo, RgImage3fPtr weightedImage, rg::Stream* stream = nullptr){	rgFDKWeight(attenuationImage.get(), geo.get(), weightedImage.get(), stream);}
inline void rgFanbeamWeight(RgImage2fPtr sinogram, rg::rad::FanbeamGeometryPtr geo, RgImage2fPtr weightedsinogram, rg::Stream* stream = nullptr) { rgFanbeamWeight(sinogram.get(), geo.get(), weightedsinogram.get(), stream); }


inline void rgFDKWeight(RgImage2hPtr attenuationImage, rg::rad::ThreeDGeometryPtr geo, float angularGap, RgImage2hPtr weightedImage, rg::Stream* stream = nullptr) { rgFDKWeight(attenuationImage.get(), geo.get(), angularGap, weightedImage.get(), stream); }
inline void rgFDKWeight(RgImage3hPtr attenuationImage, rg::rad::ThreeDGeometryPtr geo, RgImage3hPtr weightedImage, rg::Stream* stream = nullptr) { rgFDKWeight(attenuationImage.get(), geo.get(), weightedImage.get(), stream); }
inline void rgFanbeamWeight(RgImage2hPtr sinogram, rg::rad::FanbeamGeometryPtr geo, RgImage2hPtr weightedsinogram, rg::Stream* stream = nullptr) { rgFanbeamWeight(sinogram.get(), geo.get(), weightedsinogram.get(), stream); }