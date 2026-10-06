///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImagePveCorrection.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Partial Volume Effect (PVE) correction by iterative Van Cittert deconvolution.
	///
	/// Finite spatial resolution (system point spread function, PSF) blurs region boundaries and lowers
	/// the recovered contrast of small/thin structures. Assuming a shift-invariant Gaussian PSF, the
	/// acquired volume @f$ I @f$ is modeled as @f$ I = PSF \otimes O @f$ and the underlying object
	/// @f$ O @f$ is restored by the Van Cittert fixed-point iteration:
	/// @f[ O^{(k+1)} = O^{(k)} + \alpha \, (I - PSF \otimes O^{(k)}), \quad O^{(0)} = I @f]
	/// with an optional per-voxel non-negativity constraint. The Gaussian convolution reuses
	/// @ref rgImageGaussianBlur. The iteration runs in float precision and the result is cast back to the
	/// requested output type; reusable scratch buffers can be supplied for pipelines.
	///
	/// This is a single-modality post-reconstruction correction and therefore applicable to NDT CT
	/// volumes (unlike dual-modality PET/CT segmentation methods). Because deconvolution amplifies
	/// high-frequency noise, keep @c iterations small and, when the PSF estimate is uncertain, use a
	/// slightly narrower @c sigma than the measured one (under-deconvolution) to limit ringing.
	///
	/// References:
	/// - Van Cittert, P. H., "Zum Einfluss der Spaltbreite auf die Intensitatsverteilung...", 1931.
	/// - Wallsten, E., "Correction for partial volume effects in PET imaging", MSc thesis, 2011.
	/// - Akesson, L., "Partial Volume Correction in PET/CT", MSc thesis, 2008.
	///
	/// @tparam T	Pixel type (e.g. short, float).
	/// @tparam Dim	Image dimension. 2D and 3D are supported.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImagePveCorrection
	{
	public:
		struct Param
		{
			/// Standard deviation (in voxels) of the Gaussian PSF used for deconvolution, per axis.
			/// For ringing control use a value slightly below the measured PSF sigma (under-deconvolution).
			Vector<float, Dim> sigma = Vector<float, Dim>(1.0f);

			/// Van Cittert relaxation factor. Stable range is the open interval (0, 2); 1.0 is typical.
			float alpha = 1.0f;

			/// Number of Van Cittert iterations. Keep small to limit noise amplification.
			uint iterations = 5;

			/// Clamp each estimate to be non-negative. Enable only when voxel values represent a
			/// physically non-negative quantity. Signed CT gray values (e.g. HU with air < 0) must
			/// keep this disabled to avoid destroying data below zero.
			bool nonNegative = false;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the PVE correction.
		///
		/// @param input			Input volume.
		/// @param output			Output volume. Must match size, memory type, and device.
		/// @param param			Filter parameters.
		/// @param scratchBuffer	(Optional) Reusable float scratch images. Three float images are used.
		/// @param mask				(Optional) When set, only voxels inside the mask are corrected; the
		/// 						rest keep their input value. The mask is never applied to the internal
		/// 						blur, which would otherwise zero the border and diverge.
		static void execute(
			Image<T, Dim>* input,
			Image<T, Dim>* output,
			const Param& param = Param(),
			ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr,
			MaskImage<Dim>* mask = nullptr);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Partial Volume Effect correction (Van Cittert deconvolution). See rg::ImagePveCorrection.
template <typename T, uint Dim>
inline void rgImagePveCorrection(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	const typename rg::ImagePveCorrection<T, Dim>::Param& param = typename rg::ImagePveCorrection<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr,
	rg::MaskImage<Dim>* mask = nullptr)
{
	rg::ImagePveCorrection<T, Dim>::execute(input, output, param, scratchBuffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Partial Volume Effect correction (Van Cittert deconvolution). See rg::ImagePveCorrection.
template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImagePveCorrection(
	rg::Image<T, Dim>* input,
	const typename rg::ImagePveCorrection<T, Dim>::Param& param = typename rg::ImagePveCorrection<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr,
	rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImagePveCorrection<T, Dim>::execute(input, output.get(), param, scratchBuffer, mask);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Partial Volume Effect correction (Van Cittert deconvolution). See rg::ImagePveCorrection.
template <typename T, uint Dim>
inline void rgImagePveCorrection(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	const rg::Vector<float, Dim>& sigma,
	float alpha = 1.0f,
	uint iterations = 5,
	bool nonNegative = false,
	rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr,
	rg::MaskImage<Dim>* mask = nullptr)
{
	typename rg::ImagePveCorrection<T, Dim>::Param param;
	param.sigma = sigma;
	param.alpha = alpha;
	param.iterations = iterations;
	param.nonNegative = nonNegative;
	rg::ImagePveCorrection<T, Dim>::execute(input, output, param, scratchBuffer, mask);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Partial Volume Effect correction (Van Cittert deconvolution). See rg::ImagePveCorrection.
template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImagePveCorrection(
	rg::Image<T, Dim>* input,
	const rg::Vector<float, Dim>& sigma,
	float alpha = 1.0f,
	uint iterations = 5,
	bool nonNegative = false,
	rg::ScratchBufferN<float, Dim, 3>* scratchBuffer = nullptr,
	rg::MaskImage<Dim>* mask = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rgImagePveCorrection(input, output.get(), sigma, alpha, iterations, nonNegative, scratchBuffer, mask);
	return output;
}
