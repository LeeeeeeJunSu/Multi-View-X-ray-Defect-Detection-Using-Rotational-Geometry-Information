#pragma once

#include "RigelLearning/RgInferenceEngine.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelCore/RgSerialization.h"

namespace rg
{
	enum class InferencePipelineDeviceType
	{
		GPU = 0,
		CPU = 1
	};

	rgPointerDeclaration(InferencePipelineGlobalOptions);

	class RIGELLEARNING_API InferencePipelineGlobalOptions : public rg::Object
	{
	public:
		using Self = InferencePipelineGlobalOptions;
		using Pointer = InferencePipelineGlobalOptionsPtr;

		rgClassNameMacro(InferencePipelineGlobalOptions);
		rgNewMacro(Self);

	public:
		InferencePipelineGlobalOptions();
		~InferencePipelineGlobalOptions() override;

		InferencePipelineGlobalOptionsPtr copy() const;
		void copyFrom(InferencePipelineGlobalOptionsConstPtr rhs);
		bool equals(InferencePipelineGlobalOptionsConstPtr rhs) const;

		rgParameterDeclarationMacro(uint, DeviceID);
		rgParameterDeclarationMacro(size_t, GpuMemLimit);
		rgParameterDeclarationMacro(bool, ShrinkMemoryAfterCompute);

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};

	RIGELLEARNING_API void rgSetInferencePipelineGlobalOptions(InferencePipelineGlobalOptionsConstPtr options);
	RIGELLEARNING_API InferencePipelineGlobalOptionsPtr rgGetInferencePipelineGlobalOptions();

	rgPointerDeclaration(InferencePipelineToolBase);

	class RIGELLEARNING_API InferencePipelineToolBase : public PipelineTool
	{
	public:
		using Self = InferencePipelineToolBase;
		using Pointer = InferencePipelineToolBasePtr;

		rgClassNameMacro(InferencePipelineToolBase);

	public:
		~InferencePipelineToolBase() override;
		void copyFrom(const PipelineTool* rhs) override;
		bool equals(const PipelineTool* rhs) const override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;
		bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const override;
		bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) override;

		void setModelPath(const String& path);
		const String& getModelPath() const;
		void setDeviceType(InferencePipelineDeviceType deviceType);
		InferencePipelineDeviceType getDeviceType() const;
		void setDeviceID(uint deviceID);
		uint getDeviceID() const;

	protected:
		InferencePipelineToolBase();

		void initializeInferenceParameters();
		void updateInferenceParameterVisibility();
		virtual LearningType getLearningType() const = 0;
		virtual void configureEngine(InferenceEnginePtr engine) const;
		PipelineRunResultPtr makeResult(PipelineRunStatus status, const String& message) const;
		bool validateInferenceSettings(String& message) const;
		InferenceEnginePtr getOrCreateEngine();
	};



	rgPointerDeclaration(Image2DInferenceToolBase);

	class RIGELLEARNING_API Image2DInferenceToolBase : public InferencePipelineToolBase
	{
	public:
		using Self = Image2DInferenceToolBase;
		using Pointer = Image2DInferenceToolBasePtr;

		rgClassNameMacro(Image2DInferenceToolBase);

	public:
		~Image2DInferenceToolBase() override;

		void setInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getInputImage() const;
		BufferedImage2Ptr getOutputImage() const;

	protected:
		Image2DInferenceToolBase();

		struct RunContext
		{
			PipelineImage2DDataObjectPtr InputData;
			LearningImageAdjustPipeline ImageAdjustPipeline;
		};

		void initializeImage2DInferenceTerminals();
		virtual BufferedImage2Ptr executeImageInference(BufferedImage2Ptr image, RunContext& context);
		virtual InputTensorType createInputTensors(BufferedImage2Ptr image, RunContext& context) const = 0;
		virtual BufferedImage2Ptr convertOutputs(const OutputTensorType& outputs, RunContext& context) const = 0;
	};
}

rgRegisterSerializableClass(rg::InferencePipelineGlobalOptions, rg::Object, 0);
