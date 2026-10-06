#pragma once
#include "RgRegistrationExport.h"
#include "RigelCore/RgVectorX.h"


namespace rg
{
	/// @ingroup RegEnum
	/// @brief	TransformKind. Indicates the type of transform used for image registration.
	enum class TransformKind {
		Rigid,
		NonRigid
	};

	/// @ingroup RegEnum
	/// @brief	TransformModelType
	enum class TransformModelType { 
		Affine,						///< Affine Transform. Parameter Dimension is 6 in 2D and 12 in 3D
		Translation,				///< Translation Transform. Parameter Dimension is 2 in 2D and 3 in 3D
		TranslationRotation,		///< Translation + Rotation Transform. Parameter Dimension is 3 in 2D and 6 in 3D
		TranslationRotationScale	///< Translation + Rotation + Scale Transform. Parameter Dimension is 4 in 2D and 7 in 3D
	};

	/// @ingroup RegEnum
	/// @brief	NonRigidTransformType. Indicates the type of non-rigid transform used for image registration.
	enum class NonRigidTransformType {
		BSpline
	};

	/// @ingroup RegEnum
	/// @brief	MultiStartTriggerType. Selects when PointSetRegistration multi-start optimization runs.
	/// 		Always runs the rotation/translation seed grid on every run(). OnFailure runs a single start
	/// 		first and only launches the multi-start retry when the configured convergence criterion fails;
	/// 		it requires setConvergenceCriterion() and setMultiStartEnabled(true). PointSetRegistration only.
	enum class MultiStartTriggerType {
		Always,		///< Always run the multi-start seed grid. Default.
		OnFailure	///< Run a single start first; retry with multi-start only when the convergence criterion fails.
	};

	/// @ingroup RegEnum
	/// @brief	CorrespondenceDirectionType. Selects which point set plays the internal fixed (transform
	/// 		target / pre-sampled reference) role in PointSetRegistration.
	/// 		FixedToMoving (default) keeps the classic behavior: the user fixed set is the internal fixed
	/// 		and the optimizer solves the fixed->moving transform. MovingToFixed swaps the roles (the user
	/// 		moving set becomes the internal fixed), which helps when the moving set is severely deficient
	/// 		(missing balls): using the richer fixed set as the search target and the sparse moving set as
	/// 		the sampled reference lowers the pose error. Auto picks MovingToFixed when the moving set has
	/// 		fewer points than the fixed set and FixedToMoving otherwise, and (only when a convergence
	/// 		criterion is configured) retries the opposite direction when the first attempt fails.
	/// 		The result exposure convention is invariant across directions: getPoseMatrix() is always the
	/// 		moving->fixed pose and getTransform() always maps fixed->moving. Iteration history, however, is
	/// 		exposed in the internal optimization direction (see
	/// 		RegistrationResult::getCorrespondenceDirectionUsed). MovingToFixed/Auto require a built-in
	/// 		linear transform (setTransformType), identity initial parameters and no parameter bounds; those
	/// 		combinations raise an exception. PointSetRegistration only; Image / 2D3D always FixedToMoving.
	enum class CorrespondenceDirectionType {
		FixedToMoving,	///< Internal fixed = user fixed; optimize fixed->moving. Default (fully backward compatible).
		MovingToFixed,	///< Internal fixed = user moving; optimize moving->fixed. For deficient moving sets.
		Auto			///< Pick by point count (M < F -> MovingToFixed) and retry the opposite direction on failure.
	};

	/// @ingroup RegEnum
	/// @brief	OptimizationType. Image registration operates based on an optimization technique, and depending on the optimization technique, first and second-order differential coefficients may be requested or direct search may be attempted.
	/// 		In general, providing derivative allows for faster searches but requires a lot of memory, while direct searches take slightly longer but tend to have wider capture ranges.
	enum class OptimizationType {
		DirectMethod,				///< Uses an optimization technique that performs direct exploration without using differentiation of the cost function (metric)
		FirstOrderDerivativeBased,	///< Use an optimization technique using the derivative of the cost function (if provided)
		QuasiNewton,				///< Use a quasi-Newton optimization technique such as L-BFGS-B
		NonlinearLeastSquares,		///< Use a Levenberg-Marquardt (Gauss-Newton) least-squares path on a vector residual. PointSetRegistration only.
		ClosedForm					///< Closed-form ICP (Umeyama/Kabsch): with correspondences fixed per outer iteration, solve the rigid/similarity transform directly (no iterative inner optimizer). PointSetRegistration only.
	};

	/// @ingroup RegEnum
	/// @brief	RobustLossType. Robust loss applied to the per-point residuals of the nonlinear least-squares
	/// 		(Levenberg-Marquardt) point set registration path. None keeps the plain Σwd² objective; Huber
	/// 		down-weights outliers via IRLS (weight 1 for inliers, δ/d for residuals larger than δ).
	enum class RobustLossType {
		None,	///< No robust loss. All correspondences weighted equally.
		Huber	///< Huber robust loss (IRLS). Down-weights outlier correspondences. Default for the LM path.
	};
	
