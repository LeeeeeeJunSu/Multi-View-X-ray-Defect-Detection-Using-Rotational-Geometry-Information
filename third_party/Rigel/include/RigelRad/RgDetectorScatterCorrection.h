#pragma once

#include "RigelImageProcessing/RgImageProcessingScratchBuffer.h"





namespace rg
{
	namespace rad
	{		
		class RIGELRAD_API DetectorScatterCorrection
		{
		public:
			static void execute(Image<ushort, 2>* input, RgImage2f* kernel, Image<ushort, 2>* output, ScratchBuffer<RgComplex, 2>* scratch = nullptr);
		};
	}
}

inline void rgDetectorScatterCorrection(rg::Image<ushort, 2>* input, RgImage2f* kernel, rg::Image<ushort, 2>* output, rg::ScratchBuffer<RgComplex, 2>* scratch = nullptr)
{rg::rad::DetectorScatterCorrection::execute(input, kernel, output, scratch);}
