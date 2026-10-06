#pragma once

#include "RigelCore/RgParameterGroup.h"
#include "RigelLearning/RgTrainingPipelineTypes.h"
#include "RigelLearningCommon/RgLearningType.h"

namespace rg
{
	class RIGELLEARNING_API ConstTrainingPipelineParameters
	{
	public:
		ConstTrainingPipelineParameters(const ParameterGroup& parameters, LearningType learningType);
		~ConstTrainingPipelineParameters();

		const String& getModelName() const;
		LearningNetworkType getNetworkType() const;
		int getEpoch() const;
		int getBatchSize() const;
		int getTrainRatioPercent() const;
		TrainingValidationCycleType getValidationCycle() const;
		bool getLoadLastCheckpoint() const;
		const String& getLastCheckpointPath() const;
		const String& getCheckpointSaveDirectory() const;
		TrainingSaveCycleType getCheckpointSaveCycle() const;
		const String& getModelSaveDirectory() const;
		TrainingSaveCycleType getModelSaveCycle() const;
		bool getSaveModelAsFp16() const;
		TrainingLearningRateType getLearningRatePreset() const;
		bool getUseOptimizerScheduler() const;
		TrainingOptimizerScheduleStepType getOptimizerScheduleStepPreset() const;
		TrainingOptimizerScheduleGammaType getOptimizerScheduleGammaPreset() const;
		TrainingOptimizerWeightDecayType getOptimizerWeightDecayPreset() const;
		bool getUseWarmup() const;
		int getWarmupEpochs() const;
		bool getUseSplitIntoPatches() const;
		TrainingImagePatchSizeType getImagePatchSizePreset() const;

	protected:
		const ParameterGroup& parameters() const;
		LearningType getLearningType() const;

	private:
		const ParameterGroup* m_parameters = nullptr;
		LearningType m_learningType = LearningType::ImageEnhancement;
	};

	class RIGELLEARNING_API TrainingPipelineParameters : public ConstTrainingPipelineParameters
	{
	public:
		TrainingPipelineParameters(ParameterGroup& parameters, Object* owner, LearningType learningType);
		~TrainingPipelineParameters();

		void setModelName(const String& name);
		void setNetworkType(LearningNetworkType type);
		void setEpoch(int epoch);
		void setBatchSize(int batchSize);
		void setTrainRatioPercent(int percent);
		void setValidationCycle(TrainingValidationCycleType cycle);
		void setLoadLastCheckpoint(bool enabled);
		void setLastCheckpointPath(const String& path);
		void setCheckpointSaveDirectory(const String& directory);
		void setCheckpointSaveCycle(TrainingSaveCycleType cycle);
		void setModelSaveDirectory(const String& directory);
		void setModelSaveCycle(TrainingSaveCycleType cycle);
		void setSaveModelAsFp16(bool enabled);
		void setLearningRatePreset(TrainingLearningRateType preset);
		void setUseOptimizerScheduler(bool enabled);
		void setOptimizerScheduleStepPreset(TrainingOptimizerScheduleStepType preset);
		void setOptimizerScheduleGammaPreset(TrainingOptimizerScheduleGammaType preset);
		void setOptimizerWeightDecayPreset(TrainingOptimizerWeightDecayType preset);
		void setUseWarmup(bool enabled);
		void setWarmupEpochs(int epochs);
		void setUseSplitIntoPatches(bool enabled);
		void setImagePatchSizePreset(TrainingImagePatchSizeType preset);

		void updateParameterVisibility();

	protected:
		ParameterGroup& parameters();
		void notifyChanged(bool updateVisibility = false);

	private:
		Object* m_owner = nullptr;
	};
}
