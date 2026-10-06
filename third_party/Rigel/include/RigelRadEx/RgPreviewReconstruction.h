#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRadEx/RgFDKParameter.h"
#include "RigelRadEx/RgHelicalFBP.h"   // HelicalFBPParameter
#include "RigelCore/RgComputationDevices.h"




namespace rg
{
	namespace rad
	{
		// Preview(EBHC / MdBHC / MetalArtifact) 공통 ROI/slab 재구성 + 전방투영 헬퍼.
		//  - preview ROI -> 최소 투영영역(min projection area) crop -> 그 ray 들이 관통하는 최소 volume slab 을
		//    geometry 타입에 따라 FDK 또는 HelicalFBP(프로덕션과 동일 엔진)로 재구성한다.
		//  - slab 볼륨을 같은 최소 투영영역으로 전방투영(metal/prior/mask 채널)한다.
		//  - 재구성은 attenuation float 전용(세 Preview 모두 float slab 재구성).
		// 사용: setGeometry/setPreviewRoiInfo/(backend parameter) -> prepare(측정 stack) -> reconstructSlab/forwardProject.
		class RIGELRADEX_API PreviewReconstruction
		{
		public:
			using Self = PreviewReconstruction;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewReconstruction);
			rgNewMacro(Self);

		public:
			virtual ~PreviewReconstruction();

			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);
			void setFdkParameter(const FDKParameter& val);
			void setHelicalFbpParameter(const HelicalFBPParameter& val);
			void setGpuMemoryBudget(size_t bytes);
			void setComputationDevices(ComputationDevicesPtr val);

			// fullProjStack 의 검출기 크기 + geometry + previewRoiInfo 로 최소 투영영역 / 최소 slab / preview ROI index 산출(1회).
			// (이후 reconstructSlab/forwardProject/조회 가능)
			void prepare(rg::Image<float, 3>* fullProjStack);

			// prepare 후: projStack(전체) 을 최소 투영영역으로 crop 하여 slab 을 선택된 backend로 재구성.
			rg::Image<float, 3>::Pointer reconstructSlab(rg::Image<float, 3>* minProjStack, Win32Event& stopEvent);  // cropProjection() 으로 crop 한 stack 을 slab(basis) 재구성
			// crop 된 minProjStack 을 임의의 volumeInfo(예: preview ROI 직접) 로 재구성. (alpha sweep 등 ROI 직접 재구성용)
			rg::Image<float, 3>::Pointer reconstructInto(rg::Image<float, 3>* minProjStack, rg::ImageInfo<3>* volumeInfo, Win32Event& stopEvent);

			// slab 볼륨을 최소 투영영역 stack(outProjStack, minProjectionArea 크기) 으로 전방투영. 중단 시 false.
			bool forwardProject(rg::Image<float, 3>* slabVolume, rg::Image<float, 3>* outProjStack, Win32Event& stopEvent);

			// --- 조회 (prepare 후) ---
			rg::ImageInfo<3>::Pointer slabVolumeInfo() const;     // 재구성 slab 정보
			RgBox2u previewProjectionArea() const;                // 최소 투영영역(검출기 box)
			RgIndex3u previewRoiIndex() const;                    // slab 내 preview ROI 시작 인덱스
			bool projectionAreaUsedFallback() const;              // 최소 투영영역 산출 실패로 전체 영역을 쓴 경우 true
			rg::Image<float, 3>::Pointer cropProjection(rg::Image<float, 3>* projStack) const;  // 최소영역 crop

		protected:
			PreviewReconstruction();
			PreviewReconstruction(const PreviewReconstruction& rhs) = delete;
			PreviewReconstruction& operator=(const PreviewReconstruction& rhs) = delete;

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
