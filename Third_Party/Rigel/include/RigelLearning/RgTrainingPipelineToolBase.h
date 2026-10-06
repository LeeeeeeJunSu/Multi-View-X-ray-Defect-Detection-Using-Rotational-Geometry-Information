#pragma once

#include "RigelLearning/RgTrainingPipelineParameters.h"
#include "RigelLearning/RgTrainingPipelineTypes.h"
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelPipeline/RgPipelineProgressPreview.h"
#include "RigelPipeline/RgPipelineTool.h"

namespace rg
{
	rgPointerDeclaration(TrainingPipelineToolBase);
	rgPointerDeclaration(Image2DTrainingToolBase);

	class RIGELLEARNING_API TrainingPipelineToolBase : public PipelineTool, public PipelineProgressPreviewProvider
	{
	public:
		using Self = TrainingPipelineToolBase;
		using Pointer = TrainingPipelineToolBasePtr;

		rgClassNameMacro(TrainingPipelineToolBase);

	public:
		~TrainingPipelineToolBase() override;
		PipelineRunResultPtr run(rg::Win32Event& stopEvent) override;
		bool saveExternalAssets(const rg::PipelineSerializationContext& context,
			rg::String* errorMessage = nullptr) const override;
		bool loadExternalAssets(const rg::PipelineSerializationContext& context,
			rg::String* errorMessage = nullptr) override;

		rg::TrainingPipelineParameters trainingParameters();
		rg::ConstTrainingPipelineParameters trainingParameters() const;

		void setModelName(const rg::String& name);
		const rg::String& getModelName() const;

		void setNetworkType(rg::LearningNetworkType type);
		rg::LearningNetworkType getNetworkType() const;

		void setEpoch(int epoch);
		int getEpoch() const;

		void setBatchSize(int batchSize);
		int getBatchSize() const;

		void setTrainRatioPercent(int percent);
		int getTrainRatioPercent() const;

		void setValidationCycle(rg::TrainingValidationCycleType cycle);
		rg::TrainingValidationCycleType getValidationCycle() const;

		void setLoadLastCheckpoint(bool enabled);
		bool getLoadLastCheckpoint() const;

		void setLastCheckpointPath(const rg::String& path);
		const String& getLastCheckpointPath() const;

		void setCheckpointSaveDirectory(const rg::String& directory);
		const rg::String& getCheckpointSaveDirectory() const;

		void setCheckpointSaveCycle(rg::TrainingSaveCycleType cycle);
		rg::TrainingSaveCycleType getCheckpointSaveCycle() const;

		void setModelSaveDirectory(const rg::String& directory);
		const rg::String& getModelSaveDirectory() const;

		void setModelSaveCycle(rg::TrainingSaveCycleType cycle);
		rg::TrainingSaveCycleType getModelSaveCycle() const;

		void setSaveModelAsFp16(bool enabled);
		bool getSaveModelAsFp16() const;

		void setLearningRatePreset(rg::TrainingLearningRateType preset);
		rg::TrainingLearningRateType getLearningRatePreset() const;

		void setUseOptimizerScheduler(bool enabled);
		bool getUseOptimizerScheduler() const;

		void setOptimizerScheduleStepPreset(rg::TrainingOptimizerScheduleStepType preset);
		rg::TrainingOptimizerScheduleStepType getOptimizerScheduleStepPreset() const;

		void setOptimizerScheduleGammaPreset(rg::TrainingOptimizerScheduleGammaType preset);
		rg::TrainingOptimizerScheduleGammaType getOptimizerScheduleGammaPreset() const;

		void setOptimizerWeightDecayPreset(rg::TrainingOptimizerWeightDecayType preset);
		rg::TrainingOptimizerWeightDecayType getOptimizerWeightDecayPreset() const;

		void setUseWarmup(bool enabled);
		bool getUseWarmup() const;

		void setWarmupEpochs(int epochs);
		int getWarmupEpochs() const;

		void setUseSplitIntoPatches(bool enabled);
		bool getUseSplitIntoPatches() const;

		void setImagePatchSizePreset(rg::TrainingImagePatchSizeType preset);
		rg::TrainingImagePatchSizeType getImagePatchSizePreset() const;

		PipelineProgressPreviewSnapshotPtr getProgressPreviewSnapshot() const override;
		PipelineProgressPreviewRuntimeControlPtr getProgressPreviewRuntimeControl() const override;
		void beginTrainingPreviewRun();
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

	protected:
		TrainingPipelineToolBase();

		void initializeTrainingParameters();
		void updateTrainingParameterVisibility();
		virtual LearningType getLearningType() const = 0;
		PipelineRunResultPtr makeResult(rg::PipelineRunStatus status, const rg::String& message) const;

		double resolveLearningRate() const;
		uint resolveOptimizerScheduleStep() const;
		float resolveOptimizerScheduleGamma() const;
		double resolveOptimizerWeightDecay() const;
		RgSize2u resolveImagePatchSize() const;
		bool shouldPublishTrainingPreview(TrainingMode mode) const;
		void publishTrainingPreview(const String& description,
			std::vector<PipelineProgressPreviewProperty> properties,
			std::vector<ToolDisplayItem> displayItems) const;

	private:
		struct ProgressPreviewState;
		std::shared_ptr<ProgressPreviewState> m_progressPreviewState;
	};

	class RIGELLEARNING_API Image2DTrainingToolBase : public TrainingPipelineToolBase
	{
	public:
		using Self = Image2DTrainingToolBase;
		using Pointer = Image2DTrainingToolBasePtr;

		rgClassNameMacro(Image2DTrainingToolBase);

	public:
		~Image2DTrainingToolBase() override;

	protected:
		Image2DTrainingToolBase();
	};
}
