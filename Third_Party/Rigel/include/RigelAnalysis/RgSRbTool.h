#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgSRbAnalyzer.h"

namespace rg
{
	enum class SRbPhantomPreset
	{
		DuplexWireIQI13D = 13,
		DuplexWireIQI15D = 15,
		DuplexWireIQI17D = 17
	};

	rgPointerDeclaration(SRbTool);
	rgPointerDeclaration(SRbToolFactory);

	class RIGELANALYSIS_API SRbTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = SRbTool;
		using Pointer = SRbToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SRbTool);

	public:
		~SRbTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RotatedBox& region);
		bool getAnalysisRegion(RotatedBox& region) const;
		void setAngleRangeDeg(float angleRangeDeg);
		float getAngleRangeDeg() const;
		void setDipThresholdPercent(float thresholdPercent);
		float getDipThresholdPercent() const;
		void setWirePairMappingMode(SRbWirePairMappingMode mode);
		SRbWirePairMappingMode getWirePairMappingMode() const;
		void setPhantomPreset(SRbPhantomPreset preset);
		SRbPhantomPreset getPhantomPreset() const;
		/// 영상 평면에 투영된 wire 길이(mm). 0 이면 미지정이며 띠 폭 비율 진단이 꺼진다.
		void setWireLengthMm(float wireLengthMm);
		float getWireLengthMm() const;
		void setReadingMode(SRbReadingMode mode);
		SRbReadingMode getReadingMode() const;
		SRbPhantomSpec getPhantomSpec() const;

		/**
		 * @brief 마지막 실행의 SRb 분석 결과를 반환한다.
		 * @return SRb 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		SRbAnalysisResultPtr getSRbResult() const;

		rgPipelineToolDefaultSerialization(SRbTool);

	protected:
		SRbTool();
	};

	class RIGELANALYSIS_API SRbToolFactory : public PipelineToolFactory
	{
	public:
		using Self = SRbToolFactory;
		using Pointer = SRbToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(SRbToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~SRbToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		SRbToolFactory();
	};
}

rgRegisterSerializableClass(rg::SRbTool, rg::PipelineTool, 0);
