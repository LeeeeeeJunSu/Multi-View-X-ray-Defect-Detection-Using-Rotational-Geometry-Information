#pragma once

namespace rg
{
	namespace rad
	{
		enum class BallTrajectoryPreprocessMethod 
		{
			None,					///< No preprocessing for ball trajectory.
			SavitzkyGolayFilter,	///< Preprocess ball trajectory using Savitzky-Golay filter.
			VelocitySmoothing,		///< Preprocess ball trajectory by smoothing velocity.
		};

		enum class DetectorAngleRefinementMethod
		{
			BruteForce,
			CoordinateDescent
		};

		enum class BallDetectionRefinementMethod
		{
			None,
			SubPixelRefinement,
			EdgeBasedRefinement,
		};
	}
}
