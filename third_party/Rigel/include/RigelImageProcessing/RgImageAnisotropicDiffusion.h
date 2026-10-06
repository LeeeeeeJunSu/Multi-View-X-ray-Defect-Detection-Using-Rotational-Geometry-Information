///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageAnisotropicDiffusion.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPEnum
	/// @brief	Edge stopping function used by anisotropic diffusion.
	enum class AnisotropicDiffusionEdgeStoppingFunction
	{
		/// Perona-Malik exponential conduction: exp(-(grad / kappa)^2)
		Exponential = 0,

		/// Perona-Malik reciprocal conduction: 1 / (1 + (grad / kappa)^2)
		ReciprocalQuadratic = 1
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Perona-Malik anisotropic diffusion filter.
	///
	/// This filter iteratively smooths homogeneous regions while reducing diffusion across large gradients.
	/// Internally the iteration is carried out in float precision and the final result is cast back to the
	/// requested output type. Reusable scratch buffers can be passed for real-time pipelines.
	///
	/// Reference:
	/// Perona, P. and Malik, J., "Scale-space and edge detection using anisotropic diffusion", 1990.
	///
	/// @tparam T		Pixel type.
	/// @tparam Dim	Image dimension. Currently 2D and 3D are supported.
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageAnisotropicDiffusion
	{
	public:
		struct Param
		{
			/// Number of explicit diffusion iterations.
			uint iteration = 10;

			/// Edge sensitivity parameter (Perona-Malik kappa). Larger values diffuse across stronger edges.
			float conductance = 10.0f;

			/// Explicit integration time step.
			/// Stability requirement: 0 < timeStep <= 0.5 / Dim.
			float timeStep = 0.15f;

			/// Edge stopping function.
			AnisotropicDiffusionEdgeStoppingFunction edgeStoppingFunction = AnisotropicDiffusionEdgeStoppingFunction::Exponential;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes anisotropic diffusion.
		///
		/// @param input			Input image.
		/// @param output		Output image. Must match size, memory type, and device.
		/// @param param			Filter parameters.
		/// @param scratchBuffer	(Optional) Reusable float scratch images. Two float images are used.
		static void execute(Image<T, Dim>* input, Image<T, Dim>* output, const Param& param = Param(), ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr);
	};
}

template <typename T, uint Dim>
inline void rgImageAnisotropicDiffusion(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	const typename rg::ImageAnisotropicDiffusion<T, Dim>::Param& param = typename rg::ImageAnisotropicDiffusion<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	rg::ImageAnisotropicDiffusion<T, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageAnisotropicDiffusion(
	rg::Image<T, Dim>* input,
	const typename rg::ImageAnisotropicDiffusion<T, Dim>::Param& param = typename rg::ImageAnisotropicDiffusion<T, Dim>::Param(),
	rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rg::ImageAnisotropicDiffusion<T, Dim>::execute(input, output.get(), param, scratchBuffer);
	return output;
}

template <typename T, uint Dim>
inline void rgImageAnisotropicDiffusion(
	rg::Image<T, Dim>* input,
	rg::Image<T, Dim>* output,
	uint iteration,
	float conductance,
	float timeStep = 0.15f,
	rg::AnisotropicDiffusionEdgeStoppingFunction edgeStoppingFunction = rg::AnisotropicDiffusionEdgeStoppingFunction::Exponential,
	rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	typename rg::ImageAnisotropicDiffusion<T, Dim>::Param param;
	param.iteration = iteration;
	param.conductance = conductance;
	param.timeStep = timeStep;
	param.edgeStoppingFunction = edgeStoppingFunction;
	rg::ImageAnisotropicDiffusion<T, Dim>::execute(input, output, param, scratchBuffer);
}

template <typename T, uint Dim>
inline typename rg::Image<T, Dim>::Pointer rgImageAnisotropicDiffusion(
	rg::Image<T, Dim>* input,
	uint iteration,
	float conductance,
	float timeStep = 0.15f,
	rg::AnisotropicDiffusionEdgeStoppingFunction edgeStoppingFunction = rg::AnisotropicDiffusionEdgeStoppingFunction::Exponential,
	rg::ScratchBufferN<float, Dim, 2>* scratchBuffer = nullptr)
{
	auto output = input->copy(RgCopyNoPixels);
	rgImageAnisotropicDiffusion(input, output.get(), iteration, conductance, timeStep, edgeStoppingFunction, scratchBuffer);
	return output;
}
