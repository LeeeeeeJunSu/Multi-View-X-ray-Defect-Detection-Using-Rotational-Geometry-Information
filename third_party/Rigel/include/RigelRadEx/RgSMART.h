#ifndef __RIGELEX_SMART__
#define __RIGELEX_SMART__
#include "RgFilterObject.h"
#include "RgVolumeList.h"
#include "RgIVolumeSink.h"
#include "RgFDKParameter.h"
#include "RgSMARTParameter.h"




namespace rg
{
	namespace rad
	{
		class ThreeDGeometry;
		struct HelicalFBPParameter;

		// SMART(Streak & Metal Artifact Reduction Technique)
		// 단일 볼륨 입력에 대해 BHC/MAR 보정을 하나의 오케스트레이션으로 수행한다.
		// ArtifactReductionMaterials 의 Role 구성으로 엔진을 선택한다(RgSMARTStrategy):
		//   BHC : HighDensity 있음 -> EBHC (MdBHC 는 명시 선택 전용, #609)
		//   MAR : Metal 있음 -> LIMAR (NMAR/OMAR 는 명시 선택 전용, #609)
		// 처리 순서: MAR -> (metal-free 재재구성) -> BHC -> (최종 recon 시 metal replace).
		// 중간 재구성은 geometry가 HelicalGeometry이면 HelicalFBPParameter로
		// InternalHelicalFBP를, 그 외에는
		// FDKParameter로 InternalFDK를 구성한다.
		// BHC 계수/변환 파라미터는 추정하지 않고 PreviewEBHC/PreviewMdBHC 산출값을 주입받아 적용만 한다.
		template <typename T>
		class RIGELRADEX_API SMART : public FilterObject
		{
		public:
			using Self = SMART;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(SMART);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeSinkPtr = typename IVolumeSink<T>::Pointer;

		public:
			virtual ~SMART();

		public:
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			Image3DPtr getInputProjection() const;
			void setInputProjection(Image3DPtr val);        // 측정 projection (보정 전 입력)

			Image3DPtr getOutputProjection() const;
			void setOutputProjection(Image3DPtr val);       // corrected projection (호출자 할당, in/out 분리)

			Image3DPtr getInitialVolume() const;
			void setInitialVolume(Image3DPtr val);          // 단일 f0 (호출 facade의 초기재구성 결과)

			// non-helical geometry의 중간 재구성에 사용할 FDK 설정.
			// (geometry/devices 는 setGeometry/setComputationDevices 로 별도 설정)
			void setFdkParameter(const FDKParameter& val);
			const FDKParameter& getFdkParameter() const;

			// HelicalGeometry의 중간 재구성에 사용할 Helical 설정.
			void setHelicalFbpParameter(const HelicalFBPParameter& val);
			const HelicalFBPParameter& getHelicalFbpParameter() const;
			void setGpuMemoryBudget(size_t bytes);
			size_t getGpuMemoryBudget() const;

			// 최종 recon sink. MAR 적용 시 metal replace preprocessor 를 여기에 등록한다(미설정 시 replace 생략).
			void setFinalVolumeSink(VolumeSinkPtr val);
			VolumeSinkPtr getFinalVolumeSink() const;

			void setParameter(const SMARTParameter& val);
			const SMARTParameter& getParameter() const;

		public:
			void execute(Win32Event& stopEvent) override;

		protected:
			SMART();
			SMART(const SMART& rhs) = delete;
			SMART& operator=(const SMART& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

#endif
