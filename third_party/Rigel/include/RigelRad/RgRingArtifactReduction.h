#pragma once


namespace rg
{
	namespace rad
	{
		// Sinogram 단 ring artifact 저감 방식
		//  - MeanCurveNormalization : mean curve 정규화 (기존 방식, full stripe 대응)
		//  - SortingBased           : 열별 정렬 → 행 방향 median → 역정렬 (partial stripe 대응)
		//  - VoAlgorithm5           : 전 열 gain 정규화 후 검출 열 선택 보정
		enum class RarMethod
		{
			MeanCurveNormalization = 0,
			SortingBased = 1,
			VoAlgorithm5 = 2,
		};

		struct RIGELRAD_API RarParameter
		{
			RarParameter() {
				filterStrength = 0.1f;;
				maximumProjVal = 65535;
				CorrectUnreponsivePixel = true;
			}

			RarParameter(float fs, ushort mpv = 65535, bool cup = true)
				: filterStrength(fs)
				, maximumProjVal(mpv)
				, CorrectUnreponsivePixel(cup){	}

			float filterStrength;	// 0 ~ 1.0f
			ushort maximumProjVal;	// Maximum Projection Value
			bool CorrectUnreponsivePixel;

			RarMethod method = RarMethod::MeanCurveNormalization;
			uint sortMedianWindow = 31;	// SortingBased/VoAlgorithm5. 홀수, 3 ~ 63

			// SortingBased/VoAlgorithm5 결함 열 검출 SNR 임계 (정렬-선형 피팅 기반 robust 검출).
			// 검출된 결함 열에만 보정을 적용해 정상 열의 구조 훼손을 막는다.
			// 0 이면 검출 없이 모든 열에 적용한다(구 동작).
			float sortDefectSnr = 3.0f;
		};

		class RingArtifactReductionScratchBuffer;
		using RingArtifactReductionScratchBufferPtr = std::shared_ptr<RingArtifactReductionScratchBuffer>;

		class RIGELRAD_API RingArtifactReduction
		{
		public:
			static RingArtifactReductionScratchBufferPtr createScratchBuffer(Image<ushort, 2>* sinogram);
			static void execute(Image<ushort, 2>* sinogram, const RarParameter& param, Image<ushort, 2>* correctedSinogram, RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr, Stream* s = nullptr);
			static void execute(Image<ushort, 3>* imageStack, const RarParameter& param, Image<ushort, 3>* correctedImageStack, RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr, Stream* s = nullptr);
		};




		// MeanCurveNormalization 분석 결과를 투영 프레임 좌표(W x H)의 2D 맵으로 담는다.
		// 스택 분석과 프레임 적용을 분리하기 위한 자료구조이며, 두 맵 모두 검출기 행(y)마다
		// 독립적인 1D 결과를 담는다.
		struct RingArtifactCorrectionMap
		{
			Image<uint, 2>::Pointer DefectMask;  ///< 불량 검출기 열 표시(0/1). 크기 (W, H).
			Image<float, 2>::Pointer Ratio;      ///< 검출기 열별 보정 배율. 크기 (W, H).
			bool Identity = false;               ///< 보정이 항등이면 true. 적용을 생략해도 결과가 같다.
		};

		using RingArtifactCorrectionMapPtr = std::shared_ptr<RingArtifactCorrectionMap>;

		/// MeanCurveNormalization 을 "스택 분석 → 2D 맵 → 프레임별 적용" 으로 분해한다.
		/// 분석 단계는 RingArtifactReduction::execute 와 같은 프리미티브·인자·순서를 사용하고,
		/// 적용 단계는 불량열 보간과 배율 곱을 한 번에 수행한다.
		///
		/// @note 분석 입력을 어디에 두느냐가 결과를 가른다. build 는 스택이 있는 메모리 공간에서
		/// 비연속 행 뷰로 분석해 execute(3D) 와 맞추고, buildWithStagedAnalysis 는 행 sinogram 을
		/// 연속 GPU 버퍼로 옮겨 RingArtifactReductionFilter 와 맞춘다. 두 함수의 결과는 서로 다를 수
		/// 있으므로 비교 대상에 맞는 쪽을 골라야 한다.
		class RIGELRAD_API RingArtifactCorrectionMapBuilder
		{
		public:
			/// 투영 스택(W, H, V)에 대응하는 프레임 좌표 맵 버퍼를 만든다.
			static RingArtifactCorrectionMapPtr createMap(Image<ushort, 3>* imageStack);

