#pragma once
#include "RgFanbeamGeometry.h"
#include "RgThreeDGeometry.h"
#include "RgPreview.h"
#include "RigelCore/RgThreadSync.h"
#include "RigelCore/RgProgress.h"



namespace rg
{
	namespace rad
	{
		/// @ingroup RadEnum
		/// @brief PerturbationType
		/// @image html "RgConebeamGeometryParameter.png"
		/// @image latex "RgConebeamGeometryParameter.png" width=0.9\textwidth
		enum class PerturbationType {
			eProjOffsetX,		///< Detector shift X
			eProjOffsetY,		///< Detector shift Y
			eOutOfPlaneRotation,///< Out of plane Rotation,
			eInplaneRotation,	///< In-plane Rotation,		
			eSID,				///< Source to object distance,			
			eSDD,				///< Source to destination distance,			
			eSrcOffsetX,		///< X-ray Source shift X,	
			eSrcOffsetY			///< X-ray Source shift Y
		};


		template <typename T>
		class RIGELRAD_API ComputeGeometricErrorPreview
		{
		public:
			static Preview3fPtr execute(RgMemType MemType, int DevID,
				Image<T, 3>* RawStack,
				Image<T, 2>* OffsetImg,
				Image<T, 2>* AirrawImg,
				ThreeDGeometryPtr geometry,
				ImageInfo<3>::Pointer sliceInfo,
				PerturbationType pType,
				float valMin,
				float valMax,
				float valStep,
				bool shortScan,
				bool offsetScan,
				bool localScan,
				float localScanIntensity,
				rg::Win32Event* stopEvent,
				ProgressEventType* ProgressEvent);

			static Preview3fPtr execute(RgMemType MemType, int DevID,
				RgImage3f* ProjStack,
				ThreeDGeometryPtr geometry,
				ImageInfo<3>::Pointer sliceInfo,
				PerturbationType pType,
				float valMin,
				float valMax,
				float valStep,
				bool shortScan,
				bool offsetScan,
				bool localScan,
				float localScanIntensity,
				rg::Win32Event* stopEvent,
				ProgressEventType* ProgressEvent);


			static Preview3fPtr execute(
				Image<T, 2>* sinogram,
				Image<T, 1>* OffsetImg,
				Image<T, 1>* AirrawImg,
				FanbeamGeometryPtr geometry, 
				ImageInfo<2>::Pointer sliceInfo,
				float valMin,
				float valMax,
				float valStep,
				bool shortScan,
				bool offsetScan,
				bool localScan,
				float localScanIntensity,
				rg::Win32Event* stopEvent,
				ProgressEventType* ProgressEvent);

			static Preview3fPtr execute(
				Image<T, 2>* sinogram,
				Image<T, 2>* OffsetImg,
				Image<T, 2>* AirrawImg,
				FanbeamGeometryPtr geometry, 
				ImageInfo<2>::Pointer sliceInfo,
				float valMin,
				float valMax,
				float valStep,
				bool shortScan,
				bool offsetScan,
				bool localScan,
				float localScanIntensity,
				rg::Win32Event* stopEvent,
				ProgressEventType* ProgressEvent);

			static Preview3fPtr execute(
				RgImage2f* sinogram_attenuation,
				FanbeamGeometryPtr geometry, 
				ImageInfo<2>::Pointer sliceInfo,
				float valMin,
				float valMax,
				float valStep,
				bool shortScan,
				bool offsetScan,
				bool localScan,
				float localScanIntensity,
				rg::Win32Event* stopEvent,
				ProgressEventType* ProgressEvent);
		};




		class RIGELRAD_API OptimizeCenterShift
		{
		public:
			static void execute(Preview3fPtr val);
		};
	}
}





template <typename T>
inline Preview3fPtr rgComputeGeometricErrorPreview(
	RgMemType MemType, int DevID,
	rg::Image<T, 3>* RawImageStack,
	rg::Image<T, 2>* OffsetImg,
	rg::Image<T, 2>* AirrawImg,
	rg::rad::ThreeDGeometryPtr geometry,
	rg::ImageInfo<3>::Pointer sliceInfo,
	rg::rad::PerturbationType pType,
	float valMin,
	float valMax,
	float valStep,
	bool shortScan = false,
	bool offsetScan = false,
	bool localScan = false,
	float localScanIntensity = 0.1f,
	rg::Win32Event* stopEvent = nullptr,
	rg::ProgressEventType* ProgressEvent = nullptr)
{
	auto preview = rg::rad::ComputeGeometricErrorPreview<T>::execute(MemType, DevID, RawImageStack, OffsetImg, AirrawImg, geometry, sliceInfo, pType, valMin, valMax, valStep, shortScan, offsetScan, localScan,localScanIntensity, stopEvent, ProgressEvent);
	rg::rad::OptimizeCenterShift::execute(preview);
	return preview;
}

