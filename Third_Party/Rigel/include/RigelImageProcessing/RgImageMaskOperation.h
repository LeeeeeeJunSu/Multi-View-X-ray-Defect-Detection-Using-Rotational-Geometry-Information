///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageMaskOperation.h

#pragma once

namespace rg
{
	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageMaskOperation
	{
	public:
		static void executeAnd(Image<uchar, Dim>* a, Image<uchar, Dim>* b, Image<uchar, Dim>* output);
		static void executeOr(Image<uchar, Dim>* a, Image<uchar, Dim>* b, Image<uchar, Dim>* output);
		static void executeNot(Image<uchar, Dim>* input, Image<uchar, Dim>* output);
		static void executeSubtract(Image<uchar, Dim>* a, Image<uchar, Dim>* b, Image<uchar, Dim>* output);
	};
}
