///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageGrayscaleReconstruction.h

#pragma once


namespace rg
{
	/// @ingroup IPClass
	/// @brief	Morphological grayscale reconstruction by dilation.
	/// 		marker <= mask 를 전제로, marker 로부터 mask 아래에서 측지 팽창(geodesic dilation)을
	/// 		수렴할 때까지 반복한다: cur = min( maxOverNeighborhood(cur), mask ). marker 가 mask 보다
	/// 		큰 경우 첫 반복에서 mask 로 클램프된다. host/GPU 동일한 Jacobi 반복이라 스냅샷이 비트 단위로
	/// 		일치한다. h-maxima / extended maxima 등 marker 추출의 기반 프리미티브다.
	/// 		Inplace 연산을 지원하지 않는다(marker/mask/output 은 서로 다른 버퍼여야 한다).

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageReconstructByDilation
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Grayscale reconstruction by dilation of @p marker under @p mask.
		///
		/// @param 	marker		 	The marker image (seed; clamped to mask).
		/// @param 	mask		 	The mask image (upper bound / constraint).
		/// @param 	output		 	The output image (must differ from marker and mask).
		/// @param 	fullyConnected	true: 2D 8-neighbor / 3D 26-neighbor. false: 2D 4-neighbor / 3D 6-neighbor.
		/// @param 	maxIterations	0 selects the image pixel count as the internal iteration backstop.
		///
		/// @note	PixelConnectivityType 는 상위 계층(RigelAnalysis)에만 정의되어 있어 RigelImageProcessing
		///			에서 참조할 수 없으므로 bool 로 연결성을 받는다. 상위 파이프라인에서 EightConnected 를
		///			true 로 매핑한다.

		static void execute(rg::Image<T, Dim>* marker, rg::Image<T, Dim>* mask, rg::Image<T, Dim>* output, bool fullyConnected, uint maxIterations = 0);
	};
}


template <typename T, uint Dim>
void rgImageReconstructByDilation(rg::Image<T, Dim>* marker, rg::Image<T, Dim>* mask, rg::Image<T, Dim>* output, bool fullyConnected = true, uint maxIterations = 0)
{
	rg::ImageReconstructByDilation<T, Dim>::execute(marker, mask, output, fullyConnected, maxIterations);
}


template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageReconstructByDilation(rg::Image<T, Dim>* marker, rg::Image<T, Dim>* mask, bool fullyConnected = true, uint maxIterations = 0)
{
	typename rg::Image<T, Dim>::Pointer output = rg::Image<T, Dim>::New(mask->getMemType(), mask->getImageInfo(), mask->getDeviceID());
	rg::ImageReconstructByDilation<T, Dim>::execute(marker, mask, output.get(), fullyConnected, maxIterations);
	return output;
}
