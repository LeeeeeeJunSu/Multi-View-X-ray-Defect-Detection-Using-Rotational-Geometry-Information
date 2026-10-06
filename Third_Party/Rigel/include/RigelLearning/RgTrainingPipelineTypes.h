#pragma once

namespace rg
{
	enum class TrainingLearningRateType
	{
		Fast = 0,
		Default = 1,
		Stable = 2,
		FineTuning1 = 3,
		FineTuning2 = 4
	};

	enum class TrainingOptimizerScheduleStepType
	{
		FiveEpochs = 0,
		TenEpochs = 1
	};

	enum class TrainingOptimizerScheduleGammaType
	{
		Half = 0,
		OneFifth = 1,
		OneTenth = 2
	};

	enum class TrainingOptimizerWeightDecayType
	{
		Default = 0,
		FineTuning1 = 1,
		FineTuning2 = 2
	};

	enum class TrainingImagePatchSizeType
	{
		Size256 = 0,
		Size512 = 1,
		Size768 = 2,
		Size1024 = 3
	};

	enum class TrainingValidationCycleType
	{
		Never = 0,
		EveryEpoch = 1,
		EveryFiveEpochs = 5
	};

	enum class TrainingSaveCycleType
	{
		AfterFinishing = 0,
		EveryEpoch = 1,
		EveryTwoEpochs = 2,
		EveryThreeEpochs = 3,
		EveryFourEpochs = 4,
		EveryFiveEpochs = 5
	};
}
