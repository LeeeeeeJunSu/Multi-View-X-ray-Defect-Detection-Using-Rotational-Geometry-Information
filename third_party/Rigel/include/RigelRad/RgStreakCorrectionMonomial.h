#pragma once
#include "RigelCore/RgBasicDefs.h"
#include "RigelCore/RgImage.h"

namespace rg
{
	class Stream;

	namespace rad
	{
		struct RIGELRAD_API StreakCorrectionMonomialTerm
		{
			uint QPower;
			uint QHatPower;
		};

		template <typename T, uint Dim>
		class RIGELRAD_API StreakCorrectionMonomial
		{
		public:
			static void compute(rg::Image<T, Dim>* q, rg::Image<T, Dim>* qHat, const StreakCorrectionMonomialTerm& term, rg::Image<T, Dim>* output, rg::Stream* s = nullptr);
			static void accumulate(rg::Image<T, Dim>* q, rg::Image<T, Dim>* qHat, const StreakCorrectionMonomialTerm& term, float coefficient, rg::Image<T, Dim>* output, rg::Stream* s = nullptr);
		};
	}
}

template <typename T, uint Dim>
inline void rgStreakCorrectionMonomialCompute(rg::Image<T, Dim>* q, rg::Image<T, Dim>* qHat, const rg::rad::StreakCorrectionMonomialTerm& term, rg::Image<T, Dim>* output, rg::Stream* s = nullptr)
{
	rg::rad::StreakCorrectionMonomial<T, Dim>::compute(q, qHat, term, output, s);
}

template <typename T, uint Dim>
inline void rgStreakCorrectionMonomialAccumulate(rg::Image<T, Dim>* q, rg::Image<T, Dim>* qHat, const rg::rad::StreakCorrectionMonomialTerm& term, float coefficient, rg::Image<T, Dim>* output, rg::Stream* s = nullptr)
{
	rg::rad::StreakCorrectionMonomial<T, Dim>::accumulate(q, qHat, term, coefficient, output, s);
}
