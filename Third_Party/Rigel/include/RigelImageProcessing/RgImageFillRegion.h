#ifndef __RIGEL_IMAGE_FILL_REGION__
#define __RIGEL_IMAGE_FILL_REGION__

namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageFillRegion
	{
	public:
		static void execute(rg::Image<T, Dim>* input, rg::ImageInfo<Dim>* regionInfo, T val, Stream* s = nullptr);
	};
}


template <typename T, uint Dim>
inline void rgImageFillRegion(rg::Image<T, Dim>* input, rg::ImageInfo<Dim>* regionInfo, T val, rg::Stream* s = nullptr)
{
	rg::ImageFillRegion<T, Dim>::execute(input, regionInfo, val, s);
}

#endif