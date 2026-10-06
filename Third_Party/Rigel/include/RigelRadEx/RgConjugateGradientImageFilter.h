///-------------------------------------------------------------------------------------------------
/// @file	RigelRadEx\RgConjugateGradientImageFilter.h
///
/// @deprecated 이 헤더는 하위호환용 별칭이다. 구현은 RigelImageProcessing 으로 승격되었다(#374).
///             신규 코드는 rg::ConjugateGradientImageFilter / rg::ConjugateGradientMatrixA
///             (RigelImageProcessing/RgImageConjugateGradient.h) 를 직접 사용한다.

#pragma once

#include "RigelImageProcessing/RgImageConjugateGradient.h"



namespace rg
{
	namespace rad
	{
		/// @deprecated rg::ConjugateGradientMatrixA 로 이동했다. 이 별칭은 하위호환용이다(#374).
		template <typename T, uint Dim>
		using ConjugateGradientMatrixA = rg::ConjugateGradientMatrixA<T, Dim>;

		/// @deprecated rg::ConjugateGradientImageFilter 로 이동했다. 이 별칭은 하위호환용이다(#374).
		template <typename T, uint Dim>
		using ConjugateGradientImageFilter = rg::ConjugateGradientImageFilter<T, Dim>;
	}
}
