#pragma once


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ImageReplaceMetalParts
		{
		public:
			static void execute(rg::Image<T, 2>* input, rg::Image<T, 2>* metal, int blendingRadius, rg::Stream* s);

			static void execute(rg::Image<T, 2>* input, rg::Image<T, 2>* metal, float highThreshold, float lowThreshold, rg::Stream* s);
		};

	}
}

template <typename T>
void rgImageReplaceMetalParts(rg::Image<T, 2>* input, rg::Image<T, 2>* metal, int blendingRadius = 0, rg::Stream* s = nullptr)
{rg::rad::ImageReplaceMetalParts<T>::execute(input, metal, blendingRadius, s);}


template <typename T>
void rgImageReplaceMetalParts(rg::Image<T, 2>* input, rg::Image<T, 2>* metal, float highThreshold, float lowThreshold, rg::Stream* s = nullptr)
{
	rg::rad::ImageReplaceMetalParts<T>::execute(input, metal, highThreshold, lowThreshold, s);
}