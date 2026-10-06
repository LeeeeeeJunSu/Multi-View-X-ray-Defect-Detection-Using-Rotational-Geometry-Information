#pragma once



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);
		rgPointerDeclaration(FanbeamGeometry);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A Parameter of FieldOfViewFilter
		/// 		In order to mask the FOV, a value is filled in this parameter object and passed to the filter.
		/// 		This parameter can be obtained through the help functions below.
		/// 		
		/// 		
		struct RIGELRAD_API FieldOfViewParam
		{
			GeometryTypeConstants GeometryType;
			float Center[2];
			float Radius;
			float HatTangentInf;
			float HatTangentSup;
			float HatHeightInf;
			float HatHeightSup;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadFunction
		/// @brief	Calculates the field of view parameter
		///
		/// @param        projection		 	The projection.
		/// @param        geometry		 	The geometry.
		/// @param 		   	displacedDetector	True to displaced detector.
		///
		/// @return	The calculated field of view parameter.

		RIGELRAD_API FieldOfViewParam computeFieldOfViewParam(ImageBase<2>* projection, ThreeDGeometry* geometry, bool displacedDetector);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadFunction
		/// @brief	Calculates the field of view parameter
		///
		/// @param        projection		 	The projection.
		/// @param        geometry		 	The geometry.
		/// @param 		   	displacedDetector	True to displaced detector.
		///
		/// @return	The calculated field of view parameter.

		RIGELRAD_API FieldOfViewParam computeFieldOfViewParam(ImageBase<3>* projection, ThreeDGeometry* geometry, bool displacedDetector);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadFunction
		/// @brief	Calculates the field of view parameter
		///
		/// @param        sinogram		 	The sinogram.
		/// @param        geometry		 	The geometry.
		/// @param 		   	displacedDetector	True to displaced detector.
		///
		/// @return	The calculated field of view parameter.

		RIGELRAD_API FieldOfViewParam computeFieldOfViewParam(ImageBase<2>* sinogram, FanbeamGeometry* geometry, bool displacedDetector);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A FieldOfViewFilter api.
		/// 		CT reconstruction constitutes one CT Volume for hundreds of projection images. 
		/// 		Each projection image contributes a value to the Volume through a process called Backprojection. 
		/// 		In this process, some pixels of the CT Volume are not processed for all projected images, but only 
		/// 		some of them are processed. Since it is difficult to reflect the exact CT Number, these values may 
		/// 		cause problems when performing quantitative data analysis. 
		/// 		The FOV filter creates a volume masking these inexact outside areas with constant values.
		/// 		
		/// @image html "rad4.2_RoundMask.png"
		/// @image latex "rad4.2_RoundMask.png" width=0.6\textwidth
		/// 
		/// 	   
		/// @sa @ref SubSecFOVMasking
		
		template <typename T>
		class RIGELRAD_API FieldOfViewFilter
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes for conebeam
			///
			/// @param 		   	param			The parameter.
			/// @param 		   	outsideVal		The mask value to fill outside the FOV
			/// @param			outputVolume	The output volume.

			static void execute(const FieldOfViewParam& param, Image<T, 3>* outputVolume, T outsideVal);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes for fanbeam
			///
			/// @param 		   	param	   	The parameter.
			/// @param 		   	outsideVal	The mask value to fill outside the FOV
			/// @param			outputSlice	The output slice.

			static void execute(const FieldOfViewParam& param, Image<T, 2>* outputSlice, T outsideVal);
		};


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A BuildFieldOfViewMaskFilter api.
		/// 		 CT reconstruction constitutes one CT Volume for hundreds of projection images.
		/// 		Each projection image contributes a value to the Volume through a process called Backprojection.
		/// 		In this process, some pixels of the CT Volume are not processed for all projected images, but only
		/// 		some of them are processed. Since it is difficult to reflect the exact CT Number, these values may
		/// 		cause problems when performing quantitative data analysis.
		/// 		The mask image is filled with the \"insideVal\" value inside the FOV and the \"outsideVal\" value inside the FOV.
		
		class RIGELRAD_API BuildFieldOfViewMaskFilter
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	The mask image is filled with the \"insideVal\" value inside the FOV and the \"outsideVal\" value outside the FOV.
			///
			/// @param 		   	param	  	The parameter.
			/// @param        maskImage 	The mask image.
			/// @param 		   	insideVal 	(Optional) The value to fill inside FOV.
			/// @param 		   	outsideVal	(Optional) The value to fill outside FOV.

			static void execute(const FieldOfViewParam& param, MaskImage<3>* maskImage, uchar insideVal = 1, uchar outsideVal = 0);

			///-------------------------------------------------------------------------------------------------
			/// @brief	The mask image is filled with the \"insideVal\" value inside the FOV and the \"outsideVal\" value outside the FOV.
			///
			/// @param 		   	param	  	The parameter.
			/// @param        maskImage 	The mask image.
			/// @param 		   	insideVal 	(Optional) The value to fill inside FOV.
			/// @param 		   	outsideVal	(Optional) The value to fill outside FOV.

			static void execute(const FieldOfViewParam& param, MaskImage<2>* maskImage, uchar insideVal = 1, uchar outsideVal = 0);
		};
	}
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Field of view filter
/// 		Fill outside the FOV with the specified value		
///
/// @tparam	T	Generic type parameter.
/// @param 	param			The parameter.
/// @param 	outsideVal		The mask value to fill outside the FOV
/// @param  outputVolume	The output volume.

