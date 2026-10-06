#pragma once

#include "RigelCore/RgThreadSync.h"
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelLearningCommon/RgLearningParam.h"
#include "RigelLearningCommon/RgTrainingResult.h"
#include "RigelLearningCommon/RgTrainingStatistics.h"

RIGELLEARNINGPYBINDER_API void rgInitLearningBinder();
RIGELLEARNINGPYBINDER_API void rgExitLearningBinder();
RIGELLEARNINGPYBINDER_API bool rgLearningBinderInitialized();

RIGELLEARNINGPYBINDER_API void rgTrainingEntrustPython(
	rg::LearningParamConstPtr param,
	const rg::Win32Event* stop_handle = nullptr,
	rg::TrainingIterationCallbackType cb_train_iter = nullptr,
	rg::TrainingIterationCallbackType cb_valid_iter = nullptr,
	rg::TrainingEpochCallbackType cb_train_epoch = nullptr,
	rg::TrainingEpochCallbackType cb_valid_summary = nullptr,
	rg::TrainingLogCallbackType cb_logging = nullptr
);

RIGELLEARNINGPYBINDER_API void rgSaveInferenceModelFromTorchCkeckpoint(
	rg::LearningType type,
	const rg::String& ckpt_path,
	const rg::String& model_path,
	bool save_as_fp16 = false,
	rg::LearningNetworkType network_type = rg::LearningNetworkType::Default
);

RIGELLEARNINGPYBINDER_API void rgConvertInferenceModelToFloat16EntrustPython(
	const rg::String& src_model_path,
	const rg::String& dst_model_path
);
