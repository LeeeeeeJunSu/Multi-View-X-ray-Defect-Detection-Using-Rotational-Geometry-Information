#pragma once
#include "RigelImageProcessing/RgImageTileContainer.h"

namespace rg
{
	template<typename T>
	class RIGELIMAGEPROCESSING_API ImageTiling
	{
	public:
		static void execute(rg::Image<T, 1>* input, const RgSize1u& tile_size, typename rg::ImageTileContainer<T, 1>::Pointer output);
		static void execute(rg::Image<T, 2>* input, const RgSize2u& tile_size, typename rg::ImageTileContainer<T, 2>::Pointer output);
		static void execute(rg::Image<T, 3>* input, const RgSize3u& tile_size, typename rg::ImageTileContainer<T, 3>::Pointer output);
	};
}

template<typename T, uint Dim>
typename void rgImageTiling(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& tile_size, typename rg::ImageTileContainer<T, Dim>::Pointer output)
{
	rg::ImageTiling<T>::execute(input, tile_size, output);
}

template<typename T, uint Dim>
typename rg::ImageTileContainer<T, Dim>::Pointer rgImageTiling(rg::Image<T, Dim>* input, const rg::Size<uint, Dim>& tile_size)
{
	auto output = rg::ImageTileContainer<T, Dim>::New();
	rg::ImageTiling<T>::execute(input, tile_size, output);
	return output;
}
