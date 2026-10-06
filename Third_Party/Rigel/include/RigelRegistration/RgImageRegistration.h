#pragma once
#include "RigelCore/RgVectorX.h"
#include "RigelCore/RgTime.h"
#include "RigelCore/RgMaskImage.h"
#include "RgRegistrationDef.h"
#include "RgRegistrationResult.h"






namespace rg
{
	template <typename T, uint InputDim, uint OutputDim>
	class Transform;
	/// @ingroup RegClass
	/// @brief	A class that represents the image registration.
	/// 		ImageRegistration uses an optimization process to obtain
	/// 		an optimal transformation from one Image (Moving Image)
	/// 		to another Image (Fixed Image).
	///
	/// The registration is composed of exchangeable components, following the ITK design:
	/// - Transform (setTransformType / setTransform): the transform model being optimized.
	/// - Similarity metric (setSimilarityMeasureType): CrossCorrelation, MeanSquare, or MutualInformation.
	/// - Optimizer (setOptimizationType): DirectMethod (Powell), FirstOrderDerivativeBased
	///   (regular-step gradient descent), or QuasiNewton (L-BFGS-B).
	/// - Multi-resolution pyramid (setMultiResolutionLevels) and multi-start seeding
	///   (setMultiStartEnabled) for robustness against large initial misalignment and local minima.
	///
	/// Direction convention: the internally optimized transform maps fixed-space points to
	/// moving-space points, because the fixed image is a constant reference whose sample points
	/// can be prepared once while the moving image changes every run. The result exposes both
	/// directions: RegistrationResult::getTransform() returns the fixed-to-moving transform
	/// (the mapping needed to resample the moving image onto the fixed grid), and
	/// RegistrationResult::getPoseMatrix() / getBestPosition() are expressed in the
	/// moving-to-fixed convention for matrix-representable transforms.
	///
	/// Typical usage: configure everything, call initialize() once, then call run() for each
	/// moving image. The fixed image, its sample points, and the pyramid are prepared at
	/// initialization and reused across runs, which makes repeated inspection of many moving
	/// images against one reference efficient. Passing GPU images (RgMemGpu) runs the metric
	/// evaluation on the GPU.
	///
	/// @code
	/// auto registration = ImageRegistration<float, 2>::New();
	/// registration->setFixedImage(fixedImage);
	/// registration->addFixedImageRegion(ImageRegion<uint, 2>(rgIndex2u(100, 100), rgSize2u(200, 200)), 0.5f);
	/// registration->setTransformType(TransformModelType::TranslationRotation);
	/// registration->setSimilarityMeasureType(SimilarityMeasureType::CrossCorrelation);
	/// registration->setOptimizationType(OptimizationType::FirstOrderDerivativeBased);
	/// registration->setMaximumIteration(100);
	/// registration->initialize();
	///
	/// registration->run(movingImage);
	/// auto result = registration->getResult();
	/// auto pose = result->getPoseMatrix();	// moving-to-fixed
	/// @endcode
	///
	struct InternalImageRegistrationAccess;

	/// @tparam T		Image pixel format
	/// @tparam Dim		Dimension of image (2 or 3).
	template <typename T, uint Dim>
	class RIGELREGISTRATION_API ImageRegistration : public Object
	{
		// 내부 생성 경로(internal/RgInternalImageRegistration.h)의 접근자. #581
		friend struct InternalImageRegistrationAccess;

	public:
		using Self = ImageRegistration;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(ImageRegistration);

	public:
		using ImageType = Image<T, Dim>;
		using ImagePointer = typename ImageType::Pointer;
		using RegionType = ImageRegion<uint, Dim>;
#ifdef __HALF_PRECISION_REGISTRATION_SUPPORT__
		using TransformPointElemType = RgHalf;
#else
		using TransformPointElemType = float;
#endif
		using TransformType = Transform<TransformPointElemType, Dim, Dim>;
		using TransformPointer = std::shared_ptr<TransformType>;

	public:
		virtual ~ImageRegistration();

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	The dimension of the optimization parameter is determined according to the type of transformation. 
		/// 		Having as few dimensions as possible makes the algorithm more efficient and robust.
		/// 		In other words, setting the TranslationRotationScale value when the data has only translation transformation results in an unnecessary search, which reduces efficiency.
		///
		/// @param	transform	   	The transform.
		/// 						
		/// @param	initialPosition	(Optional) Initial value according to set conversion type.
		/// 						If not specified, the vector corresponding to the identity transformation (no transformation is performed) is set as the initial value.
		/// 						When you want to designate an initial value because there is a particularly desired initial value, use the initialParameter2D function to reduce mistakes.
		/// 						
		void setTransformType(TransformModelType transform, const VectorXf& initialPosition = VectorXf());

