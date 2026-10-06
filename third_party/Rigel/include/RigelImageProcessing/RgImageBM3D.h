///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBM3D.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	BM3D 잡음 제거 필터의 파라미터.
	///
	///			모든 기본값은 표준 BM3D 설정(Lebrun 2012)의 sigma <= 40 영역을 따른다.
	///			@li @c sigma 는 입력 픽셀 단위로 준다. 0 이하이면 필터는 no-op(passthrough)이 된다.
	///			@li @c maxGroup 은 Wiener 단계(step 2)에서 품질 향상을 위해 내부적으로 확대된다.

	struct BM3DParam
	{
		float sigma         = 0.0f;   ///< 잡음 표준편차(입력 픽셀 단위). 0 이하이면 no-op.
		int   blockSize     = 8;      ///< 블록 한 변의 길이(4 또는 8 권장).
		int   searchRadius  = 19;     ///< 탐색창 반경(창 크기 = 2*r + 1).
		int   stepSize      = 5;      ///< reference 블록 격자 간격. 3 대비 거의 무손실(~0.04dB)로 ~2.8x 가속.
		int   maxGroup      = 16;     ///< 3D 그룹당 최대 블록 수(step 1). step 2는 2배 사용.
		float hardThreshold = 2.7f;   ///< Hard-threshold 계수 lambda(step 1).
		bool  twoStep       = true;   ///< false이면 hard-threshold 단계만 수행(고속, 저품질).
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	BM3D(Block-Matching and 3D filtering) 잡음 제거 이미지 필터.
	///
	///			BM3D는 서로 유사한 2D 블록들을 3D 스택으로 그룹화한 뒤, 희소 변환 도메인에서 함께 필터링한다.
	///			2단계로 동작한다:
	///
	///			@li **Step 1 (Hard-thresholding)** : 유사 블록을 그룹화하고 3D 변환(블록별 2D DCT + 그룹 축 1D DCT)을
	///				적용한 뒤 계수를 hard-threshold하고, 역변환한 블록들을 가중치와 함께 누적해 "basic estimate"를 만든다.
	///			@li **Step 2 (Wiener)** : basic estimate 위에서 다시 그룹화하고, basic estimate를 오라클 스펙트럼으로 쓰는
	///				경험적 Wiener 필터를 적용해 결과를 정밀화한다.
	///
	///			**장점:** 최고 수준의 잡음 제거 성능과 강한 디테일 보존.
	///
	///			**단점:** 연산량이 크고(데이터 의존적 그룹화 + 겹침 누적), @c sigma 추정값에 민감하다.
	///
	///			2D grayscale 영상만 지원한다.
	///
	/// @tparam	T  	입력/출력 영상의 제네릭 타입.
	/// @tparam	Dim	영상의 차원(2만 지원).

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageBM3D
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	BM3D 잡음 제거를 실행한다.
		///
		/// @param  input 	입력 영상.
		/// @param 	param 	BM3D 파라미터.
		/// @param  output	출력 영상(입력과 달라야 한다).
		/// @param  s	  	(선택) CUDA 스트림.

		static void execute(Image<T, Dim>* input, const BM3DParam& param, Image<T, Dim>* output, Stream* s = nullptr);
	};
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	BM3D(Block-Matching and 3D filtering) 잡음 제거 필터.
///
/// @tparam	T  	제네릭 타입.
/// @tparam	Dim	영상의 차원(2만 지원).
/// @param 	inputImage 	입력 영상.
/// @param 	param	   	BM3D 파라미터.
/// @param 	outputImage	출력 영상.
/// @param 	s		   	(선택) CUDA 스트림.
///
/// @sa ImageBM3D

template <typename T, uint Dim>
void rgImageBM3D(rg::Image<T, Dim>* inputImage, const rg::BM3DParam& param, rg::Image<T, Dim>* outputImage, rg::Stream* s = nullptr)
{
	rg::ImageBM3D<T, Dim>::execute(inputImage, param, outputImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	BM3D 잡음 제거 필터(sigma만 받는 편의 오버로드, 나머지는 기본 파라미터).
///
/// @tparam	T  	제네릭 타입.
/// @tparam	Dim	영상의 차원(2만 지원).
/// @param 	inputImage 	입력 영상.
/// @param 	sigma	   	잡음 표준편차(입력 픽셀 단위).
/// @param 	outputImage	출력 영상.
/// @param 	s		   	(선택) CUDA 스트림.
///
/// @sa ImageBM3D

template <typename T, uint Dim>
void rgImageBM3D(rg::Image<T, Dim>* inputImage, float sigma, rg::Image<T, Dim>* outputImage, rg::Stream* s = nullptr)
{
	rg::BM3DParam param;
	param.sigma = sigma;
	rg::ImageBM3D<T, Dim>::execute(inputImage, param, outputImage, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	BM3D 잡음 제거 필터. 새로 할당한 출력 영상을 반환한다.
///
/// @tparam	T  	제네릭 타입.
/// @tparam	Dim	영상의 차원(2만 지원).
/// @param 	inputImage 	입력 영상.
/// @param 	param	   	BM3D 파라미터.
/// @param 	s		   	(선택) CUDA 스트림.
///
/// @return	출력 영상의 rg::Image&lt;T,Dim&gt; 포인터.
///
/// @sa ImageBM3D

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer
rgImageBM3D(rg::Image<T, Dim>* inputImage, const rg::BM3DParam& param, rg::Stream* s = nullptr)
{
	typename rg::Image<T, Dim>::Pointer output = inputImage->copy(RgCopyNoPixels);
	rg::ImageBM3D<T, Dim>::execute(inputImage, param, output.get(), s);
	return output;
}
