#pragma once
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgArrayMap.hpp"
#include "RgLearningDef.h"

namespace rg
{
	/// @ingroup	LearningTypedef
	/// @brief      A collection of pointers to `rg::Object` that represents input data for a batch.
	using BatchInDataType = rg::Collection<rg::Object*>;

	/// @ingroup	LearningTypedef
	/// @brief      A collection of smart pointers (`rg::ObjectPtr`) to `rg::Object` that represents output 
	///             data for a batch.
	using BatchOutDataType = rg::Collection<rg::ObjectPtr>;

	/// @ingroup	LearningTypedef
	/// @brief      A map that associates input data keys (`rg::String`) to a collection of input objects 
	///             (`BatchInDataType`).
	using InferenceInType = rg::ArrayMap<rg::String, BatchInDataType>;

	/// @ingroup	LearningTypedef
	/// @brief      A map that associates output data keys (`rg::String`) to a collection of output objects 
	///             (`BatchOutDataType`).
	using InferenceOutType = rg::ArrayMap<rg::String, BatchOutDataType>;

	rgPointerDeclaration(TrainingResult);
	using TrainingIterationCallbackType = std::function<void(rg::TrainingResultPtr)>;

	rgPointerDeclaration(TrainingStatistics);
	using TrainingEpochCallbackType = std::function<void(rg::TrainingStatisticsPtr)>;

	using TrainingLogCallbackType = std::function<void(RgLogLevel, const rg::String&)>;

	rgPointerDeclaration(Tensor);
	using InputTensorType = rg::ArrayMap<rg::String, rg::TensorConstPtr>;
	using OutputTensorType = rg::ArrayMap<rg::String, rg::TensorPtr>;
}
