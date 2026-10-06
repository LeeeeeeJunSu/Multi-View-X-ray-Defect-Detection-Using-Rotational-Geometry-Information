#pragma once




namespace rg
{
	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageNormalizedCrossCorrelation
	{
	public:
		static float execute(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream*s = nullptr);
	};



	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageMutualInformation
	{
	public:
		static float execute(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr);
		static float execute(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, float minVal1, float maxVal1, float minVal2, float maxVal2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr);
	};



	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageGradientInformation
	{
	public:
		static float execute(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr);
	};
}





namespace rg
{
	template <typename T, uint Dim>
	inline float ncc(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr)
	{
		return ImageNormalizedCrossCorrelation<T, Dim>::execute(img1, img2, mask, s);
	}

	template <typename T, uint Dim>
	inline float mutualInformation(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr)
	{
		return ImageMutualInformation<T, Dim>::execute(img1, img2, mask, s);
	}


	template <typename T, uint Dim>
	inline float gradientInformation(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask = nullptr, Stream* s = nullptr)
	{
		return ImageGradientInformation<T, Dim>::execute(img1, img2, mask, s);
	}
}