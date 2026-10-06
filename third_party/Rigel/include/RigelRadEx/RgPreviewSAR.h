#pragma once
#include "RgPreviewEBHC.h"
#include "RgPreviewMdBHC.h"
#include "RgSMARTStrategy.h"   // BhcEngine, resolveBhcEngine, ArtifactReductionMaterialsPtr
#include "RigelRad/RgThreeDGeometry.h"


namespace rg
{
	namespace rad
	{
		namespace bhc
		{
		// PreviewSAR 입력 — SMARTParameter 와 대칭. Materials 로 엔진(EBHC/MdBHC)을 자동 선택(SMART 과 동일 규칙)하고,
		// 선택된 엔진의 Preview 파라미터를 함께 담는다. (엔진별 구동값은 각 Preview 파라미터가 보유)
		struct SARPreviewParameter
		{
			ArtifactReductionMaterialsPtr Materials;          // 엔진 자동선택 소스(필수)
			BhcEngine BhcOverride = BhcEngine::Auto;           // Auto 가 아니면 강제
			EBHCPreviewParameter     Ebhc;                    // EBHC 선택 시 사용
			MdBHCPreviewParameterPtr Mdbhc;                   // MdBHC 선택 시 사용(구동값 minAlpha/maxAlpha/fdkWeighting 등 포함)
		};

		// PreviewSAR 결과 — 선택된 엔진의 history 를 감싸 공통 인터페이스로 노출한다.
		// getParameter(idx) 는 BhcParameterPtr 로 반환하므로 SMARTParameter.Bhc 에 그대로 주입할 수 있다.
		// (numOfHistory/getImage/getParameter convention 은 PreviewEBHCHistory/PreviewMdBHCHistory 와 동일)
		template <typename T>
		class RIGELRADEX_API SARPreviewHistory : public Object
		{
		public:
			using Self = SARPreviewHistory;
			using Pointer = std::shared_ptr<Self>;
			using ImagePtr = typename rg::Image<T, 3>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(SARPreviewHistory);

		public:
			virtual ~SARPreviewHistory();

			BhcEngine engine() const;                          // 선택된 엔진(EBHC/MdBHC)
			size_t numOfHistory() const;
			ImagePtr getImage(size_t idx) const;
			// 선택 인덱스의 적용 파라미터(EBHC->EBHCParameterPtr, MdBHC->MdBHCParameterPtr 를 BhcParameterPtr 로).
			BhcParameterPtr getParameter(size_t idx) const;
			// 엔진 자동 정렬 view(EBHC=optimizer 자동 SortKey, MdBHC=적재 순서). UI 가 엔진 무관하게 sortedIndices()[k] 로 소비.
			std::vector<size_t> sortedIndices(rg::Image<uchar, 3>* roiMask = nullptr) const;

			// 엔진 특화 진단/정렬 기능이 필요할 때 내부 history 직접 접근(미선택 엔진은 nullptr).
			typename PreviewEBHCHistory<T, 3>::Pointer ebhcHistory() const;
			typename PreviewMdBHCHistory<T>::Pointer   mdbhcHistory() const;

		public:
			// PreviewSAR 전용 주입(둘 중 하나만 설정된다).
			void setEbhcHistory(typename PreviewEBHCHistory<T, 3>::Pointer h);
			void setMdbhcHistory(typename PreviewMdBHCHistory<T>::Pointer h);

		protected:
			SARPreviewHistory();

		private:
			SARPreviewHistory(const SARPreviewHistory& rhs) = delete;
			SARPreviewHistory& operator=(const SARPreviewHistory& rhs) = delete;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		// PreviewSAR — SMART 처럼 Materials 로 EBHC/MdBHC 를 자동 선택해 해당 Preview 를 구동하는 facade.
		// 기존 PreviewEBHC/PreviewMdBHC 를 합성하며 결과를 SARPreviewHistory 로 통일한다.
		// geometry가 HelicalGeometry이면 HelicalFBP, 그 외에는 FDK backend를 사용한다.
		template <typename T>
		class RIGELRADEX_API PreviewSAR : public Object
		{
		public:
			using Self = PreviewSAR;
			using Pointer = std::shared_ptr<Self>;
			using ResultPtr = typename SARPreviewHistory<T>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewSAR);

		public:
			virtual ~PreviewSAR();

			void setProjectionStack(rg::Image<T, 3>* val);     // R_meas projection stack
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);     // 재구성할 단일 슬라이스 ROI
			void setParameter(const SARPreviewParameter& val);
			void setCostMask(rg::Image<uchar, 3>* val);        // EBHC/MdBHC 공통 — fit/cost 평가 영역 제한(nullptr=전체)
			void setFdkParameter(const FDKParameter& val);    // 외부에서 재구성 파라미터 주입(선택 엔진 Preview 로 전달)
			void setHelicalFbpParameter(const HelicalFBPParameter& val); // HelicalGeometry 사용 시 재구성 설정
			void setGpuMemoryBudget(size_t bytes);            // Helical preview GPU 스트리밍 예산(0=자동)

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			// setParameter 의 Materials/Override 로 결정되는 엔진(execute 전에도 조회 가능). 미설정 시 None.
			BhcEngine engine() const;

			// 자동 선택된 엔진의 Preview 를 실행하고 결과를 통일 history 로 반환한다.
			ResultPtr execute(Win32Event& stopEvent);

		protected:
			PreviewSAR();

		private:
			PreviewSAR(const PreviewSAR& rhs) = delete;
			PreviewSAR& operator=(const PreviewSAR& rhs) = delete;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		}
	}
}
