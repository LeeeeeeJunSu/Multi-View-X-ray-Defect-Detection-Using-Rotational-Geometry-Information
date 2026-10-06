#pragma once
#include "RigelRad/RgPreview.h"
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRadEx/RgMdBHC.h"
#include "RigelRadEx/RgFDKParameter.h"
#include "RigelRadEx/RgHelicalFBP.h"   // HelicalFBPParameter
#include "RigelCore/RgComputationDevices.h"


namespace rg
{
	namespace rad
	{
		namespace bhc
		{
		rgPointerDeclaration(MdBHCPreviewParameter);

		// Preview(추정) 설정 — PreviewMdBHC 의 입력. 보정 실행 파라미터(MdBHCParameter)와 분리. (보정 실행에는 쓰이지 않음)
		class RIGELRADEX_API MdBHCPreviewParameter
		{
		public:
			using Self = MdBHCPreviewParameter;
			rgNewMacro(Self);
			MdBHCPreviewParameterPtr copy() const;

			float thresholdBase = 0.0f;            // air↔base 경계 (<=0 이면 재구성 볼륨에서 자동 추정)
			float thresholdHighDensity = 0.0f;     // base↔고밀도 경계
			// alpha 스윕 범위 (PreviewMdBHC 구동값)
			float minAlpha = 0.0f;
			float maxAlpha = 1.5f;                 // alpha 스윕 상한(1.0=완전보정, >1=과보정 허용). 클램프 없음.
			float monoReferenceFraction = 0.25f;   // R_mono 기울기 secant 기준(0=원점접선, 클수록 완만)
			float membershipWidthRatio = 0.25f;    // soft membership 연속 가중 전이 반폭(threshold 대비 비율)
			int   histogramBins = 128;             // (ts,tb) 2D histogram bin 수
			int   minBinCount = 20;                // 유효 bin 판정 임계(미만이면 fit 에서 제외)
		};

		// PreviewMdBHC 결과: alpha 스윕 history. 사용자가 인덱스를 선택하면 getParameter(idx)로 적용 파라미터를 얻는다.
		// (사용성 통일 convention: numOfHistory/getImage/getParameter — PreviewEBHCHistory 와 동일.)
		template <typename T>
		class RIGELRADEX_API PreviewMdBHCHistory : public Object
		{
		public:
			using Self = PreviewMdBHCHistory;
			using Pointer = std::shared_ptr<Self>;
			using ImagePtr = typename rg::Image<T, 3>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewMdBHCHistory);

		public:
			virtual ~PreviewMdBHCHistory();

			size_t numOfHistory() const;
			ImagePtr getImage(size_t idx) const;
			float getAlpha(size_t idx) const;
			// 선택 인덱스의 적용 파라미터: 기준 파라미터 복사 + correctionAlpha = alpha[idx].
			MdBHCParameterPtr getParameter(size_t idx) const;

		public:
			void addResult(ImagePtr image, float alpha);
			void setBaseParameter(MdBHCParameterPtr param);

		protected:
			PreviewMdBHCHistory();

		private:
			PreviewMdBHCHistory(const PreviewMdBHCHistory& rhs) = delete;
			PreviewMdBHCHistory& operator=(const PreviewMdBHCHistory& rhs) = delete;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		// CBCT Krumm multi-material BHC 의 alpha(보정강도) preview.
		// projectionStack + previewRoiInfo 만으로 동작한다: preview 슬라이스에 기여하는 최소 검출기 영역(band)과
		// 그 ray 들이 관통하는 최소 볼륨 slab 을 내부에서 자동 산출/재구성(f0)해 segmentation 까지 수행하므로
		// 호출자가 전체 볼륨을 줄 필요가 없다(RgPreviewEBHC 와 동일 방식).
		// alpha 무관 비용(slab 재구성 + segmentation + mask forward projection + eq15 fit + 보정장 C=R_mono-R_poly)을
		// 1회 계산하고, alpha 만 스윕하며 단일 슬라이스를 geometry에 맞는 backend로 재구성한다. 본 보정(MdBHC)과 코어를 공유한다.
		template <typename T>
		class RIGELRADEX_API PreviewMdBHC : public Object
		{
		public:
			using Self = PreviewMdBHC;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewMdBHC);
			rgNewMacro(Self);

