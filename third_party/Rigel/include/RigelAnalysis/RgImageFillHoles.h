#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @brief	pixel > threshold 를 전경으로 보고, 이미지 경계와 연결되지 않은 배경 성분(홀)을
	/// 		fillValue 로 채운다. 전경 픽셀과 경계에 연결된 배경 픽셀은 원본 값을 유지한다.
	/// 		connectivity 는 "전경"의 연결성이며, 내부의 배경 라벨링에는 그 듀얼이 적용된다
	/// 		(전경 4-연결 <-> 배경 8-연결). morphology closing 과 달리 홀 크기 제한이 없고
	/// 		전경 형태를 변경하지 않는다.
	/// 		홀 내부에 다른 전경 성분이 중첩된 경우 그 주변 배경까지 모두 채워져 하나로 병합된다.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image (2 or 3).

	template <typename T, uint Dim>
	class RIGELANALYSIS_API ImageFillHoles
	{
	public:
		// in-place 미지원 (input != output). scratch 는 label 영상 재사용 버퍼 (nullptr 허용).
		static void execute(Image<T, Dim>* input, T threshold, T fillValue, PixelConnectivityType connectivity, Image<T, Dim>* output, ScratchBuffer<uint, Dim>* scratch);
	};
}

// out-parameter 버전 (scratch 에 default 를 두지 않음 — 반환 버전과의 오버로드 모호성 방지)
template <typename T, uint Dim>
void rgImageFillHoles(rg::Image<T, Dim>* input, T threshold, T fillValue, rg::PixelConnectivityType connectivity, rg::Image<T, Dim>* output, rg::ScratchBuffer<uint, Dim>* scratch)
{
	rg::ImageFillHoles<T, Dim>::execute(input, threshold, fillValue, connectivity, output, scratch);
}

// 반환 버전
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageFillHoles(rg::Image<T, Dim>* input, T threshold, T fillValue, rg::PixelConnectivityType connectivity = rg::FourConnected, rg::ScratchBuffer<uint, Dim>* scratch = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = rg::Image<T, Dim>::New(input->MemType, input->Size, input->DeviceID);
	rg::ImageFillHoles<T, Dim>::execute(input, threshold, fillValue, connectivity, output.get(), scratch);
	return output;
}