	/// @ingroup RegEnum
	/// @brief	SimilarityMeasureType. Indicates the type of similarity measurement method used for image registration.
	enum class SimilarityMeasureType {
		CrossCorrelation,			///< Correlation is used as a method of measuring the similarity between two data in image registration.
		MeanSquare,					///< Mean squared difference is used as a method of measuring the similarity between two data in image registration.
		MutualInformation			///< Mattes mutual information. Suitable for multi-modal data or intensity mapping changes. Supports both derivative-free and gradient-based optimization.
	};
	
	/// @ingroup RegEnum
	/// @brief	StepLengthType. When the optimization algorithm searches the parameter space, it represents the search interval. The set search interval is adjusted as optimization progresses, and is mainly used when specifying the initial search range.
	/// 		The actual initial step is derived from the minimum pixel spacing of the fixed image at each resolution level.
	enum class StepLengthType {
		Small,		///< Initial step = minimum fixed image spacing x 1. Use when the initial position is already close to the optimum.
		Normal,		///< Initial step = minimum fixed image spacing x 2. Default.
		Large,		///< Initial step = minimum fixed image spacing x 3. Use for larger initial misalignment.
		Huge		///< Initial step = minimum fixed image spacing x 5. Widest initial search; may overshoot on small structures.
	};


	/// @ingroup RegEnum
	/// @brief	StopCriteriaType. Indicates the stop condition of the optimization algorithm. It can be set to end when the difference in cost function values between iterations is small or when the difference in parameter vectors is small.
	enum class StopCriteriaType { 
		CostDelta,			///< Used to set Tolerance to stop when the difference in Cost function values between iterations is small.
		PositionDelta		///< Used to set Tolerance to stop when the difference in Position Vector between iterations is small.
	};
	

	/// @ingroup RegEnum
	/// @brief	ImageMetricSamplingMode. Controls which coordinates the image metric uses when it
	/// 		evaluates sampled fixed points against the moving image.
	enum class ImageMetricSamplingMode {
		Direct,							///< Evaluate the metric at the fully transformed coordinates. Default; correct for all transforms.
		VirtualStagedBulkThenDeformable	///< For B-spline transforms with a bulk transform matrix: sample the moving image at the fully transformed coordinates, but evaluate the metric on virtual coordinates where only the deformable (non-bulk) component is applied. Used for staged bulk-then-deformable registration workflows.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 2D translation transform. (TransformModelType::Translation)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	///
	/// @return	A vector of initial parameters.

	RIGELREGISTRATION_API VectorXf initialParameter2D(float x, float y);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 2D Euler transform. (TransformModelType::TranslationRotation)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	/// @param	theta	The theta.
	///
	/// @return	A VectorX.

	RIGELREGISTRATION_API VectorXf initialParameter2D(float x, float y, float theta);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 2D similarity transform. (TransformModelType::TranslationRotationScale)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	/// @param	theta	The theta.
	/// @param	scale	The scale.
	///
	/// @return	A VectorX.

	RIGELREGISTRATION_API VectorXf initialParameter2D(float x, float y, float theta, float scale);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 2D affine transform.
	///
	/// @param	mat	The matrix for affine transform.
	///
	/// @return	A VectorX.

	RIGELREGISTRATION_API VectorXf initialParameter2D(const RgMatrix3x3f& mat);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 2D affine transform.
	///
	/// @param	mat	The matrix for affine transform.
	///
	/// @return	A VectorX.

	RIGELREGISTRATION_API VectorXf initialParameter2D(const RgMatrix2x3f& mat);








	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 3D translation transform. (TransformModelType::Translation)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	/// @param	z	Z amount of movement.
	///
	/// @return	A vector of initial parameters.
	RIGELREGISTRATION_API VectorXf initialParameter3D(float x, float y, float z);
	
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 3D Euler transform. (TransformModelType::TranslationRotation)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	/// @param	z	Z amount of movement.
	/// @param	theta_x	Rotation amount based on X-axis
	/// @param	theta_y	Rotation amount based on Y-axis
	/// @param	theta_z	Rotation amount based on Z-axis
	///
	/// @return	A VectorX.
	RIGELREGISTRATION_API VectorXf initialParameter3D(float x, float y, float z, float theta_x, float theta_y, float theta_z);
	
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 3D similarity transform. (TransformModelType::TranslationRotationScale)
	///
	/// @param	x	X amount of movement.
	/// @param	y	Y amount of movement.
	/// @param	z	Z amount of movement.
	/// @param	theta_x	Rotation amount based on X-axis
	/// @param	theta_y	Rotation amount based on Y-axis
	/// @param	theta_z	Rotation amount based on Z-axis
	/// @param	scale	The scale.
	///
	/// @return	A VectorX.
	RIGELREGISTRATION_API VectorXf initialParameter3D(float x, float y, float z, float theta_x, float theta_y, float theta_z, float scale);
	
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 3D affine transform.  (TransformModelType::Affine)
	///
	/// @param	mat	The matrix for affine transform.
	///
	/// @return	A VectorX.
	RIGELREGISTRATION_API VectorXf initialParameter3D(const RgMatrix4x4f& mat);
	
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	Get the initial parameters for the 3D affine transform. (TransformModelType::Affine)
	///
	/// @param	mat	The matrix for affine transform.
	///
	/// @return	A VectorX.
	RIGELREGISTRATION_API VectorXf initialParameter3D(const RgMatrix3x4f& mat);
}
