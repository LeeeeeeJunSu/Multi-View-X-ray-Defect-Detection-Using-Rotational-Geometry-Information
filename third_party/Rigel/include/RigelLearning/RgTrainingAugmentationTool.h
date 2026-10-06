#pragma once

#include "RigelLearning/RgTrainingAugmentationDataObject.h"
#include "RigelLearningCommon/RgTrainingItemAugmentationGenerator.h"
#include "RigelPipeline/RgPipelineImageProviderDataObject.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(TrainingAugmentationToolBase);
	rgPointerDeclaration(Image2DEnhancementTrainingAugmentationTool);
	rgPointerDeclaration(Image2DTrainingAugmentationToolFactory);

	class RIGELLEARNING_API TrainingAugmentationToolBase : public PipelineTool
	{
	public:
		using Self = TrainingAugmentationToolBase;
		using Pointer = TrainingAugmentationToolBasePtr;

		rgClassNameMacro(TrainingAugmentationToolBase);

	public:
		~TrainingAugmentationToolBase() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

		void setAugmentationEnabled(bool enabled);
		bool getAugmentationEnabled() const;

		void setAugmentationPercent(int percent);
		int getAugmentationPercent() const;

		void setAugmentationHorizontalFlip(bool enabled);
		bool getAugmentationHorizontalFlip() const;

		void setAugmentationVerticalFlip(bool enabled);
		bool getAugmentationVerticalFlip() const;

		void setAugmentationUseTranslation(bool enabled);
		bool getAugmentationUseTranslation() const;

		void setAugmentationTranslationPercent(const RgVec2f& percent);
		RgVec2f getAugmentationTranslationPercent() const;

		void setAugmentationUseRotation(bool enabled);
		bool getAugmentationUseRotation() const;

		void setAugmentationRotationDegree(float degree);
		float getAugmentationRotationDegree() const;

		void setAugmentationUseScale(bool enabled);
		bool getAugmentationUseScale() const;

		void setAugmentationScalePercent(float percent);
		float getAugmentationScalePercent() const;

		void setAugmentationUseIntensityGain(bool enabled);
		bool getAugmentationUseIntensityGain() const;

		void setAugmentationIntensityGainPercent(float percent);
		float getAugmentationIntensityGainPercent() const;

		void setAugmentationUseIntensityBias(bool enabled);
		bool getAugmentationUseIntensityBias() const;

		void setAugmentationIntensityBiasPercent(float percent);
		float getAugmentationIntensityBiasPercent() const;

		TrainingItemAugmentationOptions createOptions() const;

	protected:
		TrainingAugmentationToolBase();

		void initializeOutputTerminal();

	private:
		void initializeParameters();
		void updateAugmentationParameterVisibility();

		virtual void createTrainingItems(
			Image2DTrainingAugmentationDataObjectPtr data,
			const TrainingItemAugmentationOptions& options) const;
		virtual void addPreviewDisplayItems(
			PipelineRunResultPtr result,
			const TrainingItemAugmentationOptions& options) const;
	};


	class RIGELLEARNING_API Image2DEnhancementTrainingAugmentationTool : public TrainingAugmentationToolBase
	{
	public:
		using Self = Image2DEnhancementTrainingAugmentationTool;
		using Pointer = Image2DEnhancementTrainingAugmentationToolPtr;
		using SuperClass = TrainingAugmentationToolBase;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEnhancementTrainingAugmentationTool);

	public:
		~Image2DEnhancementTrainingAugmentationTool() override;
		PipelineToolPtr copy() const override;

		rgPipelineToolDefaultSerialization(Image2DEnhancementTrainingAugmentationTool);

	protected:
		Image2DEnhancementTrainingAugmentationTool();

	private:
		void createTrainingItems(
			Image2DTrainingAugmentationDataObjectPtr data,
			const TrainingItemAugmentationOptions& options) const override;
		void addPreviewDisplayItems(
			PipelineRunResultPtr result,
			const TrainingItemAugmentationOptions& options) const override;
	};

	using Image2DTrainingAugmentationTool = Image2DEnhancementTrainingAugmentationTool;
	using Image2DTrainingAugmentationToolPtr = Image2DEnhancementTrainingAugmentationToolPtr;
	using Image2DTrainingAugmentationToolConstPtr = Image2DEnhancementTrainingAugmentationToolConstPtr;
	using Image2DTrainingAugmentationToolWeakPtr = Image2DEnhancementTrainingAugmentationToolWeakPtr;
	using Image2DTrainingAugmentationToolConstWeakPtr = Image2DEnhancementTrainingAugmentationToolConstWeakPtr;



	class RIGELLEARNING_API Image2DTrainingAugmentationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DTrainingAugmentationToolFactory;
		using Pointer = Image2DTrainingAugmentationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTrainingAugmentationToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~Image2DTrainingAugmentationToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

	protected:
		Image2DTrainingAugmentationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DEnhancementTrainingAugmentationTool, rg::PipelineTool, 0);
