#pragma once

#include "RigelLearning/RgInferencePipelineToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DEnhancementInferenceTool);
	rgPointerDeclaration(Image2DEnhancementInferenceToolFactory);

	class RIGELLEARNING_API Image2DEnhancementInferenceTool : public Image2DInferenceToolBase
	{
	public:
		using Self = Image2DEnhancementInferenceTool;
		using Pointer = Image2DEnhancementInferenceToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEnhancementInferenceTool);

	public:
		~Image2DEnhancementInferenceTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setOutputDirectory(const String& directory);
		const String& getOutputDirectory() const;

		rgPipelineToolDefaultSerialization(Image2DEnhancementInferenceTool);

	protected:
		Image2DEnhancementInferenceTool();
		LearningType getLearningType() const override;
		void configureEngine(InferenceEnginePtr engine) const override;
		InputTensorType createInputTensors(BufferedImage2Ptr image, RunContext& context) const override;
		BufferedImage2Ptr convertOutputs(const OutputTensorType& outputs, RunContext& context) const override;
	};

	class RIGELLEARNING_API Image2DEnhancementInferenceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DEnhancementInferenceToolFactory;
		using Pointer = Image2DEnhancementInferenceToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEnhancementInferenceToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DEnhancementInferenceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DEnhancementInferenceToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DEnhancementInferenceTool, rg::PipelineTool, 0);
