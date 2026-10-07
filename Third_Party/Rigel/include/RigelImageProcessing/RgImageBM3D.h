///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageBM3D.h

#pragma once

#include <vector>


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	상관(색) 잡음을 기술하는 BM3D 잡음 프로파일.
	///
	///			백색 잡음은 표준편차 하나로 충분하지만, 검출기 보정을 거친 실촬영 영상의 잡음은
	///			이웃 화소끼리 상관이 있어 주파수마다 세기가 다르다. 그런 영상에 스칼라 sigma 를 쓰면
	///			저주파 잡음은 남고 고주파 디테일만 깎인다.
	///
	///			@li @c sigmaDct 는 8x8 정규직교 DCT-II 계수별 잡음 표준편차다. 인덱스는 @c u*8+v 로,
	///				@c u 가 세로(행) 주파수, @c v 가 가로(열) 주파수다.
	///			@li @c psd 는 64x64 잡음 파워 스펙트럼(DC 가 (0,0) 에 오는 wrap 배치, 평균 1 로 정규화)이거나
	///				비어 있다. 비어 있으면 블록 매칭을 원 영상에서 그대로 한다.
	///			@li @c valid 가 거짓이면 추정이 실패한 것이므로 호출자가 스칼라 sigma 로 되돌려야 한다.

	struct BM3DNoiseProfile
	{
		float sigmaDct[64] = {};      ///< 8x8 DCT 계수별 잡음 표준편차. 인덱스 u*8+v.
		std::vector<float> psd;       ///< 64x64 잡음 파워 스펙트럼(4096개) 또는 비움.
		float sigmaEquivalent = 0.0f; ///< 등가 스칼라 sigma = sqrt(mean sigmaDct^2).
		int   blockCount = 0;         ///< 추정에 쓰인 평탄 블록 수.
		bool  valid = false;          ///< 추정이 성립했는가.
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	BM3D 잡음 제거 필터의 파라미터.
	///
	///			모든 기본값은 표준 BM3D 설정(Lebrun 2012)의 sigma <= 40 영역을 따른다.
	///			@li @c sigma 는 입력 픽셀 단위로 준다. 0 이하이면 필터는 no-op(passthrough)이 된다.
	///			@li 잡음이 공간적으로 상관된 영상(CT 재구성 슬라이스 등)에서는 @c useNoiseProfile 을 켜고
	///				@c noiseProfile 을 실어 준다. 기본값은 꺼짐이라 스칼라 @c sigma 경로가 그대로 동작한다.
	///				프로파일은 rgEstimateBM3DNoiseProfile() 로 추정하고 rgApplyBM3DNoiseProfile() 로 싣는다.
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

		///-------------------------------------------------------------------------------------------------
		/// @brief	true 이면 @c sigma 대신 @c noiseProfile 의 계수별 잡음 표준편차를 쓴다.
		///
		///			@c blockSize 가 8 이어야 하고(그 외에는 InvalidArgument), 프로파일의 평균 분산이
		///			0 이하이면 필터는 no-op(passthrough)이 된다.
		bool useNoiseProfile = false;

		/// @brief	상관 잡음 프로파일. @c useNoiseProfile 이 true 일 때만 읽는다.
		BM3DNoiseProfile noiseProfile;

		///-------------------------------------------------------------------------------------------------
		/// @brief	프로파일 세기 배율. 추정한 잡음이 과소/과대일 때 여기 한 곳에서 조절한다.
		///
		///			@c sigmaDct 전체에 곱해진다. 1 보다 크면 더 세게 지운다.
		float noiseScale = 1.0f;

		///-------------------------------------------------------------------------------------------------
		/// @brief	잡음이 지나치게 약한 주파수에서의 증폭 상한.
		///
		///			계수별 분산에 바닥값 @c meanVariance/(whiteningMaxGain^2) 을 강제해, 거의 0 인 계수가
		///			Wiener 이득을 무한대로 밀어 올리는 것을 막는다.
		///			같은 값이 **백색화 필터의 psd 바닥(1/whiteningMaxGain^2)에도 쓰인다** - 잡음이 거의 없는
		///			주파수에서 매칭용 사본이 무한정 증폭되지 않게 하는 상한이다.
		float whiteningMaxGain = 30.0f;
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
	///			잡음이 백색이 아니면(이웃 화소끼리 상관) 스칼라 @c sigma 로는 저주파 잡음을 지우지 못한다.
	///			그 경우 rg::BM3DParam::useNoiseProfile 을 켜면 8x8 DCT 계수별 잡음 크기로 임계·Wiener 를
	///			적용하고, 프로파일에 @c psd 가 있으면 블록 매칭을 잡음 백색화 사본에서 수행한다.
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

		///-------------------------------------------------------------------------------------------------
		/// @brief	영상의 평탄한 영역에서 상관 잡음 프로파일을 추정한다.
		///
		///			@c blockSize 크기 블록을 @c blockSize/2 간격으로 겹쳐 훑되 가장자리 한 블록은 제외하고,
		///			포화·바닥에 닿은 블록을 버린 뒤 각 블록에서 2차 다항식 추세를 뺀 잔차의 표준편차를 잰다.
		///			그 중 **표준편차가 최소값의 2배를 넘는 블록은 구조(에지·줄무늬·질감)를 품은 것으로 보고
		///			먼저 버린다.** 남은 블록에서 표준편차가 낮은 @c flatFraction 만큼(최소 8개)을 평탄 영역으로
		///			보고, 그 잔차에서 8x8 DCT 계수별 표준편차와 파워 스펙트럼을 구한다.
		///			2배 문턱을 통과한 블록이 8개에 못 미치면 추정을 포기한다(@c valid 가 거짓).
		///
		///			같은 입력에 대해 항상 같은 결과를 돌려준다. GPU 영상이면 host 사본에서 계산한다.
		///			@c psd 는 @c blockSize 가 64 일 때만 채운다(64x64 규약).
		///
		/// @param	input		 	입력 영상.
		/// @param	blockSize	 	평탄도 판정에 쓰는 블록 한 변의 길이.
		/// 						**16 이상이면서 8 의 배수**여야 한다(8x8 부블록 DCT 를 전제한다).
		/// 						그 외에는 InvalidArgument 다. @c psd 는 **64 일 때만** 채운다(64x64 규약).
		/// @param	flatFraction 	평탄 블록으로 채택할 비율. **0 초과 1 이하**여야 하며 그 외에는 InvalidArgument 다.
		///
		/// @return	추정한 프로파일. 평탄 블록이 8개에 못 미치면 @c valid 가 거짓이다.

		static BM3DNoiseProfile estimateNoiseProfile(Image<T, Dim>* input, int blockSize = 64, float flatFraction = 0.10f);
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


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	영상에서 BM3D 상관 잡음 프로파일을 추정한다.
///
/// @tparam	T  	제네릭 타입.
/// @tparam	Dim	영상의 차원(2만 지원).
/// @param 	inputImage  	입력 영상.
/// @param 	blockSize   	평탄도 판정에 쓰는 블록 한 변의 길이. 16 이상이면서 8 의 배수여야 한다.
/// 						@c psd 는 64 일 때만 채워진다. 그 외 값은 InvalidArgument 다.
/// @param 	flatFraction	평탄 블록으로 채택할 비율. 0 초과 1 이하여야 하며 그 외는 InvalidArgument 다.
///
/// @return	추정한 잡음 프로파일. 평탄 블록이 모자라면 @c valid 가 거짓이다.
///
/// @sa ImageBM3D::estimateNoiseProfile

template <typename T, uint Dim>
rg::BM3DNoiseProfile rgEstimateBM3DNoiseProfile(rg::Image<T, Dim>* inputImage, int blockSize = 64, float flatFraction = 0.10f)
{
	return rg::ImageBM3D<T, Dim>::estimateNoiseProfile(inputImage, blockSize, flatFraction);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	추정한 잡음 프로파일을 BM3D 파라미터에 실어 프로파일 경로를 켠다.
///
///			**@c profile.valid 를 보지 않는다.** 추정 실패를 폴백으로 처리할지는 호출자가 정한다 -
///			valid 가 거짓인 프로파일을 그대로 실으면 대개 평균 분산이 0 이라 필터가 no-op 이 된다.
///
/// @param [in,out]	param	  	고칠 BM3D 파라미터.
/// @param 		   	profile   	실을 잡음 프로파일.
/// @param 		   	noiseScale	프로파일 세기 배율.
///
/// @sa BM3DParam::useNoiseProfile

inline void rgApplyBM3DNoiseProfile(rg::BM3DParam& param, const rg::BM3DNoiseProfile& profile, float noiseScale = 1.0f)
{
	param.useNoiseProfile = true;
	param.noiseProfile = profile;
	param.noiseScale = noiseScale;
}