inline Preview3fPtr rgComputeGeometricErrorPreview(
	RgMemType MemType, int DevID,
	RgImage3f* ProjectionStack,
	rg::rad::ThreeDGeometryPtr geometry,
	rg::ImageInfo<3>::Pointer sliceInfo,
	rg::rad::PerturbationType pType,
	float valMin,
	float valMax,
	float valStep,
	bool shortScan = false,
	bool offsetScan = false,
	bool localScan = false,
	float localScanIntensity = 0.1f,
	rg::Win32Event* stopEvent = nullptr,
	rg::ProgressEventType* ProgressEvent = nullptr)
{
	auto preview = rg::rad::ComputeGeometricErrorPreview<float>::execute(MemType, DevID, ProjectionStack, geometry, sliceInfo, pType, valMin, valMax, valStep, shortScan, offsetScan, localScan, localScanIntensity, stopEvent, ProgressEvent);
	rg::rad::OptimizeCenterShift::execute(preview);
	return preview;
}










template <typename T>
inline Preview3fPtr rgComputeGeometricErrorPreview(
	rg::Image<T, 2>* sinogram,
	rg::Image<T, 1>* OffsetImg,
	rg::Image<T, 1>* AirrawImg,
	rg::rad::FanbeamGeometryPtr geometry,
	rg::ImageInfo<2>::Pointer sliceInfo,
	float valMin,
	float valMax,
	float valStep,
	bool shortScan = false,
	bool offsetScan = false,
	bool localScan = false,
	float localScanIntensity = 0.1f,
	rg::Win32Event* stopEvent = nullptr,
	rg::ProgressEventType* ProgressEvent = nullptr)
{
	auto preview =  rg::rad::ComputeGeometricErrorPreview<T>::execute(sinogram, OffsetImg, AirrawImg, geometry, sliceInfo, valMin, valMax, valStep, shortScan, offsetScan, localScan, localScanIntensity, stopEvent, ProgressEvent);
	rg::rad::OptimizeCenterShift::execute(preview);
	return preview;
}

template <typename T>
inline Preview3fPtr rgComputeGeometricErrorPreview(
	rg::Image<T, 2>* sinogram,
	rg::Image<T, 2>* OffsetImg,
	rg::Image<T, 2>* AirrawImg,
	rg::rad::FanbeamGeometryPtr geometry,
	rg::ImageInfo<2>::Pointer sliceInfo,
	float valMin,
	float valMax,
	float valStep,
	bool shortScan = false,
	bool offsetScan = false,
	bool localScan = false,
	float localScanIntensity = 0.1f,
	rg::Win32Event* stopEvent = nullptr,
	rg::ProgressEventType* ProgressEvent = nullptr)
{
	auto preview = rg::rad::ComputeGeometricErrorPreview<T>::execute(sinogram, OffsetImg, AirrawImg, geometry, sliceInfo, valMin, valMax, valStep, shortScan, offsetScan, localScan, localScanIntensity, stopEvent, ProgressEvent);
	rg::rad::OptimizeCenterShift::execute(preview);
	return preview;
}

inline Preview3fPtr rgComputeGeometricErrorPreview(
	RgImage2f* sinogram_attenuation,
	rg::rad::FanbeamGeometryPtr geometry,
	rg::ImageInfo<2>::Pointer sliceInfo,
	float valMin,
	float valMax,
	float valStep,
	bool shortScan = false,
	bool offsetScan = false,
	bool localScan = false,
	float localScanIntensity = 0.1f,
	rg::Win32Event* stopEvent = nullptr,
	rg::ProgressEventType* ProgressEvent = nullptr)
{
	auto preview = rg::rad::ComputeGeometricErrorPreview<float>::execute(sinogram_attenuation, geometry, sliceInfo, valMin, valMax, valStep, shortScan, offsetScan, localScan, localScanIntensity, stopEvent, ProgressEvent);
	rg::rad::OptimizeCenterShift::execute(preview);
	return preview;
}



inline void rgOptimizeCenterShift(Preview3fPtr val)
{
	rg::rad::OptimizeCenterShift::execute(val);
}