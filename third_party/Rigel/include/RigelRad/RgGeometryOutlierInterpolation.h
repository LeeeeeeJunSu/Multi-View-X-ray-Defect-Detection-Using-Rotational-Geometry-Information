#pragma once
#include "RigelRad/RgThreeDGeometry.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(GeometryOutlierInterpolation);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A GeometryOutlierInterpolation API
		///			Find outliers in geometry parameters without gantry angles.
		///			If outliers are found, interpolate them using neighboring non-outlier parameters.
		///			Outliers are detected using local mean and standard deviation within a searching window.
		///			It is recommended to set 'window_size' to about 5% ~ 15% of total number of projections,
		///			also recommanded to set 'suppression_sigma' to 2.0 ~ 5.0.

		class RIGELRAD_API GeometryOutlierInterpolation
		{
		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief  Interpolates the outliers in 3D geometry parameters.
			/// 
			/// @param 	input		 		The input 3D geometry.
			/// @param 	window_size			Size of the searching window.
			///								It it is smaller, outliers are detected in local regions, suitable for fast changes but may overfit.
			///								Otherwise outliers are detected more robustly, suitable for slow changes but may miss some outliers.
			/// @param 	suppression_sigma	The suppression sigma for outlier detection.
			///								It it is smaller, the more outliers are detected, suitable for noisy data but slow changes.
			///								Otherwise more obvious outliers are detected, suitable for keeping data variability.
			/// @param  output		 		The output 3D geometry (must be different from input)

			static void execute(rg::rad::ThreeDGeometry* input, uint window_size, float suppression_sigma, rg::rad::ThreeDGeometry* output);
		};
	}
}


inline void rgGeometryOutlierInterpolation(rg::rad::ThreeDGeometry* input, uint window_size, float suppression_sigma, rg::rad::ThreeDGeometry* output)
{
	rg::rad::GeometryOutlierInterpolation::execute(input, window_size, suppression_sigma, output);
}

inline rg::rad::ThreeDGeometryPtr rgGeometryOutlierInterpolation(rg::rad::ThreeDGeometry* input, uint window_size, float suppression_sigma)
{
	auto output = input->createNew();
	rg::rad::GeometryOutlierInterpolation::execute(input, window_size, suppression_sigma, output.get());
	return output;
}
