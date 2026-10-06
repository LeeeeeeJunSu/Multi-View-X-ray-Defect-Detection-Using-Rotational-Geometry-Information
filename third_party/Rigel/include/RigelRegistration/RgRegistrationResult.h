#pragma once
#include "RgRegistrationExport.h"
#include "RigelCore/RgVectorX.h"
#include "RigelCore/RgMatrixX.h"	// MatrixXf (파라미터 공분산 노출)
#include "RigelCore/RgTime.h"
#include "RigelOptimizer/RgOptimizerDef.h"
#include "RgRegistrationDef.h"
#include <vector>





namespace rg
{
	template <uint Dim> class RegistrationResultImpl;
	template <uint InputDim, uint OutputDim> class TransformBase;

	template <uint Dim>
	class RIGELREGISTRATION_API RegistrationLevelResult
	{
	public:
		using TransformPointer = std::shared_ptr<TransformBase<Dim, Dim>>;

		/// @brief	Gets the number of stored optimizer history entries for this level.
		size_t numOfIteration() const;

		/// @brief	Gets the number of cost function evaluations consumed up to this level result.
		size_t numOfFunctionEval() const;

		/// @brief	Gets elapsed registration time for this level result in milliseconds.
		float elapsedMilliseconds() const;

		/// @brief	Gets the cost value at a stored optimizer history entry.
		float getValue(size_t idx) const;

		/// @brief	Gets the absolute cost difference from the previous stored history entry.
		float getCostDelta(size_t idx) const;

		/// @brief	Gets the norm of the parameter difference from the previous stored history entry.
		float getPositionDelta(size_t idx) const;

		/// @brief	Gets the parameter vector at a stored optimizer history entry.
		/// 		History positions are optimizer-space parameters of the internally optimized
		/// 		fixed-to-moving transform.
		const VectorXf& getPosition(size_t idx) const;

		/// @brief	Gets the best parameter vector found in this level.
		/// 		For matrix-representable transforms this is expressed in the moving-to-fixed
		/// 		convention (inverse of the optimizer space used by getPosition/getLastPosition).
		/// 		Non-invertible transforms such as B-spline keep the optimizer-space parameters.
		const VectorXf& getBestPosition() const;

		/// @brief	Gets the initial parameter vector used to start this level. (optimizer space, fixed-to-moving)
		const VectorXf& getInitialPosition() const;

		/// @brief	Gets the last parameter vector reached in this level. (optimizer space, fixed-to-moving)
		const VectorXf& getLastPosition() const;

		/// @brief	Gets optimizer parameter scales used in this level.
		const VectorXf& getEstimatedScales() const;

		/// @brief	Gets the best cost found in this level.
		float getBestCost() const;

		/// @brief	Returns true when an initial cost value was captured before this level started.
		bool hasInitialCost() const;

		/// @brief	Gets the initial cost value captured before this level started.
		float getInitialCost() const;

		/// @brief	Gets the maximum iteration limit configured for this level.
		size_t getMaximumIteration() const;

		/// @brief	Gets the cost-delta stop tolerance configured for this level.
		float getCostDeltaTolerance() const;

		/// @brief	Gets the position-delta stop tolerance configured for this level.
		float getPositionDeltaTolerance() const;

		/// @brief	Gets the optimizer stop condition description for this level.
		const String& getStopConditionDescription() const;

		/// @brief	Gets the multi-resolution level index. Level 0 is the finest level.
		uint getLevelIndex() const;

		/// @brief	Gets the execution order index. Execution order starts at the coarsest level.
		uint getExecutionIndex() const;

		/// @brief	Gets the shrink factor used for this level.
		uint getShrinkFactor() const;

		/// @brief	Returns true when this level result has a matrix-representable transform.
		bool hasPoseMatrix() const;

		/// @brief	Gets the best pose matrix for matrix-representable transforms.
		/// 		The matrix converts moving data into fixed data (inverse of the internally
		/// 		optimized fixed-to-moving transform).
		const Matrix<float, Dim + 1, Dim + 1>& getPoseMatrix() const;

