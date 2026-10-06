#pragma once
#include "RigelCore/RgString.h"
#include <vector>

namespace rg
{
	enum class TrainingModelHistoryStatus
	{
		EmptyModelPath = 0,
		HistoryMissing,
		LoadFailed,
		ModelEntryMissing,
		Loaded
	};

	struct RIGELLEARNING_API TrainingModelHistoryMetric
	{
		String Name;
		bool HasTrainingMean = false;
		double TrainingMean = 0.0;
		bool HasValidationMean = false;
		double ValidationMean = 0.0;
	};

	struct RIGELLEARNING_API TrainingModelHistory
	{
		TrainingModelHistoryStatus Status = TrainingModelHistoryStatus::EmptyModelPath;
		String StatusMessage;
		String HistoryPath;
		String RequestedModelPath;
		String ModelPath;
		String CreatedAt;
		String LearningType;
		String NetworkType;
		String ModelName;
		size_t TrainingItemCount = 0;
		size_t ValidationItemCount = 0;
		double TrainingItemRatio = 0.0;
		double TrainingSourceItemRatio = 0.0;
		int RequestedEpochs = 0;
		int BatchSize = 0;
		size_t StartingTrainedEpochs = 0;
		size_t TrainedEpochs = 0;
		size_t EpochsTrainedInThisRun = 0;
		std::vector<TrainingModelHistoryMetric> Metrics;

		bool loaded() const;
	};

	RIGELLEARNING_API TrainingModelHistory rgLoadTrainingModelHistoryForModel(const String& modelPath);
}
