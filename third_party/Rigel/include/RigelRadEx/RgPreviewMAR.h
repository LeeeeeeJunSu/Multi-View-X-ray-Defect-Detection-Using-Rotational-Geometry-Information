#pragma once
#include "RigelRad/RgPreview.h"
#include "RgArtifactReductionMaterials.h"   // ArtifactReductionMaterials
#include "RgSMARTParameter.h"				// MarEngine / MarParameter
#include "RigelRadEx/RgFDKParameter.h"
#include "RigelRadEx/RgHelicalFBP.h"		// HelicalFBPParameter




namespace rg
{
	namespace rad
	{
		// MAR(LIMAR/NMAR) 빠른 ROI 미리보기. (PreviewEBHC/PreviewMdBHC 와 대칭, 3D cone-beam 우선)
		// preview ROI -> 최소 투영영역(minProjStack) -> 최소 volume slab = f0 재구성 후,
		// f0 에서 metal 분할/prior 생성/전방투영하여 LIMAR/NMAR 보정을 적용하고,
		// 보정 전/후 ROI 2장을 Preview 로 반환한다.
		//  - 엔진/분할/epsilon 은 MarParameter 로 설정(Engine Auto=Role 자동). SMARTParameter.Mar 와 동일 구조체를 공유한다.
		//  - geometry가 HelicalGeometry이면 HelicalFBP, 그 외에는 FDK backend를 사용한다.
		//  - MAR 은 추정할 계수가 없으므로 sweep 없이 before(value 0)/after(value 1) 1쌍만 만든다.
		template <typename T, uint Dim>
		class RIGELRADEX_API PreviewMAR : public Object
		{
		public:
			using Self = PreviewMAR;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewMAR);
			rgNewMacro(Self);

		public:
			virtual ~PreviewMAR();

		public:
			void setGeometry(rg::rad::ProjectionGeometry<Dim>* val);
			void setProjectionStack(rg::Image<T, Dim>* val);          // 측정 projection(metal 포함)
			void setPreviewRoiInfo(rg::ImageInfo<Dim>* val);          // 미리볼 단면/ROI

			void setMaterials(rg::rad::ArtifactReductionMaterials* val);  // threshold/role (BHC 와 공통 소스)
			void setParameter(const MarParameter& val);                  // MAR 실행 파라미터(엔진/epsilon/분할). SMARTParameter.Mar 와 공유

			void setFdkParameter(const FDKParameter& val);   // 외부에서 재구성 파라미터 주입(LocalScan 등 포함)
			void setHelicalFbpParameter(const HelicalFBPParameter& val); // HelicalGeometry 사용 시 재구성 설정
			void setGpuMemoryBudget(size_t bytes);           // Helical preview GPU 스트리밍 예산(0=자동)

			// 비어있지 않으면 각 단계의 중간 이미지(slab/projection)를 이 폴더에 저장한다(진단용).
			void setDebugDirectory(const rg::String& dir);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			typename Preview<T, Dim>::Pointer execute(Win32Event& stopEvent);

			// 보정 없이 preview ROI 의 초기 재구성 f0(attenuation)만 반환한다(threshold 선택용, materials 불필요).
			typename rg::Image<T, Dim>::Pointer reconstructInitialVolume(Win32Event& stopEvent);

		protected:
			PreviewMAR();
			PreviewMAR(const PreviewMAR& rhs) = delete;
			PreviewMAR& operator=(const PreviewMAR& rhs) = delete;

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
