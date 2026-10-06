#pragma once
#include "RigelCore/RgThreadSync.h"
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelLearningCommon/RgLearningParam.h"
#include "RigelLearningCommon/RgTrainingResult.h"
#include "RigelLearningCommon/RgTrainingStatistics.h"

RIGELLEARNING_API void rgInitLearning();
RIGELLEARNING_API void rgExitLearning();
RIGELLEARNING_API bool rgLearningInitialized();

RIGELLEARNING_API void rgTraining(
	rg::LearningParamConstPtr param,
	const rg::Win32Event* stop_handle = nullptr,
	rg::TrainingIterationCallbackType train_iteration_callback = nullptr,
	rg::TrainingIterationCallbackType validate_iteration_callback = nullptr,
	rg::TrainingEpochCallbackType training_epoch_callback = nullptr,
	rg::TrainingEpochCallbackType validation_summary_callback = nullptr,
	rg::TrainingLogCallbackType training_log_callback = nullptr
);

RIGELLEARNING_API void rgSaveInferenceModel(
	rg::LearningType type, 
	const rg::String& ckpt_path, 
	const rg::String& model_path,
	bool save_as_fp16 = false,
	rg::LearningNetworkType network_type = rg::LearningNetworkType::Default
);

RIGELLEARNING_API void rgConvertInferenceModelToFloat16(
	const rg::String& src_model_path,
	const rg::String& dst_model_path
);

RIGELLEARNING_API rg::InferenceInType rgCreateImageEnhanceInferenceInput(rg::BufferedImage2Ptr inputImg);
RIGELLEARNING_API rg::InferenceInType rgCreateImageEnhanceInferenceInput(rg::BufferedImage<2>* inputImg);
RIGELLEARNING_API rg::InferenceInType rgCreateImageEnhanceInferenceInput(rg::Collection<rg::BufferedImage2Ptr> inputImgs);
RIGELLEARNING_API rg::InferenceInType rgCreateImageEnhanceInferenceInput(rg::Collection<rg::BufferedImage<2>*> inputImgs);

RIGELLEARNING_API rg::Collection<rg::BufferedImage2Ptr> rgGetImageEnhanceInferenceOutputs(const rg::InferenceOutType& outputs);
RIGELLEARNING_API rg::Collection<rg::BufferedImage2Ptr> rgGetImageEnhanceTrainingImages(const rg::TrainingResultPtr& result);