		///-------------------------------------------------------------------------------------------------
		/// @brief	Injects a user-created transform object instead of selecting a TransformModelType.
		/// 		Use this to configure transform-specific properties in advance, such as the rotation
		/// 		center of an Euler transform or the mesh size of a B-spline transform.
		/// 		The injected transform is copied at initialization when the transform supports copying.
		///
		/// @param	transform	   	The transform object. Must not be null.
		/// @param	initialPosition	(Optional) Initial parameter vector. When omitted, the current
		/// 						parameters of the injected transform are used.

		void setTransform(TransformPointer transform, const VectorXf& initialPosition = VectorXf());

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the active transform object.
		/// 		After run() the transform holds the optimized parameters in the internally optimized
		/// 		direction (fixed-to-moving). Use RegistrationResult::getPoseMatrix() for the
		/// 		moving-to-fixed pose convention.
		///
		/// @return	The transform. Before initialization this is the injected user transform, or null
		/// 		when a TransformModelType is used.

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
		/// @brief	Sets optimization type
		/// 		Image registration operates based on an optimization technique, and depending on the optimization technique, 
		/// 		first and second-order derivative may be requested or direct search may be attempted.
		///
		/// @param	val	The value.

		void setOptimizationType(OptimizationType val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets optimization type
		/// 		Image registration operates based on an optimization technique, and depending on the optimization technique, 
		/// 		first and second-order derivative may be requested or direct search may be attempted.
		/// 		
		/// @return	The optimization type.

		OptimizationType  getOptimizationType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets lower and upper bounds for transform parameters.
		/// 		With OptimizationType::QuasiNewton the underlying L-BFGS-B optimizer handles the bounds
		/// 		as hard box constraints. With other optimization types the bounds are applied as a soft
		/// 		constraint by adding a quadratic exterior penalty to the similarity metric, so the result
		/// 		may slightly exceed the bounds. Use setParameterBoundPenaltyWeight to control the strength.
		/// 		The lower and upper vectors must have the same size as the active transform parameter vector.
		/// 		For B-spline transforms, these bounds are applied to control point displacement parameters.
		///
		/// @param	lowerBound	The lower bound for each transform parameter.
		/// @param	upperBound	The upper bound for each transform parameter.

		void setParameterBounds(const VectorXf& lowerBound, const VectorXf& upperBound);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears previously configured transform parameter bounds.

		void clearParameterBounds();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the penalty weight used when parameter bounds are applied as a soft constraint.
		/// 		The penalty is the weight multiplied by the squared bound violation normalized by the
		/// 		bound range of each parameter, so the weight is dimensionless. The default value is 10,
		/// 		which is appropriate for the CrossCorrelation metric whose value range is [-1, 0].
		/// 		Increase the weight when the metric value scale is larger, such as MeanSquare.
		/// 		This value is ignored when OptimizationType::QuasiNewton applies hard bounds natively.
		///
		/// @param	val	The penalty weight. Must not be negative.

		void setParameterBoundPenaltyWeight(float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the penalty weight used when parameter bounds are applied as a soft constraint.
		///
		/// @return	The penalty weight.

		float getParameterBoundPenaltyWeight() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Enables multi-start optimization for local minima mitigation.
		/// 		When enabled, a translation seed grid is screened at the coarsest level with one
		/// 		metric evaluation per seed, the best K seeds are optimized at the coarsest level,
		/// 		and the winner is passed to the remaining pyramid levels. The default is false.
		/// 		Supported transforms: Translation, TranslationRotation, TranslationRotationScale,
		/// 		Affine (and user transforms of these families). B-spline is not supported.
		/// 		The elapsed time of the coarsest level result reflects only the winning seed run,
		/// 		not the screening or the other candidate runs.
		///
		/// @param	val	True to enable multi-start.

		void setMultiStartEnabled(bool val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Gets whether multi-start optimization is enabled.

		bool getMultiStartEnabled() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the translation seed grid spacing in physical units.
		/// 		0 means automatic: twice the coarsest level pixel spacing. When the automatic
		/// 		spacing would create more seeds per axis than the internal limit, the spacing is
		/// 		enlarged automatically. An explicit spacing that creates too many seeds raises an
		/// 		exception instead. The default is 0.
		///
		/// @param	val	The grid spacing. Must not be negative.

		void setMultiStartTranslationStep(float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Gets the translation seed grid spacing. 0 means automatic.

		float getMultiStartTranslationStep() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the translation seed grid radius in physical units.
		/// 		Seeds cover the initial position +- radius per axis. 0 means automatic: the
		/// 		translation component range of the parameter bounds when configured, otherwise
		/// 		25 percent of the fixed image physical size per axis. The default is 0.
		///
		/// @param	val	The grid radius. Must not be negative.

		void setMultiStartTranslationRadius(float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Gets the translation seed grid radius. 0 means automatic.

		float getMultiStartTranslationRadius() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Sets the number of best screened seeds that are optimized at the
		/// 		coarsest level. The default is 3.
		///
		/// @param	val	The number of candidates. Must be at least 1.

		void setMultiStartTopK(uint val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[MultiStart] Gets the number of best screened seeds that are optimized.

		uint getMultiStartTopK() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit] Enables FFT-based global initialization of the transform.
		/// 		When enabled, run() estimates the translation (phase correlation) and, for models with
		/// 		rotation/scale, the rotation and scale (Fourier-Mellin) directly from the fixed and moving
		/// 		images, without any initial guess, and uses the result as the optimizer start position.
		/// 		The default is false, which preserves the existing behavior.
		///
		/// 		IMPORTANT: when enabled, the estimated parameters completely replace the user-provided
		/// 		initial position (setTransformType / setTransform initialPosition); the user initial
		/// 		position is only used when global initialization is disabled.
		///
		/// 		2D supports the Translation, TranslationRotation, TranslationRotationScale, and Affine
		/// 		models (phase correlation + Fourier-Mellin). 3D supports the Translation model only via a
		/// 		separate 3D phase-correlation path (there is no 3D Fourier-Mellin); the volumes are
		/// 		downsampled with a Gaussian pyramid before correlation and the level-voxel displacement is
		/// 		converted back to a physical translation using the pyramid level spacing. It raises an
		/// 		exception at run() for a 3D non-translation model, B-spline or non-mappable transforms, or
		/// 		(when moving-image geometry override is off) a fixed/moving geometry mismatch.
		///
		/// @param	val	True to enable global initialization.

		void setGlobalInitializationEnabled(bool val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit] Gets whether FFT-based global initialization is enabled.

		bool getGlobalInitializationEnabled() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit] Sets the number of phase-correlation peak candidates (K) reported by the
		/// 		translation estimate. When multi-start is also enabled, the K strongest peaks are injected
		/// 		as additional translation seeds, which helps on periodic patterns whose correlation surface
		/// 		has several competing peaks. When multi-start is disabled, only the strongest peak is used.
		/// 		The default is 1.
		///
		/// @param	val	The number of candidates. Must be at least 1.

		void setGlobalInitializationPeakCandidates(uint val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	[GlobalInit] Gets the number of phase-correlation peak candidates (K).

		uint getGlobalInitializationPeakCandidates() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns true when transform parameter bounds are configured.
		///
		/// @return	True if parameter bounds are configured.

		bool hasParameterBounds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the lower bound vector for transform parameters.
		///
		/// @return	The lower parameter bound vector. Empty if bounds are not configured.

		VectorXf getLowerParameterBound() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the upper bound vector for transform parameters.
		///
		/// @return	The upper parameter bound vector. Empty if bounds are not configured.

		VectorXf getUpperParameterBound() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets similarity measure type.
		/// 		Set the measurement method to compare the similarity between moving and fixed images.
		/// 		CrossCorrelation and MeanSquare are suitable when both images share the same intensity
		/// 		characteristics. MutualInformation also handles multi-modal data or inverted/non-linear
		/// 		intensity mappings; see the user manual for its usage notes (sampling region and
		/// 		stop-criteria recommendations).
		///
		/// @param	val	The similarity measure value to compare the similarity between moving and fixed images.

		void setSimilarityMeasureType(SimilarityMeasureType val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets similarity measure type.
		/// 		
		/// @return	The similarity measure type to compare the similarity between moving and fixed images.

		SimilarityMeasureType getSimilarityMeasureType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the metric sampling mode. The default is ImageMetricSamplingMode::Direct,
		/// 		which is correct for all transforms. VirtualStagedBulkThenDeformable is intended for
		/// 		staged B-spline registration on top of a bulk transform matrix; see the enum
		/// 		documentation for details.
		///
		/// @param	val	The sampling mode.

		void setMetricSamplingMode(ImageMetricSamplingMode val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the metric sampling mode.

		ImageMetricSamplingMode getMetricSamplingMode() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets fixed image
		/// 		As an image used as a reference, all patterns are set from a Fixed Image.
		/// 		However, FixedImage setting must be performed before initialization. 
		/// 		If you want to set a fixed image after initialization, you must use the updateFixedImage function.
		///
		/// @param	fixedImage	The fixed image.

		void setFixedImage(ImagePointer fixedImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets fixed image
		///			As an image used as a reference, all patterns are set from a Fixed Image.
		/// @return	The fixed image.

		ImagePointer getFixedImage() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Updates the fixed image described by fixedImage
		///
		/// @param	fixedImage	The fixed image.

		void updateFixedImage(ImagePointer fixedImage);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a pixel-wise fixed image mask that excludes pixels from sampling.
		/// 		Convention: 0 = excluded, non-zero = included. The samples used by the metric are the
		/// 		intersection of the configured sampling regions and the mask, so bad areas, ROI borders,
		/// 		or padding can be removed at pixel granularity. The mask must have the same size as the
		/// 		fixed image; the size is validated at initialize() (and when updateFixedImage() replaces
		/// 		the fixed image). For multi-resolution registration the mask is reduced per level with a
		/// 		factor-2 block majority rule. Must be set before initialization.
		///
		/// @param	mask	The fixed image mask. Must not be null.

		void setFixedImageMask(typename MaskImage<Dim>::Pointer mask);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears a previously configured fixed image mask. Must be called before initialization.

		void clearFixedImageMask();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the configured fixed image mask, or null when none is set.
		///
		/// @return	The fixed image mask.

		typename MaskImage<Dim>::Pointer getFixedImageMask() const;



	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets number of fixed pattern region.
		///
		/// @return	The number of fixed region.

		size_t getNumberOfFixedRegion() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets pattern region in the fixed image.
		///
		/// @param	idx	Zero-based index of the pattern region.
		///
		/// @return	The fixed image pattern region.

		const RegionType& getFixedImageRegion(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets sampling ratio
		/// 		All points in the pattern area are not used, but are sampled and used at a specified rate. 
		/// 		This can be adjusted through the sampling ratio, and the set sampling ratio can be obtained through this function.
		///
		/// @param	idx	Zero-based index of the pattern region.
		///
		/// @return	The sampling ratio.

		float getSamplingRatio(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Add the pattern region within the fixed image.
		/// 		Processing time can be reduced by using only a part of an image as a pattern without having to register all image areas as patterns. 
		/// 		Fixed Image Region, which is registered as a pattern, is more effective when selecting an area with significant changes rather than 
		/// 		a flat area within the image.
		///
		/// @param	region		 	The region.
		/// @param	samplingRatio	The sampling ratio. All points in the pattern area are not used, but are sampled and used at a specified rate.
		/// 						Set the sampling rate used at this time.

		void addFixedImageRegion(const RegionType& region, float samplingRatio);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets whether the moving image geometry is interpreted as the fixed image geometry during registration.
		/// 		The original moving image object is not modified. Only the internal moving image view used by
		/// 		the metric receives the fixed image origin, spacing, and direction. The default value is true.
		/// 		This option is useful when fixed and moving images have the same pixel grid but different physical
		/// 		origins, such as repeated NDT registration against a fixed reference image.
		///
		/// @param	val	True to override moving image origin, spacing, and direction with fixed image information.

		void setOverrideMovingImageInformationWithFixedImage(bool val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets whether moving image geometry is overridden by fixed image geometry during registration.
		///
		/// @return	The override setting.

		bool getOverrideMovingImageInformationWithFixedImage() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the number of multi-resolution pyramid levels.
		/// 		The default value is 1, which preserves the existing single-resolution behavior.
		/// 		Each additional level uses a fixed uniform shrink factor of 2.
		/// 		Registration is executed from the coarsest level to level 0, and the optimized parameters from
		/// 		each level are passed as the initial position of the next finer level.
		///
		/// @param	val	The number of pyramid levels.

		void setMultiResolutionLevels(uint val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the number of multi-resolution pyramid levels.
		///
		/// @return	The number of pyramid levels.

		uint getMultiResolutionLevels() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets maximum iterations of optimization
		/// 		This value is applied to every multi-resolution level. Use the level-specific overload when
		/// 		different limits are required per level.
		///
		/// @param	val	The maximum iteration.

		void setMaximumIteration(size_t val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets maximum iterations of optimization for a specific multi-resolution level.
		/// 		Level 0 is the finest resolution level. The largest level index is the coarsest level.
		/// 		The value affects only the selected level and is preserved when level-specific stop criteria
		/// 		are also configured.
		///
		/// @param	level	The multi-resolution level.
		/// @param	val	The maximum iteration.

		void setMaximumIteration(uint level, size_t val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets maximum iterations of optimization
		///
		/// @return	The maximum iteration.

		size_t getMaximumIteration() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets maximum iterations of optimization for a specific multi-resolution level.
		/// 		Level 0 is the finest resolution level. The largest level index is the coarsest level.
		///
		/// @param	level	The multi-resolution level.
		///
		/// @return	The maximum iteration.

		size_t getMaximumIteration(uint level) const;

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
		/// @brief	Sets minimum step length for regular-step gradient descent.
		/// 		The optimizer stops when the relaxed step length becomes smaller than this value.
		///
		/// @param	val	The minimum step length.

		void setMinimumStepLength(float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets minimum step length for regular-step gradient descent.
		///
		/// @return	The minimum step length.

		float getMinimumStepLength() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets stop criteria that  indicates the stop condition of the optimization algorithm. 
		/// 		It can be set to end when the difference in cost function values between iterations is small or when the difference in parameter vectors is small.
		/// 		This value is applied to every multi-resolution level. Use the level-specific overload when
		/// 		different tolerances are required per level.
		///
		/// @param	type	The type.
		/// @param	val 	The value.

		void setStopCriteria(StopCriteriaType type, float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets stop criteria for a specific multi-resolution level.
		/// 		Level 0 is the finest resolution level. The largest level index is the coarsest level.
		/// 		For example, a relaxed CostDelta can be used at coarse levels and a stricter value at the
		/// 		finest level.
		///
		/// @param	level	The multi-resolution level.
		/// @param	type	The type.
		/// @param	val 	The value.

		void setStopCriteria(uint level, StopCriteriaType type, float val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stop criteria that indicates the stop condition of the optimization algorithm. 
		/// 		It can be set to end when the difference in cost function values between iterations is small or when the difference in parameter vectors is small.
		///
		/// @param	type	The type.
		///
		/// @return	The stop criteria.

		float getStopCriteria(StopCriteriaType type) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stop criteria for a specific multi-resolution level.
		/// 		Level 0 is the finest resolution level. The largest level index is the coarsest level.
		///
		/// @param	level	The multi-resolution level.
		/// @param	type	The type.
		///
		/// @return	The stop criteria.

		float getStopCriteria(uint level, StopCriteriaType type) const;
	
	public:
		/// @brief	Initializes this object
		/// 		To perform initialization, all settings related to optimization and conversion must be completed 
		/// 		and FixedImage settings must be completed. 	Note that settings other than FixedImage cannot be changed 
		/// 		after initialization. 
		/// 		In the case of FixedImage, it can be set even after initialization is completed through updateFixedImage 
		/// 		only for images with the same size and memory type.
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
		/// @brief	The optimal transformation that matches the moving image transmitted as a parameter to the fixed image is obtained.
		/// 		The result of the registration performed can be obtained through the getResult function.
		/// 		run() can be called repeatedly with different moving images after a single initialize();
		/// 		the fixed image sample points and the multi-resolution pyramid are reused across runs.
		/// 		Each run starts from the configured initial position, and the moving image must have
		/// 		the same memory type and device ID as the fixed image.
		///
		/// @param	movingImage	The moving image.

		void run(ImagePointer movingImage);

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
		ImageRegistration();

		// 내부 생성 경로 — 라이선스 게이트 없음. New()/기본 생성자는 게이트가 걸리는 공개 진입점이고,
		// 사내 제품 코드는 rgInternalNewImageRegistration 을 통해 이 경로를 쓴다. #581
		struct InternalCreateTag {};
		explicit ImageRegistration(InternalCreateTag);
		static Pointer newInternal();

	private:
		ImageRegistration(const ImageRegistration& rhs) = delete;

		ImageRegistration& operator=(const ImageRegistration& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}

