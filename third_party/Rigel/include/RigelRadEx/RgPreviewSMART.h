#pragma once
#include "RgPreviewSAR.h"        // SARPreviewHistory, EBHCPreviewParameter, MdBHCPreviewParameterPtr, BhcEngine
#include "RgSMARTParameter.h"    // MarParameter / MarEngine / ArtifactReductionMaterialsPtr
#include "RgHelicalFBP.h"        // HelicalFBPParameter
#include "RigelRad/RgThreeDGeometry.h"




namespace rg
{
	namespace rad
	{
		// PreviewSMART 입력 — SMARTParameter 와 대칭(SARPreviewParameter + Mar).
		// Materials 로 BHC/MAR 엔진을 SMART 와 동일 규칙으로 자동 선택하고,
		// 선택된 BHC 엔진의 Preview 파라미터와 MAR 실행 파라미터를 함께 담는다.
		//  - Mar.Engine: Auto=Role 자동(Metal 없으면 MAR 생략), None=MAR 강제 off,
		//    명시(LIMAR/NMAR/OMAR)인데 Materials 에 Metal 이 없으면 예외.
		struct SMARTPreviewParameter
		{
			ArtifactReductionMaterialsPtr Materials;           // 엔진 자동선택 소스(필수)
			BhcEngine BhcOverride = BhcEngine::Auto;           // Auto 가 아니면 강제
			bhc::EBHCPreviewParameter     Ebhc;                // EBHC 선택 시 사용
			bhc::MdBHCPreviewParameterPtr Mdbhc;               // MdBHC 선택 시 사용
			MarParameter Mar;                                  // MAR 선보정 파라미터(PreviewMAR/SMART 와 공유)
		};

		// PreviewSMART 결과 — SAR 스윕 history(각 후보는 MAR 선보정 데이터에서 추정, metal 재삽입 완료)와
		// MAR on/off 비교용 기준영상을 함께 노출한다.
		//  - getParameter(idx) 는 BhcParameterPtr 로 반환하므로 SMARTParameter.Bhc 에 그대로 주입하고,
		//    getMarParameter() 를 SMARTParameter.Mar 에 주입하면 SMART 실행 파라미터가 완성된다.
		//  - beforeImage(무보정 f0 ROI)/marOnlyImage(MAR 보정+metal 재삽입, BHC 전)는
		//    MAR 이 실제 수행된 경우에만 제공된다. MAR 생략 경로에서는 nullptr(계약).
		//  - metal 재삽입은 SAR history 이미지에 in-place 로 수행되므로 sarHistory() 의
		//    ebhcHistory()/mdbhcHistory() 진단 접근자로 보는 이미지에도 반영되어 있다.
		//    (후보 정렬은 불변 — cost 는 재삽입 전에 계산·저장되고, DiffFromOriginalL1 은
		//     기준영상에도 동일 metal 이 삽입되어 순서가 보존된다)
		template <typename T>
		class RIGELRADEX_API SMARTPreviewHistory : public Object
		{
		public:
			using Self = SMARTPreviewHistory;
			using Pointer = std::shared_ptr<Self>;
			using ImagePtr = typename rg::Image<T, 3>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(SMARTPreviewHistory);

		public:
			virtual ~SMARTPreviewHistory();

			BhcEngine bhcEngine() const;                       // 선택된 BHC 엔진(EBHC/MdBHC)
			MarEngine marEngine() const;                       // 적용된 MAR 엔진(None = MAR 미수행)
			size_t numOfHistory() const;
			ImagePtr getImage(size_t idx) const;
			// 선택 인덱스의 적용 파라미터(SMARTParameter.Bhc 주입용).
			bhc::BhcParameterPtr getParameter(size_t idx) const;
			// 엔진 자동 정렬 view(SARPreviewHistory 위임).
			std::vector<size_t> sortedIndices(rg::Image<uchar, 3>* roiMask = nullptr) const;

