#pragma once
#include "RgContour.h"



namespace rg
{
	template <typename T>
	class RIGELANALYSIS_API DrawContours
	{
	public:
		static void execute(rg::Image<T, 2>* target_image, const std::vector<ContourPtr>& contour_list, T boundaryColor, bool includeHoles, T holeColor);
	};
}

template <typename T>
void rgDrawContours(rg::Image<T, 2>* target_image, const std::vector<rg::ContourPtr>& contour_list, T boundaryColor, T holeColor)
{
	rg::DrawContours<T>::execute(target_image, contour_list, boundaryColor, true, holeColor);
}

template <typename T>
void rgDrawContours(rg::Image<T, 2>* target_image, const std::vector<rg::ContourPtr>& contour_list, T boundaryColor)
{
	rg::DrawContours<T>::execute(target_image, contour_list, boundaryColor, false, boundaryColor);
}