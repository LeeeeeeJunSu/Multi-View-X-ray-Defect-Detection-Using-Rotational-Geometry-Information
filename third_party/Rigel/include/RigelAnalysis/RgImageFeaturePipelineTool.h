#pragma once
#include "RigelAnalysis/RgFeatureDetectionResultDataObject.h"
#include "RigelPipeline/RgPipelineToolGroup.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	enum class FeaturePipelineMaskGenerationMethod
	{
		Threshold,
		AdaptiveThreshold
	};

	enum class FeaturePipelineDetectionMethod
	{
		ScaleSpace,
		ConnectedBlobs,
		SeparateTouchingBlobs
	};

	rgPointerDeclaration(Image2DFeaturePipelineTool);
	rgPointerDeclaration(Image2DFeaturePipelineToolFactory);

	class RIGELANALYSIS_API Image2DFeaturePipelineTool : public PipelineToolGroup
	{
	public:
		using Self = Image2DFeaturePipelineTool;
		using Pointer = Image2DFeaturePipelineToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFeaturePipelineTool);

	public:
		~Image2DFeaturePipelineTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setMaskGenerationMethod(FeaturePipelineMaskGenerationMethod method);
		FeaturePipelineMaskGenerationMethod getMaskGenerationMethod() const;
		void setMorphologyEnabled(bool enabled);
		bool getMorphologyEnabled() const;
		void setFillHolesEnabled(bool enabled);
		bool getFillHolesEnabled() const;
		void setDetectionMethod(FeaturePipelineDetectionMethod method);
		FeaturePipelineDetectionMethod getDetectionMethod() const;
	protected:
		Image2DFeaturePipelineTool();

		void onParameterEdited(const std::vector<size_t>& indexPath) override;
		bool onGraphRestored() override;
		virtual PipelineToolPtr createChildTool(const String& toolTypeId) const;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		template <typename Archive>
		static void load_and_construct(Archive& archive,
			cereal::construct<Image2DFeaturePipelineTool>& construct, const uint version);

		void initializeParameterSnapshots();
		void captureActiveParameterSnapshots();
		bool restoreParameterSnapshot(PipelineToolPtr tool);
		bool rebuildGraphForCurrentParameters();
		bool validateCurrentGraph() const;
		void restoreParametersFromCurrentGraph();
		void updateParameterVisibility();
	};

	class RIGELANALYSIS_API Image2DFeaturePipelineToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFeaturePipelineToolFactory;
		using Pointer = Image2DFeaturePipelineToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFeaturePipelineToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DFeaturePipelineToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DFeaturePipelineToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DFeaturePipelineTool, rg::PipelineToolGroup, 1);