			// 적용된 MAR 파라미터(SMARTParameter.Mar 주입용).
			const MarParameter& getMarParameter() const;
			// MAR on/off 비교 기준영상. MAR 미수행(Engine None/Auto+Metal 없음) 경로에서는 nullptr.
			ImagePtr beforeImage() const;                      // 무보정 f0 의 preview ROI
			ImagePtr marOnlyImage() const;                     // MAR 보정 + metal 재삽입(BHC 전)

			// 내부 SAR history 직접 접근(엔진 특화 진단용).
			typename bhc::SARPreviewHistory<T>::Pointer sarHistory() const;

		public:
			// PreviewSMART 전용 주입.
			void setSarHistory(typename bhc::SARPreviewHistory<T>::Pointer val);
			void setMarEngine(MarEngine val);
			void setMarParameter(const MarParameter& val);
			void setBeforeImage(ImagePtr val);
			void setMarOnlyImage(ImagePtr val);

		protected:
			SMARTPreviewHistory();

		private:
			SMARTPreviewHistory(const SMARTPreviewHistory& rhs) = delete;
			SMARTPreviewHistory& operator=(const SMARTPreviewHistory& rhs) = delete;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		// PreviewSMART — SMART 전체 체계(MAR 선보정 -> SAR 스윕 -> metal 재삽입)를 미리보는 facade.
		// Metal 존재 시 MAR 선보정을 수행한 projection 에서 BHC 계수를 스윕해 SMART 본경로
		// (MAR 출력 위에서 BHC 수행)와 추정 조건을 일치시키고, history 각 영상에 metal 을 재삽입해
		// 최종 재구성(metal replace)과 같은 모습으로 보여준다. MAR 은 sweep 없이 on/off 만 제공한다.
		// Metal 이 없거나 MAR off 면 기존 PreviewSAR 와 동일하게 동작한다(순수 위임).
		template <typename T>
		class RIGELRADEX_API PreviewSMART : public Object
		{
		public:
			using Self = PreviewSMART;
			using Pointer = std::shared_ptr<Self>;
			using ResultPtr = typename SMARTPreviewHistory<T>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewSMART);

		public:
			virtual ~PreviewSMART();

			void setProjectionStack(rg::Image<T, 3>* val);     // R_meas projection stack (metal 포함 측정치)
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);     // 재구성할 단일 슬라이스 ROI
			void setParameter(const SMARTPreviewParameter& val);
			void setCostMask(rg::Image<uchar, 3>* val);        // EBHC/MdBHC 공통 — fit/cost 평가 영역 제한(nullptr=전체)
			void setFdkParameter(const FDKParameter& val);     // 외부에서 재구성 파라미터 주입(non-helical)
			// geometry 가 HelicalGeometry 면 아래 설정으로 Helical backend 를 사용한다(다른 Preview 와 동일 규약).
			void setHelicalFbpParameter(const HelicalFBPParameter& val);
			void setGpuMemoryBudget(size_t bytes);             // Helical preview GPU 스트리밍 예산(0=자동)
			// 비어있지 않으면 MAR 선보정 단계의 중간 이미지를 이 폴더에 저장한다(진단용, PreviewMAR 와 동일 규약).
			void setDebugDirectory(const rg::String& dir);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			// setParameter 로 결정되는 엔진(execute 전에도 조회 가능). 미설정 시 None.
			BhcEngine bhcEngine() const;
			MarEngine marEngine() const;

			// MAR 선보정(필요 시) -> BHC 스윕 -> metal 재삽입을 수행하고 통일 history 를 반환한다.
			// 중단(stopEvent) 시 nullptr 를 반환한다.
			ResultPtr execute(Win32Event& stopEvent);

		protected:
			PreviewSMART();

		private:
			PreviewSMART(const PreviewSMART& rhs) = delete;
			PreviewSMART& operator=(const PreviewSMART& rhs) = delete;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