		/// @brief	Gets the pose matrix represented by a stored optimizer history entry.
		Matrix<float, Dim + 1, Dim + 1> getPoseMatrixAtIteration(size_t idx) const;

		/// @brief	Gets the best transform for this level.
		TransformPointer getTransform() const;

		/// @brief	Gets the transform represented by a stored optimizer history entry.
		TransformPointer getTransformAtIteration(size_t idx) const;

		/// @brief	Returns true when iteration history can be interpreted as B-spline coefficients.
		bool hasBSplineCoefficientHistory() const;

		/// @brief	Gets B-spline coefficients at a stored optimizer history entry.
		const VectorXf& getBSplineCoefficientsAtIteration(size_t idx) const;

	public:
		uint m_levelIndex = 0;
		uint m_executionIndex = 0;
		uint m_shrinkFactor = 1;
		float m_elapsedMilliseconds = 0.0f;
		size_t m_numberOfFunctionEval = 0;
		OptimizerStopContition m_stopCondition;
		String m_stopConditionDescription;
		Matrix<float, Dim + 1, Dim + 1> m_poseMatrix;
		bool m_hasPoseMatrix = false;
		std::vector<VectorXf> m_positionHistory;
		std::vector<float> m_valueHistory;
		VectorXf m_estimatedScales;
		VectorXf m_initialPosition;
		VectorXf m_bestPosition;
		VectorXf m_lastPosition;
		bool m_hasInitialCost = false;
		float m_initialCost = 0.0f;
		size_t m_maximumIteration = 0;
		float m_costDeltaTolerance = 0.0f;
		float m_positionDeltaTolerance = 0.0f;
		float m_bestCost = 0.0f;
		TransformPointer m_transform;
	};

	template <uint Dim>
	RIGELREGISTRATION_API std::wostream& operator<<(std::wostream& os, const RegistrationLevelResult<Dim>& val);

	template <uint Dim>
	RIGELREGISTRATION_API std::ostream& operator<<(std::ostream& os, const RegistrationLevelResult<Dim>& val);

	/// @ingroup RegClass
	/// @brief	A class that represents the result of performing registration.
	/// 		After registration is completed, data for analysis results (Cost, Position change history, reason for termination, etc.) can be used,
	/// 		and a matrix for conversion can be obtained.
	///
	/// 		Direction convention: registration internally optimizes the fixed-to-moving transform,
	/// 		because the fixed image is a constant reference whose sample points can be prepared in
	/// 		advance while the moving image changes every run. Iteration history APIs
	/// 		(getPosition, getInitialPosition, getLastPosition) are therefore in this forward
	/// 		optimizer space. The final outputs getBestPosition() and getPoseMatrix() are converted
	/// 		to the moving-to-fixed convention for matrix-representable transforms. Non-invertible
	/// 		transforms such as B-spline keep the optimizer-space parameters in getBestPosition().
	/// @tparam Dim		Dimension of Registration data.
	template <uint Dim>
	class RIGELREGISTRATION_API RegistrationResult : public Object
	{
	public:
		using Self = RegistrationResult;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(RegistrationResult);

