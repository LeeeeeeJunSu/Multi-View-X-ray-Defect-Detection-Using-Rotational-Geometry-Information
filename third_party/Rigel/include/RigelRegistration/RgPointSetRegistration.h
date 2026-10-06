#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgRegistrationResult.h"
#include "RigelRegistration/RgRegistrationDef.h"
#include "RigelCore/RgPointSet.h"


namespace rg
{
	template <typename T, uint InputDim, uint OutputDim>
	class Transform;

	/// @ingroup RegClass
	/// @brief	A class that represents the point set registration.
	/// 		PointSetRegistration uses an optimization process
	/// 		to obtain an optimal transformation from one PointSet (Moving point set)
	/// 		to another PointSet (Fixed point set).
	///
	/// 		Two optimization strategies are available via setOptimizationType():
	/// 		- OptimizationType::DirectMethod (default): Powell derivative-free search minimizing the mean
	/// 		  nearest distance Σdᵢ/N. Backward compatible.
	/// 		- OptimizationType::NonlinearLeastSquares: Levenberg-Marquardt on the per-point vector residual,
	/// 		  minimizing Σᵢ wᵢ‖T(fᵢ) − m_{j(i)}‖². Correspondences and Huber weights are fixed per outer (ICP)
	/// 		  iteration; the inner LM uses the analytic Jacobian. Huber robust loss is on by default on this
	/// 		  path, and StepLengthType / setSpacing are ignored (they only affect derivative-free search).
	///
	/// @tparam Dim		Dimension of point set (2 or 3).
	template <uint Dim>
	class RIGELREGISTRATION_API PointSetRegistration : public Object
	{
	public:

		using Self = PointSetRegistration;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(PointSetRegistration);

	public:
		using PointValueType = float;
		using PointSetType = PointSet<PointValueType, Dim>;
		using PointSetPointer = typename PointSetType::Pointer;
		using TransformType = Transform<float, Dim, Dim>;
		using TransformPointer = std::shared_ptr<TransformType>;

	public:
		virtual ~PointSetRegistration();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The dimension of the optimization parameter is determined according to the type of transformation. 
		/// 		Having as few dimensions as possible makes the algorithm more efficient and robust.
		/// 		In other words, setting the TranslationRotationScale value when the data has only translation transformation results in an unnecessary search, which reduces efficiency.
		///
		///
		/// @param	transform	   	The transform.
		/// @param	initialPosition	(Optional) The initial position.

		void setTransformType(TransformModelType transform, const VectorXf& initialPosition = VectorXf());

		void setTransform(TransformPointer transform, const VectorXf& initialPosition = VectorXf());

		TransformPointer getTransform() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets transform type
		///
		/// @return	The transform type.

		TransformModelType  getTransformType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets initial position
		///
		/// @return	Initial value according to set conversion type.

		const VectorXf& getInitialPosition()const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets fixed point set used as a reference.
		/// 		The fixed point set can also be replaced after initialization; in that case internal
		/// 		metric buffers are rebuilt for the new point set and parameter scales are re-estimated,
		/// 		so a point set of a different size or memory location is allowed. After initialization
		/// 		a null point set is rejected.
		///
		/// @param	val	The fixed point set.

