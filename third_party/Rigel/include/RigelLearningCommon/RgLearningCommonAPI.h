#pragma once
#include "RgLearningDef.h"
#include "RgLearningImageAdjustment.h"
#include "RgLearningImageAdjustParam.h"
#include "RgLearningParam.h"
#include "RgTrainingImageAdjustment.h"
#include <vector>

RIGELLEARNINGCOMMON_API rg::String rgLearningTypeAsString(rg::LearningType type);
RIGELLEARNINGCOMMON_API rg::String rgLearningNetworkTypeAsString(rg::LearningNetworkType type);

RIGELLEARNINGCOMMON_API rg::LearningNetworkType rgGetDefaultLearningNetworkType(rg::LearningType type);
RIGELLEARNINGCOMMON_API rg::LearningNetworkType rgResolveLearningNetworkType(rg::LearningType type, rg::LearningNetworkType network_type);
RIGELLEARNINGCOMMON_API bool rgIsCompatibleLearningNetworkType(rg::LearningType type, rg::LearningNetworkType network_type);
RIGELLEARNINGCOMMON_API void rgGetCompatibleLearningNetworkTypes(rg::LearningType type, std::vector<rg::LearningNetworkType>& network_types);

RIGELLEARNINGCOMMON_API rg::LearningImageAdjustParamPtr rgCreateImageEnhanceAdjustDefaultParam();
RIGELLEARNINGCOMMON_API rg::LearningImageAdjustPipeline rgCreateImageEnhanceAdjustPipeline(
	rg::LearningImageAdjustParamConstPtr param = nullptr,
	rg::TransformBasePtr<2, 2> transform = nullptr);
RIGELLEARNINGCOMMON_API rg::TrainingImageAdjustPipeline rgCreateImageEnhanceTrainingAdjustPipeline(
	rg::LearningParamConstPtr param = nullptr,
	rg::TransformBasePtr<2, 2> transform = nullptr,
	rg::TransformTargetType transform_target = rg::TransformTargetType::Label);