			/// 스택 전체를 검출기 행 sinogram 단위로 분석해 맵을 채운다.
			/// 분석은 스택이 있는 메모리 공간에서 비연속 행 뷰로 수행하며, 결과는
			/// RingArtifactReduction::execute(3D) 와 비트 단위로 같다(host 기준 검증됨).
			/// @note 참조 구현이자 테스트용이다. Tool/ToolGroup 실행 경로는
			/// buildWithStagedAnalysis 를 쓴다.
			/// @param param method 는 MeanCurveNormalization 이어야 한다.
			static void build(Image<ushort, 3>* imageStack, const RarParameter& param,
				RingArtifactCorrectionMapPtr map,
				RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr, Stream* s = nullptr);

			/// 각 검출기 행 sinogram 을 지정한 GPU 디바이스의 연속 버퍼로 스테이징한 뒤 분석한다.
			/// RingArtifactReductionFilter 와 같은 입력 레이아웃·같은 GPU 프리미티브를 쓰므로
			/// 결과가 Filter 경로와 일치한다. 맵은 스택과 같은 메모리 공간에 남는다.
			/// @param analysisDeviceID 분석을 수행할 GPU 디바이스 ID.
			static void buildWithStagedAnalysis(Image<ushort, 3>* imageStack, const RarParameter& param,
				RingArtifactCorrectionMapPtr map, int analysisDeviceID, Stream* s = nullptr);

			/// 프레임 한 장에 맵을 적용한다. 불량열 보간이 원본 픽셀을 읽어야 하므로
			/// in-place(frame == correctedFrame) 실행은 지원하지 않는다.
			static void apply(Image<ushort, 2>* frame, RingArtifactCorrectionMapPtr map,
				Image<ushort, 2>* correctedFrame, Stream* s = nullptr);
		};
	}
}




template <uint Dim>
void rgRingArtifactReduction(rg::Image<ushort, Dim>* sinogram, float filterStrength, rg::Image<ushort, Dim>* correctedImage, rg::rad::RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr, rg::Stream* s = nullptr)
{
	rg::rad::RingArtifactReduction::execute(sinogram, rg::rad::RarParameter(filterStrength), correctedImage, scratchBuffer, s);
}

template <uint Dim>
typename rg::Image<ushort, Dim>::Pointer rgRingArtifactReduction(rg::Image<ushort, Dim>* sinogram, float filterStrength, rg::rad::RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr)
{
	auto correctedImage = sinogram->copy(RgCopyNoPixels);
	rg::rad::RingArtifactReduction::execute(sinogram, rg::rad::RarParameter(filterStrength), correctedImage.get(), scratchBuffer);
	return correctedImage;
}




template <uint Dim>
void rgRingArtifactReduction(rg::Image<ushort, Dim>* sinogram, const rg::rad::RarParameter& param, rg::Image<ushort, Dim>* correctedImage, rg::rad::RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr, rg::Stream* s = nullptr)
{
	rg::rad::RingArtifactReduction::execute(sinogram, param, correctedImage, scratchBuffer, s);
}

template <uint Dim>
typename rg::Image<ushort, Dim>::Pointer rgRingArtifactReduction(rg::Image<ushort, Dim>* sinogram, const rg::rad::RarParameter& param, rg::rad::RingArtifactReductionScratchBufferPtr scratchBuffer = nullptr)
{
	auto correctedImage = sinogram->copy(RgCopyNoPixels);
	rg::rad::RingArtifactReduction::execute(sinogram, param, correctedImage.get(), scratchBuffer);
	return correctedImage;
}



RIGELRAD_API void rgRemoveRingArtifactDueToReferenceImages(rg::Image<ushort, 2>* airraw, rg::Image<ushort, 2>* offset, int iteration);