		public:
			// execute 후 적합 진단 정보(디버깅/튜닝용).
			struct FitInfo
			{
				float thresholdBase = 0.0f;
				float thresholdHighDensity = 0.0f;
				float baseDensity = 0.0f;
				float highDensity = 0.0f;
				float effectiveBaseMu = 0.0f;   // R_mono 기울기(base)
				float effectiveHighMu = 0.0f;   // R_mono 기울기(고밀도)
				float baselineOffset = 0.0f;
				float fittingRmse = 0.0f;
				size_t sampleCount = 0;
				size_t acceptedRayCount = 0;      // fit 표본 필터(유효성·costMask) 통과 ray 수. costMask 미설정 시 = 유효 ray 총수

				float correctionFieldMin = 0.0f;  // C = R_mono - R_poly (band)
				float correctionFieldMax = 0.0f;
				float correctionFieldMean = 0.0f;
				// eq15 파라미터(a,b,c,d,e) + 히스토그램 범위. 함수 재구성/진단용.
				float a = 0.0f, b = 0.0f, c = 0.0f, d = 0.0f, e = 0.0f;
				float tsMax = 0.0f, tbMax = 0.0f;
			};

			// (ts,tb) point cloud 진단 LUT(모두 n1×n2 격자, ImageJ 비교/scatter 진단용).
			struct PointCloudLut
			{
				rg::Image<float, 2>::Pointer rMeas;  // bin 평균 R_meas (count>0), 그 외 0
				rg::Image<float, 2>::Pointer count;  // bin 누적 개수
				rg::Image<float, 2>::Pointer rPoly;  // eq15 적합 surface (bin center 평가)
				rg::Image<float, 2>::Pointer rMono;  // mono 평면 (bin center 평가)
				int n1 = 0;       // ts bin 수(세로/height)
				int n2 = 0;       // tb bin 수(가로/width)
				float tsMax = 0.0f;
				float tbMax = 0.0f;
			};

		public:
			virtual ~PreviewMdBHC();

		public:
			void setProjectionStack(rg::Image<T, 3>* val);  // R_meas projection stack
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);     // 재구성할 단일 슬라이스 ROI
			void setParameter(MdBHCPreviewParameterPtr val); // Preview(추정) 설정(threshold/histogram/monoReferenceFraction 등)
			void setCostMask(rg::Image<uchar, 3>* val);      // fit 평가 영역 제한(PreviewEBHC 와 동일 규약). preview ROI 와 ImageInfo 일치 필수. nullptr=전체
			void setFdkParameter(const FDKParameter& val);   // 외부에서 재구성 파라미터 주입(LocalScan 등 포함)
			void setHelicalFbpParameter(const HelicalFBPParameter& val); // HelicalGeometry 사용 시 재구성 설정
			void setGpuMemoryBudget(size_t bytes);           // Helical preview GPU 스트리밍 예산(0=자동)
			void setComputationDevices(ComputationDevicesPtr val);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			// alpha 스윕 결과 history. 사용자가 인덱스를 선택해 getParameter(idx)로 적용.
			typename PreviewMdBHCHistory<T>::Pointer execute(Win32Event& stopEvent);

			// execute 후 보존되는 세그멘테이션 볼륨(0/1). 내부 재구성한 최소 slab 영역이다(전체 볼륨 아님).
			// preview 진단/threshold 검증용.
			typename rg::Image<T, 3>::Pointer getBaseVolume() const;
			typename rg::Image<T, 3>::Pointer getHighDensityVolume() const;
			// 내부 재구성한 초기 재구성 slab(f0). 진단용.
			typename rg::Image<T, 3>::Pointer getInitialVolume() const;
			// execute 후 적합 진단 정보.
			const FitInfo& getFitInfo() const;
			// execute 후 point cloud 진단 LUT(R_meas/count/R_poly/R_mono).
			const PointCloudLut& getPointCloudLut() const;

		protected:
			PreviewMdBHC();
			PreviewMdBHC(const PreviewMdBHC& rhs) = delete;
			PreviewMdBHC& operator=(const PreviewMdBHC& rhs) = delete;

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
		}
	}
}
