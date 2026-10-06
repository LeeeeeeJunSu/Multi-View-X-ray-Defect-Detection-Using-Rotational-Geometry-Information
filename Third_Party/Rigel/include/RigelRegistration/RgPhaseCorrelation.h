///-------------------------------------------------------------------------------------------------
/// @file	RigelRegistration\RgPhaseCorrelation.h

#pragma once
#include "RigelCore/RgVectorX.h"
#include "RigelCore/RgVectorTypes.hpp"
#include "RigelRegistration/RgRegistrationDef.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	Options controlling the phase-correlation and Fourier-Mellin estimators.

	struct PhaseCorrelationOptions
	{
		bool useWindow = true;			///< Apply a Hann window before padding to suppress FFT edge leakage.
		uint peakCandidates = 1;		///< Number of correlation peaks (K) to report, in descending strength.
		int peakSuppressionRadius = 3;	///< Square neighbour-suppression half-size between successive peaks.
		float eps = 1e-3f;				///< Magnitude stabilizer for the whitening step (absolute).
		bool highPassEmphasis = true;	///< Fourier-Mellin: emphasize high frequencies of the magnitude spectrum.
		float minScale = 0.5f;			///< Fourier-Mellin: minimum recoverable scale.
		float maxScale = 2.0f;			///< Fourier-Mellin: maximum recoverable scale.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	A single phase-correlation peak.
	/// 		The displacement is the pixel shift that maps the fixed image onto the moving image,
	/// 		i.e. moving(x) ~= fixed(x - displacement). It is expressed in fixed-image pixel units.

	struct PhaseCorrelationPeak
	{
		RgPoint2f displacement;	///< Sub-pixel (dx, dy) shift in pixels.
		float peakValue = 0.0f;	///< Correlation surface value at the peak.
		float confidence = 0.0f;	///< Ratio of this peak to the next strongest peak (>= 1 when well separated).
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	Result of a translation-only phase correlation, holding the peak candidates in
	/// 		descending strength order.

	struct PhaseCorrelationResult
	{
		std::vector<PhaseCorrelationPeak> peaks;	///< Candidate peaks, strongest first.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	A single 3D phase-correlation peak.
	/// 		The displacement is the voxel shift that maps the fixed volume onto the moving volume,
	/// 		i.e. moving(x) ~= fixed(x - displacement). It is expressed in fixed-volume voxel units and
	/// 		follows the identical sign/centre convention as the 2D estimator.

	struct PhaseCorrelation3DPeak
	{
		RgPoint3f displacement;	///< Sub-voxel (dx, dy, dz) shift in voxels.
		float peakValue = 0.0f;	///< Correlation surface value at the peak.
		float confidence = 0.0f;	///< Ratio of this peak to the next strongest peak (>= 1 when well separated).
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	Result of a translation-only 3D phase correlation, holding the peak candidates in
	/// 		descending strength order.

	struct PhaseCorrelation3DResult
	{
		std::vector<PhaseCorrelation3DPeak> peaks;	///< Candidate peaks, strongest first.
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegFunction
	/// @brief	One-shot FFT phase correlation estimating the translation between a fixed and a moving
	/// 		3D volume, without an initial guess. Translation only (there is no 3D Fourier-Mellin).
	/// 		A separate 3D path from the 2D estimator; it reuses the dimension-generic FFT/window/shift
	/// 		utilities and casts the inputs to float internally, so all gray voxel types are supported.
	/// 		Only shifts within +-N/2 of the padded size are representable (circular-correlation limit).

	template <typename T>
	RIGELREGISTRATION_API PhaseCorrelation3DResult rgPhaseCorrelation3D(Image<T, 3>* fixed, Image<T, 3>* moving,
		const PhaseCorrelationOptions& options = PhaseCorrelationOptions());

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	Result of Fourier-Mellin rotation/scale/translation estimation.
	/// 		The transform maps the fixed image onto the moving image: rotate by theta and scale by
	/// 		scale about the fixed image pixel-grid centre (index floor(size/2)), then translate by
	/// 		translation (fixed-image pixel units). The translation is the composed forward
	/// 		translation t = scale * R(theta) * d, where d is the residual shift measured after
	/// 		undoing the rotation/scale; the composition is done internally.

	struct FourierMellinResult
	{
		float theta = 0.0f;			///< Rotation in radians.
		float scale = 1.0f;			///< Scale factor.
		RgPoint2f translation;		///< Composed forward translation t = scale * R(theta) * d in pixels.
		float confidence = 0.0f;	///< Translation peak confidence of the accepted hypothesis.
	};




	template <typename T>
	class RIGELREGISTRATION_API PhaseCorrelationParam : public Object
	{
	public:
		using Self = PhaseCorrelationParam;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(PhaseCorrelationParam);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a reusable parameter object for a fixed image. The padded FFT size, the Hann
		/// 		windows, the fixed-image spectrum, the FFT plans, and the fixed log-polar spectrum are
		/// 		computed once and reused across moving images. Moving images whose size differs from
		/// 		the fixed image are supported: a Hann window is cached per size, and the common padded
		/// 		FFT size grows to cover max(fixed, moving) per axis (the fixed caches are rebuilt once
		/// 		when that happens).

		static Pointer New(Image<T, 2>* fixedImage, const PhaseCorrelationOptions& options = PhaseCorrelationOptions());

		~PhaseCorrelationParam();

		const PhaseCorrelationOptions& getOptions() const;
		Size<uint, 2> getPaddedSize() const;

	private:
		PhaseCorrelationParam(Image<T, 2>* fixedImage, const PhaseCorrelationOptions& options);

	public:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};




	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	FFT phase correlation estimating the translation between a fixed image (captured in the
	/// 		parameter object) and a moving image, without an initial guess. Only shifts within
	/// 		+-N/2 of the padded size are representable.

	template <typename T>
	class RIGELREGISTRATION_API PhaseCorrelation
	{
	public:
		static PhaseCorrelationResult execute(Image<T, 2>* moving, PhaseCorrelationParam<T>* param);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RegClass
	/// @brief	Fourier-Mellin estimation of rotation, scale, and translation between the fixed image
	/// 		(in the parameter object) and a moving image. Resolves the intrinsic 180-degree rotation
	/// 		ambiguity of the magnitude spectrum by testing both hypotheses.

	template <typename T>
	class RIGELREGISTRATION_API FourierMellin
	{
	public:
		static FourierMellinResult execute(Image<T, 2>* moving, PhaseCorrelationParam<T>* param);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RegFunction
/// @brief	One-shot phase correlation between a fixed and a moving image (builds a temporary
/// 		parameter object).

template <typename T>
inline rg::PhaseCorrelationResult rgPhaseCorrelation(rg::Image<T, 2>* fixed, rg::Image<T, 2>* moving,
	const rg::PhaseCorrelationOptions& options = rg::PhaseCorrelationOptions())
{
	auto param = rg::PhaseCorrelationParam<T>::New(fixed, options);
	return rg::PhaseCorrelation<T>::execute(moving, param.get());
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RegFunction
/// @brief	One-shot Fourier-Mellin estimation between a fixed and a moving image.

template <typename T>
inline rg::FourierMellinResult rgFourierMellin(rg::Image<T, 2>* fixed, rg::Image<T, 2>* moving,
	const rg::PhaseCorrelationOptions& options = rg::PhaseCorrelationOptions())
{
	auto param = rg::PhaseCorrelationParam<T>::New(fixed, options);
	return rg::FourierMellin<T>::execute(moving, param.get());
}
