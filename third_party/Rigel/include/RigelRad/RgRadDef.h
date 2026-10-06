#pragma once

#include "RigelRad/RgRadApi.h"

namespace rg
{
	namespace rad
	{
		/// @ingroup RadEnum
		/// @brief DetectorType
		/// @image html "rad_DetectorType.png" width=500px
		/// @image latex "rad_DetectorType.png" width=0.8\textwidth
		enum class DetectorType
		{
			Equilinear,	///< Equally spaced detector pixel type(flat)
			Equiangular	///< Equiangular detector pixel type (curved)
		};

		/// @ingroup RadEnum
		/// @brief ProjectionAlgorithmConstants
		enum class ProjectionAlgorithmConstants
		{
			ExactRayDriven,
			InterpolatedRayDriven,
			DistanceDriven,
			// Separable Footprint (SF-TR, Long-Fessler 2010): 픽셀 4코너 투영 사다리꼴 footprint.
			// DistanceDriven 보다 경사 광선에서 정확. 현재 fanbeam 지원.
			SeparableFootprint
		};

		enum class BackprojectionAlgorithmConstants
		{
			PixelDriven,
			DistanceDriven,
			// DistanceDriven FP 의 정확한 전치(adjoint). iterative recon 용 matched pair.
			// FBP/FDK 에는 기존 DistanceDriven(보간형)을 사용한다.
			DistanceDrivenTranspose,
			// SeparableFootprint FP 의 정확한 전치(adjoint). 현재 fanbeam 지원.
			SeparableFootprintTranspose
		};

		
		/// @ingroup RadEnum
		/// @brief RampFilterType
		/// @image html "RgRampFilterType.png"
		/// @image latex "RgRampFilterType.png" width=0.6\textwidth
		enum class RampFilterType
		{
			RamLak,			///< Ram-Lak kernel
			SheppLogan,		///< Shepp-Logan kernel
			Cosine,			///< Cosine kernel
			Hamming,		///< Hamming kernel
			Hann,			///< Hann kernel
			R10 = 10,
			R20,R30,R40,R50,R60,R70,R80,
			R10s,R20s,R30s,R31s,R40s,R41s,R45s,R50s,R60s,R70s,R80s,
			R10f,R20f,R30f,R31f,R40f,R41f,R45f,R50f,R60f,R70f,R80f,
		};


		/// @ingroup RadEnum
		/// @brief GeometryTypeConstants
		/// @image html "rad4.0_Coordinate.png"
		/// @image latex "rad4.0_Coordinate.png" width=1.0\textwidth
		enum GeometryTypeConstants
		{
			DicomBasedCoord,///< Dicom Based Coordinate
			IECBasedCoord,	///< IEC61217 Based Coordinate
			ISOCoord,		///< VDI / VDE2630 Based Coordinate (Industrial CT Standard)
			GeometryTypeCount
		};

		/// @ingroup RadEnum
		/// @brief SmoothGeometryMethod
		enum class SmoothGeometryMethod
		{
			Native,			///< Existing median and Gaussian smoothing.
			SavitzkyGolay	///< Outlier interpolation followed by Savitzky-Golay smoothing.
		};


		struct NonLinearBackprojectionParam
		{
			float DissimilarityRange = 0.0f;
			float CorrectionStrength = 1.0f;
			float CorrectionSharpness = 1.0f;
		};

		/// @ingroup RadEnum
		/// @brief TrajectoryEstimationMethod
		enum class TrajectoryEstimationMethod
		{
			AnalysisBased,				///< Analytic trajectory finding
			ApproximationBased,			///< Approximate ellipses
		};

		/// @ingroup RadEnum
		/// @brief MissingTrajectoryPolicy
		enum class MissingTrajectoryPolicy
		{
			Estimation,					///< Estimate missing blobs
			ExcludeMissingPoint,		///< Exclude every single missing blob
			ExcludeMissingProjection,	///< Exclude all blobs of projection if any blob is missing
		};
	}
}


RIGELRAD_API bool operator==(const rg::rad::NonLinearBackprojectionParam& lhs, const rg::rad::NonLinearBackprojectionParam& rhs);
inline bool operator!=(const rg::rad::NonLinearBackprojectionParam& lhs, const rg::rad::NonLinearBackprojectionParam& rhs) { return !(lhs == rhs); }


