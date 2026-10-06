#pragma once
#include "RigelPipeline/RgPipelineImageProviderDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(InputCtProjectionSequenceTool);
	rgPointerDeclaration(InputCtProjectionSequenceToolFactory);

	class RIGELRADEX_API InputCtProjectionSequenceTool : public PipelineTool
	{
	public:
		using Self = InputCtProjectionSequenceTool;
		using Pointer = InputCtProjectionSequenceToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputCtProjectionSequenceTool);

	public:
		~InputCtProjectionSequenceTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setExpectedProjectionSize(const RgSize2u& size);
		RgSize2u getExpectedProjectionSize() const;

		void setExpectedProjectionCount(int count);
		int getExpectedProjectionCount() const;

		void setDetectorSpacing(const RgVec2f& spacing);
		RgVec2f getDetectorSpacing() const;

		void setDetectorOffset(const RgVec2f& offset);
		RgVec2f getDetectorOffset() const;

		void setProviderData(PipelineImage2DProviderDataObjectPtr data);
		void setInputIntensityRange(float minValue, float maxValue);
		void clearInputIntensityRange();
		PipelineImage2DProviderDataObjectPtr getProviderData() const;
		void clearInputData();

		rgPipelineToolDefaultSerialization(InputCtProjectionSequenceTool);

	protected:
		InputCtProjectionSequenceTool();

	private:
		PipelineImage2DProviderDataObjectPtr m_providerData;
		bool m_hasInputIntensityRange = false;
		PipelineImageIntensityMetadata m_inputIntensityMetadata;
	};

	class RIGELRADEX_API InputCtProjectionSequenceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = InputCtProjectionSequenceToolFactory;
		using Pointer = InputCtProjectionSequenceToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputCtProjectionSequenceToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~InputCtProjectionSequenceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		InputCtProjectionSequenceToolFactory();
	};
}

rgRegisterSerializableClass(rg::InputCtProjectionSequenceTool, rg::PipelineTool, 0);
