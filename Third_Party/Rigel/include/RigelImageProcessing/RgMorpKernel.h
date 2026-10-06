///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgMorpKernel.h

#pragma once
#include "RgConvolutionKernel.h"


namespace rg
{
	/// --------------------------------------
	/// @ingroup IPEnum
	/// @brief Shape of Morphology kernel
	enum MorpKernelShape
	{
		MorpKernelRect = 0,		///< Rectangular shaped kernel
		MorpKernelEllipse = 1,	///< Ellipse shaped kernel
	};

	class RIGELIMAGEPROCESSING_API RgMorpKernel
	{
	public:
		static ConvolutionKernel<1> create(MorpKernelShape shape, rg::Size<uint, 1>& size, rg::Point<int, 1>& anchor = rg::Point<int, 1>(-1));
		static ConvolutionKernel<2> create(MorpKernelShape shape, rg::Size<uint, 2>& size, rg::Point<int, 2>& anchor = rg::Point<int, 2>(-1));
		static ConvolutionKernel<3> create(MorpKernelShape shape, rg::Size<uint, 3>& size, rg::Point<int, 3>& anchor = rg::Point<int, 3>(-1));
	};



}
