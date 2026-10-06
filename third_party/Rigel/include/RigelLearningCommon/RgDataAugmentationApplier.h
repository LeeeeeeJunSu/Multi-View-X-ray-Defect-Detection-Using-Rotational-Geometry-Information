#pragma once
#include "RgDataAugmentation.h"
#include "RgTrainingItem.h"

namespace rg
{
	struct DataAugmentationSample
	{
		TrainingItemPtr TrainingItem;
		BufferedImage2Ptr InputImage;
		BufferedImage2Ptr LabelImage;
		RgImageRegion2u InputValidRegion;
		RgImageRegion2u LabelValidRegion;
	};

	struct DataAugmentationApplyResult
	{
		TrainingItemPtr EffectiveTrainingItem;
		BufferedImage2Ptr InputImage;
		BufferedImage2Ptr LabelImage;
		RgImageRegion2u InputValidRegion;
		RgImageRegion2u LabelValidRegion;
	};

	RIGELLEARNINGCOMMON_API DataAugmentationApplyResult rgApplyDataAugmentationToSample(
		const DataAugmentationSample& sample,
		LearningType learning_type);
}
