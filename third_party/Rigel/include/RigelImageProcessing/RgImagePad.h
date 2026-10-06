#pragma once

namespace rg
{
	enum class Placement
	{
		TopLeft,    // 원본의 (0,0)이 타겟의 패딩 영역 안에서 (padLeft, padTop)에 위치
		Center      // 원본의 중심이 타겟 이미지의 중심에 오도록 배치
	};

	enum class PaddingMode
	{
		Zero,           // ABCDE 의 데이터가 있을때, 00000|ABCDE|00000 형태로 패딩
		Constant,       // ABCDE 의 데이터가 있을때, TTTTT|ABCDE|TTTTT 형태로 패딩
		Mirror,         // ABCDE 의 데이터가 있을때, EDCBA|ABCDE|EDCBA 형태로 패딩
		Mirror101,      // ABCDE 의 데이터가 있을때,  EDCB|ABCDE|DCBA 형태로 패딩
		Border,         // ABCDE 의 데이터가 있을때, AAAAA|ABCDE|EEEEE 형태로 패딩
		Wrap            // ABCDE 의 데이터가 있을때, ABCDE|ABCDE|ABCDE 형태로 패딩
	};


	template <typename T>
	class RIGELIMAGEPROCESSING_API ImagePad
	{
	public:
		static void execute(Image<T, 2>* input, Image<T, 2>* output, Placement p, PaddingMode m, T constVal = T());
	};
}

template <typename T>
void rgImagePad(rg::Image<T, 2>* input, rg::Image<T, 2>* output, rg::Placement placement, rg::PaddingMode mode, T constVal =  T())
{
	rg::ImagePad<T>::execute(input, output, placement, mode, constVal);
}