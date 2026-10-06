#pragma once
#include "RigelCore/RgRotatedBox.hpp"

namespace rg
{
	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageEllipseBand
	{
	public:
		static void execute(
			Image<T, 2>* output,
			const rg::RotatedBox& ellipse,
			float bandHalfWidth,
			T insideValue,
			T outsideValue = T());
	};
}

template <typename T>
inline void rgImageEllipseBand(
	rg::Image<T, 2>* output,
	const rg::RotatedBox& ellipse,
	float bandHalfWidth,
	T insideValue,
	T outsideValue = T())
{
	rg::ImageEllipseBand<T>::execute(output, ellipse, bandHalfWidth, insideValue, outsideValue);
}