		void setFixedPointSet(PointSetPointer val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets fixed point set
		///
		/// @return	The fixed point set.

		PointSetPointer getFixedPointSet() const;


	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets maximum iterations of optimization
		///
		/// @param	val	The maximum iteration.

		void setMaximumIteration(size_t val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets maximum iterations of optimization
		///
		/// @return	The maximum iteration.

		size_t getMaximumIteration() const;

		void setSpacing(const Vector<float, Dim>& val);
		const Vector<float, Dim>& getSpacing() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets step length type
		/// 		When the optimization algorithm searches the parameter space, it represents the search interval. 
		/// 		The set search interval is adjusted as optimization progresses, and is mainly used when specifying the initial search range.
		///
		/// @param	val	The value.

		void setStepLengthType(StepLengthType val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets step length type
		/// 		When the optimization algorithm searches the parameter space, it represents the search interval.
		/// 		The set search interval is adjusted as optimization progresses, and is mainly used when specifying the initial search range.
		///
		/// @return	The step length type.

		StepLengthType getStepLengthType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets stop criteria that  indicates the stop condition of the optimization algorithm. 
		/// 		It can be set to end when the difference in cost function values between iterations is small or when the difference in parameter vectors is small.
		///
		/// @param	type	The type.
		/// @param	val 	The value.

		void setStopCriteria(StopCriteriaType type, float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stop criteria that indicates the stop condition of the optimization algorithm. 
		/// 		It can be set to end when the difference in cost function values between iterations is small or when the difference in parameter vectors is small.
		///
		/// @param	type	The type.
		///
		/// @return	The stop criteria.

		float getStopCriteria(StopCriteriaType type) const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the optimization strategy.
		/// 		- OptimizationType::DirectMethod (default): Powell derivative-free search on the mean nearest
		/// 		  distance Σdᵢ/N. Fully backward compatible.
		/// 		- OptimizationType::NonlinearLeastSquares: Levenberg-Marquardt (Gauss-Newton) on the per-point
		/// 		  vector residual, minimizing Σᵢ wᵢ‖T(fᵢ) − m_{j(i)}‖². Correspondences and Huber weights are
		/// 		  fixed per outer (ICP) iteration and the inner LM uses the analytic Jacobian, so it converges
		/// 		  in far fewer iterations. Huber robust loss is enabled by default on this path.
		/// 		- OptimizationType::ClosedForm: Closed-form ICP. Correspondences and Huber weights are fixed per
		/// 		  outer (ICP) iteration (same MultipleValued metric as the LM path), and the rigid/similarity
		/// 		  transform is solved directly by weighted Umeyama/Kabsch (2D atan2 / 3D SVD), with no inner
		/// 		  iterative optimizer. This is typically the fastest path when correspondences are reliable.
		/// 		  Supported transform types: Translation, TranslationRotation, TranslationRotationScale.
		/// 		  Affine and user-injected transforms raise an exception in initialize(). StepLengthType,
		/// 		  setSpacing and setMaximumIteration have no effect (there is no inner optimizer); the outer
		/// 		  loop is bounded by setMaximumCorrespondenceIteration and the PositionDelta stop tolerance.
		/// 		Only these three values are supported; other OptimizationType values raise an exception.
		/// 		Note that StepLengthType and setSpacing have no effect on the LM path (the LM path always uses
		/// 		the analytic gradient; the step-length/epsilon are for derivative-free search only).
		/// 		On the LM path the result history cost is the residual norm √(Σwd²); since the Huber weights wᵢ
		/// 		are re-derived at each outer (ICP) iteration, history values from different outer iterations are
		/// 		not on a strictly identical scale and should be compared with that in mind.
		/// @param	val	The optimization type.
		void setOptimizationType(OptimizationType val);
		OptimizationType getOptimizationType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the robust loss applied to the LM (NonlinearLeastSquares) residuals.
		/// 		RobustLossType::Huber (default on the LM path) down-weights outlier correspondences via IRLS;
		/// 		RobustLossType::None uses the plain Σwd² objective. Ignored on the DirectMethod path.
		/// @param	val	The robust loss type.
		void setRobustLossType(RobustLossType val);
		RobustLossType getRobustLossType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the Huber δ threshold for the LM path. 0 (default) selects δ automatically per outer
		/// 		iteration from the residual spread (σ̂ = 1.4826·MAD(dᵢ), δ = 1.345σ̂), with a degenerate guard.
		/// @param	val	The Huber δ (>= 0; 0 = auto).
		void setHuberDelta(float val);
		float getHuberDelta() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the maximum number of outer (ICP) correspondence iterations for the LM path (default 10).
		/// 		Each outer iteration re-derives correspondences/weights and runs one inner LM optimization
		/// 		(bounded by setMaximumIteration). Ignored on the DirectMethod path.
		/// @param	val	The maximum outer correspondence iteration.
		void setMaximumCorrespondenceIteration(size_t val);
		size_t getMaximumCorrespondenceIteration() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Enables closed-form centroid alignment of the initial position.
		/// 		When enabled, at run() time the translation part of the initial parameter vector is
		/// 		replaced by centroid(moving) - centroid(fixed) (forward, fixed->moving sense). This is a
		/// 		robust default starting guess that reduces the risk of falling into a local minimum when the
		/// 		user-provided initial transform is far from the true alignment. It applies to both the
		/// 		DirectMethod (Powell) and NonlinearLeastSquares (LM) paths.
		///
		/// 		Notes and limitations:
		/// 		- Default is false for full backward compatibility. The user-provided translation initial
		/// 		  value is ignored when enabled; the rotation/scale parts of the initial value are kept
		/// 		  (the built-in transforms are centered on the fixed centroid, so any initial rotation/scale
		/// 		  is handled exactly).
		/// 		- Only the setTransformType() path (built-in transform types) is supported. Combining this
		/// 		  option with a user-injected setTransform() raises an exception in initialize(), because the
		/// 		  parameter layout and rotation center of a user transform are not known.
		/// 		- For the Affine type the translation lives in the transform block layout at indices [4,5] in
		/// 		  2D and [9,10,11] in 3D; supply the initial vector in that block order
		/// 		  {m00,m01,m10,m11,tx,ty} (2D). The initialParameter2D(mat)/initialParameter3D(mat) helpers
		/// 		  produce exactly this block layout (linear part row-major, then translation).
		/// 		- Centroid alignment is not robust to strong outliers or partial overlap (the centroid is
		/// 		  pulled by them); prefer a user-provided initial value for such data.
		/// 		- When the fixed point set is replaced after initialization via setFixedPointSet(), the
		/// 		  stored fixed centroid AND the rotation center of the internal transform are updated to the
		/// 		  new fixed centroid (Translation type excepted, where the center is irrelevant).
		/// @param	val	True to enable centroid initialization.
		void setCentroidInitializationEnabled(bool val);
		bool getCentroidInitializationEnabled() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets lower and upper bounds for the transform parameters as a soft constraint.
		/// 		The bounds are applied only on the DirectMethod (Powell) path: the similarity metric is
		/// 		wrapped in a quadratic exterior penalty cost function that adds a penalty proportional to
		/// 		the squared bound violation normalized by each parameter's bound range, so the reported best
		/// 		cost includes the penalty term and the result may slightly exceed the bounds. This softly
		/// 		steers the derivative-free search back inside the box. The lower and upper vectors must have
		/// 		the same size as the active transform parameter vector (validated in initialize()).
		/// 		Bounds are not supported on the NonlinearLeastSquares (LM) or ClosedForm paths and raise an
		/// 		exception in initialize() when configured there. Bounds cannot be changed after initialization.
		///
		/// @param	lowerBound	The lower bound for each transform parameter.
		/// @param	upperBound	The upper bound for each transform parameter.
		void setParameterBounds(const VectorXf& lowerBound, const VectorXf& upperBound);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears previously configured transform parameter bounds. Not allowed after initialization.
		void clearParameterBounds();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns true when transform parameter bounds are configured.
		bool hasParameterBounds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the lower bound vector for transform parameters (empty when not configured).
		const VectorXf& getLowerParameterBound() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the upper bound vector for transform parameters (empty when not configured).
		const VectorXf& getUpperParameterBound() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the penalty weight used when parameter bounds are applied as a soft constraint.
		/// 		The penalty is the weight multiplied by the squared normalized bound violation, so the
		/// 		weight is dimensionless. The default value is 10, consistent with the ImageRegistration
		/// 		bound penalty. The weight may be changed after initialization; the change is re-applied to
		/// 		the active penalty cost function.
		/// @param	val	The penalty weight. Must not be negative.
		void setParameterBoundPenaltyWeight(float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the penalty weight used when parameter bounds are applied as a soft constraint.
		float getParameterBoundPenaltyWeight() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Enables rotation multi-start optimization to mitigate rotation-basin local
		/// 		minima. When enabled, at run() a grid of rotation seeds around the (centroid-adjusted)
		/// 		initial position is screened with one low-cost evaluation per seed, the best K seeds are
		/// 		fully optimized, and the lowest-cost result is adopted. Translation is handled by the
		/// 		centroid, so only the rotation slots are seeded. The default is false.
		/// 		Supported transform types: TranslationRotation, TranslationRotationScale. Translation,
		/// 		Affine and user-injected transforms raise an exception at run() time. All three optimization
		/// 		paths (DirectMethod / NonlinearLeastSquares / ClosedForm) are supported.
		/// @param	val	True to enable multi-start.
		void setMultiStartEnabled(bool val);
		bool getMultiStartEnabled() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the rotation seed grid spacing in radians. 0 means automatic
		/// 		(2D: pi/6, 3D: pi/4). When the automatic spacing would create more seeds per axis than the
		/// 		internal limit (11), the spacing is enlarged automatically. An explicit spacing that creates
		/// 		more than 4096 seeds raises an exception. The default is 0.
		/// @param	val	The angular grid spacing in radians. Must not be negative.
		void setMultiStartAngleStep(float val);
		float getMultiStartAngleStep() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the rotation seed grid radius in radians. Seeds cover the initial
		/// 		rotation +- radius per axis. 0 means automatic (2D: pi = full circle, 3D: pi/2). The
		/// 		default is 0.
		/// @param	val	The angular grid radius in radians. Must not be negative.
		void setMultiStartAngleRadius(float val);
		float getMultiStartAngleRadius() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the number of best screened seeds that are fully optimized. Default 3.
		/// @param	val	The number of candidates. Must be at least 1.
		void setMultiStartTopK(uint val);
		uint getMultiStartTopK() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Configures a convergence acceptance criterion evaluated after the
		/// 		winning transform is adopted. After run(), a single host verification pass transforms each
		/// 		fixed point by the forward (fixed->moving) result and measures its nearest moving distance;
		/// 		a fixed point is an inlier when that distance is within inlierDistance, and the inlier ratio
		/// 		is (inliers / number of fixed points). The result records the ratio (getInlierRatio()) and
		/// 		whether it met minInlierRatio (getConvergenceAccepted()).
		///
		/// 		The criterion is a result-quality gate: on the default Always/single-start paths it never
		/// 		changes the adopted transform, it only annotates the result. It additionally drives the
		/// 		MultiStartTriggerType::OnFailure retry and the multi-start early-exit (see setMultiStartTrigger).
		///
		/// 		BGA / regular grid guidance: a translation aliased by one row or column matches interior
		/// 		points to the wrong neighbour at ~0 distance and only fails on the boundary row/column, so
		/// 		its inlier ratio is close to (rows-1)/rows (e.g. 0.9 for a 10x10 grid, 0.967 for 30x30). Set
		/// 		minInlierRatio tightly to reject such aliasing: a practical guide is
		/// 		minInlierRatio = 1 - (expected missing-ball fraction) - 1/min(rows,cols) of margin. Reverse
		/// 		(moving-side) missing/extra points are naturally absorbed by the fixed-referenced ratio.
		///
		/// 		By default no criterion is configured (fully backward compatible, zero cost): getInlierRatio()
		/// 		returns -1 and getConvergenceAccepted() returns true.
		///
		/// @param	inlierDistance	The inlier distance threshold. 0 selects an automatic value of
		/// 						0.3 x (median fixed self-nearest spacing), i.e. 0.3 of the estimated grid pitch.
		/// @param	minInlierRatio	The minimum acceptable inlier ratio, in (0, 1].
		void setConvergenceCriterion(float inlierDistance, float minInlierRatio);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Clears any configured convergence criterion (restores the default
		/// 		no-gate, zero-cost behavior). Not allowed after initialization.
		void clearConvergenceCriterion();

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Returns true when a convergence criterion is configured.
		bool hasConvergenceCriterion() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Gets the configured inlier distance threshold (0 = automatic).
		float getConvergenceInlierDistance() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Gets the configured minimum inlier ratio.
		float getConvergenceMinInlierRatio() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Convergence 판정] Enables the reverse (moving-side) matching check in the convergence
		/// 		criterion pass. When enabled (and a criterion is configured), the verification pass also
		/// 		builds a nearest-neighbour index over the transformed fixed points and queries each moving
		/// 		point against it: the moving inlier ratio is (moving points within inlierDistance of some
		/// 		transformed fixed point) / (number of moving points). Acceptance then requires BOTH the
		/// 		forward ratio and the moving ratio to reach minInlierRatio (same threshold for both).
		///
		/// 		This detects moving-side clutter / many-to-one correspondences that the forward-only ratio
		/// 		misses: when the fixed set is a subset of the moving set, a forward ratio of 1.0 can falsely
		/// 		accept even though many moving points are unmatched. The reverse check does not need the
		/// 		transform inverse (it reuses the forward pass's transformed fixed points), so it works for all
		/// 		transform models.
		///
		/// 		Limitation: for a fixed set that is a strict sub-grid of the moving set under pure-translation
		/// 		aliasing, the moving ratio is the same before and after the aliased shift ((M-k)/M), so the
		/// 		reverse check does not disambiguate that case either; its primary value is moving-side
		/// 		clutter / many-to-one detection and symmetric thresholding.
		///
		/// 		Default is false (fully backward compatible, zero extra cost). Opt-in; not allowed after
		/// 		initialization. Enabling it without a configured convergence criterion raises at run().
		/// @param	val	True to enable the reverse (moving-side) matching check.
		void setConvergenceBidirectionalEnabled(bool val);
		bool getConvergenceBidirectionalEnabled() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Selects when multi-start optimization runs. MultiStartTriggerType::Always
		/// 		(default) always runs the seed grid. MultiStartTriggerType::OnFailure first runs a single
		/// 		start from the (centroid-adjusted) initial position, evaluates the convergence criterion, and
		/// 		only runs the multi-start retry when the criterion fails. OnFailure requires both a configured
		/// 		convergence criterion (setConvergenceCriterion) and setMultiStartEnabled(true); run() throws
		/// 		otherwise. On the OnFailure retry the already-tried initial seed is excluded and translation
		/// 		seeds participate automatically (BGA aliasing recovery is primarily a translation search).
		/// @param	val	The multi-start trigger type.
		void setMultiStartTrigger(MultiStartTriggerType val);
		MultiStartTriggerType getMultiStartTrigger() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the translation seed grid step in physical units. Seeds offset the
		/// 		translation slots of the initial position by multiples of this step. 0 selects an automatic
		/// 		value equal to the estimated grid pitch (median fixed self-nearest spacing). Used when
		/// 		translation seeds participate: either an explicit translation radius is set, or the OnFailure
		/// 		retry (which auto-participates translation). Must not be negative.
		/// @param	val	The translation seed step (0 = auto = grid pitch).
		void setMultiStartTranslationStep(float val);
		float getMultiStartTranslationStep() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the translation seed grid radius in physical units. Seeds cover the
		/// 		initial translation +- radius per axis. 0 selects an automatic value of 2 x (grid pitch),
		/// 		i.e. +-2 cells per axis (5 offsets). Translation seeds only participate when this radius is
		/// 		set (> 0) on the Always trigger, or automatically on the OnFailure retry. Must not be negative.
		/// @param	val	The translation seed radius (0 = auto = 2 x grid pitch).
		void setMultiStartTranslationRadius(float val);
		float getMultiStartTranslationRadius() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence Direction] Selects which point set plays the internal fixed (transform
		/// 		target / pre-sampled reference) role.
		/// 		- CorrespondenceDirectionType::FixedToMoving (default): internal fixed = user fixed; the
		/// 		  optimizer solves fixed->moving. Fully backward compatible (bit-identical to the previous
		/// 		  behavior); the derived state is built in initialize() as before.
		/// 		- CorrespondenceDirectionType::MovingToFixed: internal fixed = user moving; the optimizer
		/// 		  solves moving->fixed. Use when the moving set is severely deficient (missing balls): using
		/// 		  the richer fixed set as the search target lowers the pose error.
		/// 		- CorrespondenceDirectionType::Auto: pick MovingToFixed when the moving set has fewer points
		/// 		  than the fixed set, FixedToMoving otherwise. When a convergence criterion is configured and
		/// 		  the first attempt fails, the opposite direction is rebuilt and retried and the better result
		/// 		  is kept (accepted first, otherwise higher canonical inlier ratio).
		///
		/// 		The result exposure convention is invariant across directions: getResult()->getPoseMatrix()
		/// 		is always the moving->fixed pose and getResult()->getTransform() always maps fixed->moving.
		/// 		Iteration history is exposed in the internal optimization direction
		/// 		(RegistrationResult::getCorrespondenceDirectionUsed).
		///
		/// 		Restrictions for MovingToFixed / Auto (raised as exceptions in initialize()): only built-in
		/// 		linear transform types via setTransformType() (no user-injected setTransform()), identity
		/// 		initial parameters (use setCentroidInitializationEnabled(true) for a robust start instead) and
		/// 		no parameter bounds. Cannot be changed after initialization.
		///
		/// 		Cost note: for MovingToFixed / Auto the internal fixed set (= user moving) is only known at
		/// 		run() time, so the transform / metric fixed buffers are built lazily on the first run() and
		/// 		rebuilt whenever the resolved direction changes or the user fixed set is replaced. Some
		/// 		parameter-size / point-set validation therefore moves from initialize() to the first run().
		/// @param	val	The correspondence direction.
		void setCorrespondenceDirection(CorrespondenceDirectionType val);
		CorrespondenceDirectionType getCorrespondenceDirection() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	[Covariance 진단] Enables parameter covariance estimation on the NonlinearLeastSquares (LM)
		/// 		path. When enabled, after run() the winning transform's correspondences and Huber weights are
		/// 		re-fixed and the Jacobian is evaluated once to produce Cov = σ̂²(J·Jᵀ)⁻¹ with
		/// 		σ̂² = Σr²/(M−P). The result is exposed via RegistrationResult::getParameterCovariance() /
		/// 		getParameterStdDev() / getResidualSigma2() / getCovarianceDegreesOfFreedom().
		///
		/// 		The covariance is expressed in the internal optimization parameter space (see
		/// 		RegistrationResult::getCorrespondenceDirectionUsed) and captures only the fixed-correspondence
		/// 		linearized (Gauss-Newton) uncertainty: correspondence-switch uncertainty is not modeled, and the
		/// 		Huber IRLS weights are treated as fixed. When M−P ≤ 0 or the normal matrix is singular the
		/// 		covariance is left empty (getResidualSigma2() returns -1) rather than raising.
		///
		/// 		Default is false (fully backward compatible, zero cost — the extra Jacobian evaluation only runs
		/// 		when enabled). Only the NonlinearLeastSquares path supports it: enabling it together with the
		/// 		DirectMethod (Powell) or ClosedForm path raises an exception in initialize(). Not allowed after
		/// 		initialization.
		/// @param	val	True to enable covariance estimation.
		void setCovarianceEstimationEnabled(bool val);
		bool getCovarianceEstimationEnabled() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[Correspondence 진단] Enables capturing the intermediate correspondence diagnostics
		/// 		(fixed→moving indices, unweighted residual distances, Huber weights) at the winning transform
		/// 		into the result. Supported on the NonlinearLeastSquares (LM) and ClosedForm paths, which both
		/// 		use the vector metric; the diagnostics are captured after the winner correspondences are
		/// 		re-fixed. The DirectMethod (Powell) path does not use the vector metric, so it leaves the
		/// 		diagnostics empty even when this option is on (documented exception).
		///
		/// 		The diagnostics are exposed via RegistrationResult::getDiagCorrespondence() /
		/// 		getDiagResiduals() / getDiagWeights(). To keep the product (Release) path free of the extra
		/// 		bookkeeping, the fields are only populated on Debug builds (#ifdef _DEBUG); on Release builds the
		/// 		option is accepted but the diagnostics stay empty. Default is false. Not allowed after
		/// 		initialization.
		/// @param	val	True to enable correspondence diagnostics capture (Debug builds only).
		void setDebugCorrespondenceDiagEnabled(bool val);
		bool getDebugCorrespondenceDiagEnabled() const;

	public:
		/// @brief	Initializes this object
		/// 		To perform initialization, all settings related to optimization and conversion must be completed
		/// 		and fixed point set settings must be completed.
		/// 		Note that settings other than fixed point set cannot be changed	after initialization.
		/// 		The fixed point set can be replaced even after initialization through setFixedPointSet.
		/// 		If initialization fails, user settings (fixed point set, transform settings, initial
		/// 		parameters) are preserved so that initialize() can be retried after fixing the settings.
		void initialize();

		///-------------------------------------------------------------------------------------------------
		/// @brief	get the initialized state
		///
		/// @return	True if it initialized.
		bool initialized();

		/// @brief	It frees internally allocated memory and releases the initialization state. 
		/// 		Now you can change the settings for optimization or conversion again.
		void cleanUp();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The optimal transformation that matches the moving point set transferred as a parameter to the fixed point set is obtained.
		/// 		The result of the registration performed can be obtained through the getResult function.
		///
		/// @param	movingImage	The moving point set.

		void run(PointSetPointer movingImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	After matching, the result of matching is obtained. 
		/// 		In this result object, not only the transformation matrix that converts moving data into fixed data, 
		/// 		but also various data for analysis are stored together.
		///
		/// @return	The registration result object.
		typename RegistrationResult<Dim>::Pointer getResult() const;


	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

		/// @brief	Default constructor
		PointSetRegistration();

	private:
		PointSetRegistration(const PointSetRegistration& rhs) = delete;

		PointSetRegistration& operator=(const PointSetRegistration& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};



}