	public:
		virtual ~RegistrationResult();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Get the time required for registration in milliseconds.
		///
		/// @return	The time required for registration
		float elapsedMilliseconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the number of stored multi-resolution level results.
		/// 		For single-resolution point-set registration this value can be zero; use the root result
		/// 		history APIs in that case.
		///
		/// @return	The number of level results.
		size_t numOfLevelResults() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the result for a specific multi-resolution level.
		/// 		Level 0 is the finest resolution level.
		///
		/// @param	level	The multi-resolution level index.
		///
		/// @return	The level result.
		const RegistrationLevelResult<Dim>& getLevelResult(size_t level) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the level result by execution order.
		/// 		Execution order starts at the coarsest level and proceeds toward level 0.
		///
		/// @param	executionIndex	The execution order index.
		///
		/// @return	The level result.
		const RegistrationLevelResult<Dim>& getExecutionResult(size_t executionIndex) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Number of iterations required for registration.
		///
		/// @return	The total number of iteration.
		size_t numOfIteration() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Number of executions of cost function required for registration. 
		/// 		There are also optimization techniques that require multiple cost function executions for one iteration.
		/// 		The number of cost function executions has a great influence on the registration time.
		///
		/// @return	The total number of function eval.
		size_t numOfFunctionEval() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the maximum iteration limit configured for this registration execution.
		/// 		For multi-resolution image registration, use RegistrationLevelResult to inspect the
		/// 		level-specific value.
		///
		/// @return	The maximum iteration limit.
		size_t getMaximumIteration() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the cost-delta stop tolerance configured for this registration execution.
		/// 		For multi-resolution image registration, use RegistrationLevelResult to inspect the
		/// 		level-specific value.
		///
		/// @return	The cost-delta tolerance.
		float getCostDeltaTolerance() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the position-delta stop tolerance configured for this registration execution.
		/// 		For multi-resolution image registration, use RegistrationLevelResult to inspect the
		/// 		level-specific value.
		///
		/// @return	The position-delta tolerance.
		float getPositionDeltaTolerance() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the cost value at the specified iteration.
		///
		/// @param	idx	Zero-based index of the iteration
		///
		/// @return	The cost value.
		float getValue(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the difference between the value of the Cost function at the specified iteration and the previous iteration.
		///
		/// @param	idx	Zero-based index of the iteration.
		///
		/// @return	The cost delta.

		float getCostDelta(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the difference between the parameter vectors in the specified iteration and the previous iteration.
		/// 		When setting the stopping condition in the optimization process, we use the norm of this difference vector.
		///
		/// @param	idx	Zero-based index of the iteration.
		///
		/// @return	The position delta.
		float getPositionDelta(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Get the Parameter (Position/X) vector at a specific iteration.
		/// 		History positions are optimizer-space parameters of the internally optimized transform,
		/// 		expressed in the internal optimization direction (see getCorrespondenceDirectionUsed;
		/// 		FixedToMoving for Image / 2D3D and the default PointSet path).
		///
		/// @param	idx	Zero-based index of the iteration.
		///
		/// @return	The position.
		const VectorXf& getPosition(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets best parameter. (position)
		/// 		The optimal parameter is often the same as the last parameter, but not always.
		/// 		For matrix-representable transforms this is expressed in the moving-to-fixed
		/// 		convention (inverse of the optimizer space used by getPosition/getLastPosition).
		/// 		Non-invertible transforms such as B-spline keep the optimizer-space parameters.
		///
		/// @return	The best parameter position.
		const VectorXf& getBestPosition() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the last parameter. (position, optimizer space, fixed-to-moving)
		///
		/// @return	The last position.

		const VectorXf& getLastPosition() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets best cost value
		///
		/// @return	The best cost.

		float getBestCost() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stop condition description
		///
		/// @return	The stop condition description.

		const String& getStopConditionDescription() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the best transform as a pose matrix when the transform is matrix-representable.
		/// 		The matrix converts moving data(image / point set) into fixed data using the optimal
		/// 		parameters (inverse of the internally optimized fixed-to-moving transform).
		///
		/// Non-rigid transforms such as BSplineTransform do not have a pose matrix. Use hasPoseMatrix()
		/// before calling this method, and use getTransform() for the general registration result.
		///
		/// @return	The transformation matrix.

		const Matrix<float, Dim + 1, Dim + 1>& getPoseMatrix() const;

		bool hasPoseMatrix() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a copy of the best transform result.
		///
		/// This is the primary result API for both linear and non-rigid registration. For B-spline
		/// registration, cast the returned transform to BSplineTransform and obtain the control point
		/// displacement image from the transform.
		/// The returned transform maps fixed-space points to moving-space points (the internally
		/// optimized direction), which is the mapping required to resample the moving image onto
		/// the fixed grid. Use getPoseMatrix() for the moving-to-fixed pose convention.

		std::shared_ptr<TransformBase<Dim, Dim>> getTransform() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a copy of the transform to use when warping the moving image onto the fixed grid.
		///
		/// This is the accessor image-warping consumers (overlay / resampling visualization) must use.
		/// It equals getTransform() for every registration whose result transform alone maps the original
		/// fixed grid onto moving space, so existing paths are unchanged. It differs only when the
		/// registration exposes a result transform that deliberately excludes a component needed for image
		/// warping: PointSetNonRigidRegistration with an injected initial linear transform keeps
		/// getTransform() as the pure displacement field (invariant contract) and reports the composed
		/// initial-transform + displacement-field transform here.
		///
		/// Throws when this result cannot produce a warp transform at all (for example a non-linear initial
		/// transform that cannot be composed as a pre-transform matrix). Refusing is deliberate: warping with
		/// the pure result transform in that case would silently produce a misaligned image.
		///
		/// @return	A copy of the transform that warps moving data onto the fixed grid.
		std::shared_ptr<TransformBase<Dim, Dim>> getImageWarpTransform() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns true when getImageWarpTransform() differs from getTransform().
		///
		/// False for ordinary results (the two accessors return the same transform). True only when the
		/// result carries a separately composed image-warp transform. Also returns false when no warp
		/// transform can be produced; getImageWarpTransform() throws in that case.
		///
		/// @return	True when a separate image-warp transform is stored.
		bool hasSeparateImageWarpTransform() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a copy of the transform at the specified iteration.
		///
		/// This is useful for progress visualization. For B-spline registration, the returned transform
		/// can expose the control point displacement image for that iteration.
		/// The returned transform is in the internal optimization direction (see
		/// getCorrespondenceDirectionUsed): fixed->moving for FixedToMoving, moving->fixed for MovingToFixed.

		std::shared_ptr<TransformBase<Dim, Dim>> getTransformAtIteration(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns true when iteration history can be interpreted as B-spline coefficients.
		///
		/// @return	True for B-spline registration results.
		bool hasBSplineCoefficientHistory() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets B-spline coefficients at a stored optimizer history entry.
		///
		/// @param	idx	Zero-based index of the iteration.
		///
		/// @return	The coefficient vector.
		const VectorXf& getBSplineCoefficientsAtIteration(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets pose matrix at iteration.
		/// 		It is used when you want to obtain a transformation in the optimization process.
		/// 		It is used to check/validate the progress of the optimization algorithm.
		/// 		Only matrix-representable transforms support this method.
		/// 		The per-iteration pose is expressed in the internal optimization direction (see
		/// 		getCorrespondenceDirectionUsed): when MovingToFixed was used it is the inverse of the
		/// 		normalized final getPoseMatrix() convention.
		///
		/// @param	idx	Zero-based index of the iteration.
		///
		/// @return	The transformation matrix at iteration.

		Matrix<float, Dim + 1, Dim + 1> getPoseMatrixAtIteration(size_t idx) const;


		const VectorXf& getEstimatedScales() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart 진단] Gets the number of multi-start seeds evaluated during screening.
		///
		/// @return	The number of seeds. 0 when multi-start was not used.
		size_t numberOfMultiStartSeeds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart 진단] Gets a multi-start seed position (optimizer-space parameters).
		/// 		Seed 0 is always the original initial position.
		///
		/// @param	idx	Zero-based seed index.
		const VectorXf& getMultiStartSeedPosition(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart 진단] Gets the screening cost of a multi-start seed at the coarsest level.
		/// 		FLT_MAX means the seed evaluation failed (e.g. too many samples mapped outside).
		///
		/// @param	idx	Zero-based seed index.
		float getMultiStartSeedCost(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart 진단] Gets the seed indices that were selected for coarse optimization (top-K).
		const std::vector<uint>& getMultiStartOptimizedSeedIndices() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart 진단] Gets the seed index whose optimization produced the winning result.
		uint getMultiStartBestSeedIndex() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Returns true when FFT global initialization (phase correlation /
		/// 		Fourier-Mellin) was applied at the start of this run. False for a normal run.
		bool getGlobalInitializationUsed() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Gets the adopted global-initialization translation (fixed pixels).
		///
		/// @param	axis	0 for x, 1 for y, 2 for z (z is 3D only).
		float getGlobalInitializationTranslation(uint axis) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Gets the adopted global-initialization rotation in radians.
		float getGlobalInitializationRotation() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Gets the adopted global-initialization scale factor.
		float getGlobalInitializationScale() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Gets the confidence (main/second peak ratio) of the adopted peak.
		float getGlobalInitializationConfidence() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit 진단] Gets the number of phase-correlation peak candidates (K) used.
		uint getGlobalInitializationPeakCount() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Gets the inlier ratio measured by the convergence criterion pass.
		/// 		The ratio is (number of transformed fixed points whose nearest moving point is within the
		/// 		inlier distance) / (number of fixed points). It is only populated when a convergence
		/// 		criterion was configured on PointSetRegistration via setConvergenceCriterion(); otherwise it
		/// 		returns -1 (criterion not evaluated). For grid/BGA-like point sets a translation aliased by
		/// 		one row/column typically shows a ratio near (rows-1)/rows, so a tight ratio threshold is
		/// 		required to distinguish it from a true alignment.
		///
		/// @return	The inlier ratio in [0,1], or -1 when no convergence criterion was evaluated.
		float getInlierRatio() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Gets the reverse (moving-side) inlier ratio measured by the convergence
		/// 		criterion pass when the bidirectional check is enabled
		/// 		(setConvergenceBidirectionalEnabled(true)). It is (number of moving points within the inlier
		/// 		distance of some transformed fixed point) / (number of moving points). It is only populated
		/// 		when both a convergence criterion was configured and the bidirectional check was enabled;
		/// 		otherwise it returns -1.
		///
		/// @return	The moving-side inlier ratio in [0,1], or -1 when the bidirectional check was not evaluated.
		float getMovingInlierRatio() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Returns whether the measured inlier ratio met the configured minimum
		/// 		inlier ratio. When no convergence criterion was configured this is always true (no gate).
		/// 		For the OnFailure multi-start trigger, a false value after a retry means no seed (including
		/// 		the single-start attempt) reached the criterion; the lowest-cost result is still returned.
		///
		/// @return	True when the criterion passed or no criterion was configured.
		bool getConvergenceAccepted() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence Direction] Gets the internal optimization direction actually used to
		/// 		produce this result. For PointSetRegistration this reflects the resolved direction: an
		/// 		explicit FixedToMoving / MovingToFixed, or an Auto request resolved to one of them (possibly
		/// 		after an opposite-direction retry). The result exposure convention is invariant
		/// 		(getPoseMatrix() = moving->fixed, getTransform() = fixed->moving), but the iteration history
		/// 		(getPosition/getTransformAtIteration/getPoseMatrixAtIteration) is expressed in this internal
		/// 		optimization direction, so use this value to interpret the history. Image / 2D3D registration
		/// 		always returns FixedToMoving.
		///
		/// @return	The correspondence direction used (FixedToMoving by default).
		CorrespondenceDirectionType getCorrespondenceDirectionUsed() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Covariance 진단] Gets the estimated parameter covariance matrix.
		/// 		PointSet NonlinearLeastSquares (LM) only: it is populated when covariance estimation was
		/// 		enabled on PointSetRegistration via setCovarianceEstimationEnabled(true). The estimate is
		/// 		Cov = σ̂²(J·Jᵀ)⁻¹ with σ̂² = Σr²/(M−P) (M = residual count, P = parameter count), evaluated
		/// 		once at the winning transform with the winner correspondences/Huber weights re-fixed. It is
		/// 		expressed in the internal optimization parameter space (see getCorrespondenceDirectionUsed);
		/// 		it captures the fixed-correspondence linearized (Gauss-Newton) uncertainty and does not model
		/// 		correspondence-switch uncertainty. Returns an empty matrix when covariance was not estimated
		/// 		or could not be computed (singular normal matrix, or M−P ≤ 0). Image / 2D3D registration and
		/// 		the Powell / ClosedForm paths always return an empty matrix.
		///
		/// @return	The P×P parameter covariance matrix, or an empty matrix when not estimated.
		const MatrixXf& getParameterCovariance() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Covariance 진단] Gets the per-parameter standard deviations (sqrt of the covariance
		/// 		diagonal). PointSet LM only; empty when covariance was not estimated. See
		/// 		getParameterCovariance() for the estimator and its limitations.
		///
		/// @return	The length-P standard deviation vector, or an empty vector when not estimated.
		const VectorXf& getParameterStdDev() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Covariance 진단] Gets the residual variance estimate σ̂² = Σr²/(M−P) used to scale the
		/// 		covariance. PointSet LM only; returns -1 when covariance was not estimated.
		///
		/// @return	The residual variance σ̂², or -1 when not estimated.
		float getResidualSigma2() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Covariance 진단] Gets the covariance degrees of freedom (M−P). PointSet LM only; returns
		/// 		0 when covariance was not estimated.
		///
		/// @return	The degrees of freedom M−P, or 0 when not estimated.
		int getCovarianceDegreesOfFreedom() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence 진단] Gets the fixed→moving nearest-neighbour correspondence indices at the
		/// 		winning transform. PointSet LM/ClosedForm only, and only populated when
		/// 		setDebugCorrespondenceDiagEnabled(true) was set AND this is a Debug build; otherwise empty.
		/// 		The Powell (DirectMethod) path never populates it (it does not use the vector metric). Image /
		/// 		2D3D registration always returns an empty vector.
		/// 		The indices are in the internal optimization direction (internal fixed → internal moving);
		/// 		interpret them via getCorrespondenceDirectionUsed().
		///
		/// @return	The per-fixed-point moving index vector, or an empty vector when not populated.
		const std::vector<int>& getDiagCorrespondence() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence 진단] Gets the per-fixed-point unweighted Euclidean residual distances
		/// 		‖T(fᵢ) − m_{j(i)}‖ at the winning transform. PointSet LM/ClosedForm only; populated only on a
		/// 		Debug build with setDebugCorrespondenceDiagEnabled(true), otherwise empty.
		/// 		Per-point order follows the internal fixed set of the internal optimization direction; see
		/// 		getCorrespondenceDirectionUsed().
		///
		/// @return	The per-fixed-point residual distance vector, or an empty vector when not populated.
		const std::vector<float>& getDiagResiduals() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence 진단] Gets the per-fixed-point Huber weights at the winning transform.
		/// 		PointSet LM/ClosedForm only; populated only on a Debug build with
		/// 		setDebugCorrespondenceDiagEnabled(true), otherwise empty.
		/// 		Per-point order follows the internal fixed set of the internal optimization direction; see
		/// 		getCorrespondenceDirectionUsed().
		///
		/// @return	The per-fixed-point weight vector, or an empty vector when not populated.
		const std::vector<float>& getDiagWeights() const;


	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		RegistrationResult();
		RegistrationResult(const RegistrationResult& rhs) = delete;
		RegistrationResult& operator=(const RegistrationResult& rhs) = delete;

	public:
		std::unique_ptr<RegistrationResultImpl<Dim>> m_impl;
	};

	template <uint Dim>
	RIGELREGISTRATION_API std::wostream& operator<<(std::wostream& os, const RegistrationResult<Dim>& val);

	template <uint Dim>
	RIGELREGISTRATION_API std::ostream& operator<<(std::ostream& os, const RegistrationResult<Dim>& val);

}


