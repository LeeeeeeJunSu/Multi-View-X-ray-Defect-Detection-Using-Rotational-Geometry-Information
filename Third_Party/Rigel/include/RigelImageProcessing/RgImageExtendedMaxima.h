///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageExtendedMaxima.h

#pragma once


namespace rg
{
	/// @ingroup IPClass
	/// @brief	Extended-maxima transform (H-maxima 기반 regional maxima 추출).
	/// 		깊이 @p hDepth 미만의 얕은(잡음성) 극대는 제거하고, prominence >= hDepth 인 극대 영역만
	/// 		1 로 마킹한 이진 마스크를 만든다. grayscale reconstruction 으로 정확히 계산하므로
	/// 		box-max 방식과 달리 하나의 봉우리를 과분할하지 않는다. DT-watershed 의 마커 시드로 사용한다.
	/// 		float 입력 전용(input - hDepth 가 unsigned 에서 언더플로우하므로).

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageExtendedMaxima
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Extended-maxima of @p input at depth @p hDepth into a binary mask.
		///
		/// @param 	input		 	The input image (float).
		/// @param 	hDepth		 	Prominence threshold. Peaks shallower than hDepth are suppressed.
		/// @param 	fullyConnected	true: 2D 8-neighbor / 3D 26-neighbor. false: 2D 4-neighbor / 3D 6-neighbor.
		/// @param 	outMask		 	The output binary mask (unsigned char; 1 at maxima regions, 0 elsewhere).
		///
		/// @note	연결성은 bool 로 받는다(PixelConnectivityType 은 상위 계층 전용). 상위 파이프라인에서
		///			EightConnected 를 true 로 매핑한다.

		static void execute(rg::Image<T, Dim>* input, T hDepth, bool fullyConnected, rg::Image<unsigned char, Dim>* outMask);
	};
}


template <typename T, uint Dim>
void rgImageExtendedMaxima(rg::Image<T, Dim>* input, T hDepth, bool fullyConnected, rg::Image<unsigned char, Dim>* outMask)
{
	rg::ImageExtendedMaxima<T, Dim>::execute(input, hDepth, fullyConnected, outMask);
}


template <typename T, uint Dim>
typename rg::Image<unsigned char, Dim>::Pointer rgImageExtendedMaxima(rg::Image<T, Dim>* input, T hDepth, bool fullyConnected = true)
{
	typename rg::Image<unsigned char, Dim>::Pointer outMask = rg::Image<unsigned char, Dim>::New(input->getMemType(), input->getImageInfo(), input->getDeviceID());
	rg::ImageExtendedMaxima<T, Dim>::execute(input, hDepth, fullyConnected, outMask.get());
	return outMask;
}