template <typename T>
inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, rg::Image<T, 3>* outputVolume, T outsideVal)
{
	rg::rad::FieldOfViewFilter<T>::execute(param, outputVolume, outsideVal);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Field of view filter
/// 		Fill outside the FOV with the specified value
///
/// @tparam	T	Generic type parameter.
/// @param 	param	   	The parameter.
/// @param	outputSlice	The output slice.
/// @param 	outsideVal	The mask value to fill outside the FOV

template <typename T>
inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, rg::Image<T, 2>* outputSlice, T outsideVal)
{
	rg::rad::FieldOfViewFilter<T>::execute(param, outputSlice, outsideVal);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Field of view filter
///			The mask image is filled with the \"insideVal\" value inside the FOV and the \"outsideVal\" value outside the FOV.
///			
/// @param 		   	param	  	The parameter.
/// @param        maskImage 	The mask image.
/// @param 		   	insideVal 	(Optional) The inside value.
/// @param 		   	outsideVal	(Optional) The outside value.

inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, rg::MaskImage<3>* maskImage, uchar insideVal = 1, uchar outsideVal = 0)
{
	rg::rad::BuildFieldOfViewMaskFilter::execute(param, maskImage, insideVal, outsideVal);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Field of view filter
/// 		The mask image is filled with the \"insideVal\" value inside the FOV and the \"outsideVal\" value outside the FOV.
///
/// @param 		   	param	  	The parameter.
/// @param        maskImage 	The mask image.
/// @param 		   	insideVal 	(Optional) The inside value.
/// @param 		   	outsideVal	(Optional) The outside value.

inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, rg::MaskImage<2>* maskImage, uchar insideVal = 1, uchar outsideVal = 0)
{
	rg::rad::BuildFieldOfViewMaskFilter::execute(param, maskImage, insideVal, outsideVal);
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @deprecated
template <typename T>inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, bool mask, rg::Image<T, 3>* outputVolume){rg::rad::FieldOfViewFilter<T>::execute(param, outputVolume, T());}
///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @deprecated
template <typename T>inline void rgFieldOfViewFilter(const rg::rad::FieldOfViewParam& param, bool mask, rg::Image<T, 2>* outputSlice){rg::rad::FieldOfViewFilter<T>::execute(param, outputSlice, T());}
