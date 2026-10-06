#pragma once
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelLearningCommon/RgTensor.h"
#include "RgInferenceEngineParam.h"

namespace rg
{
	rgPointerDeclaration(InferenceEngine);
	
	class RIGELLEARNING_API InferenceEngine : public rg::Object
	{
	public:
		using Self = InferenceEngine;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(InferenceEngine);
		rgNewMacro(Self);

		using ShapePredictFunc = std::function<rg::TensorShapeType(const rg::String&, const rg::InputTensorType&)>;

	public:
		InferenceEngine();
		virtual ~InferenceEngine();

	public:
		void setOutputShapePredictor(Self::ShapePredictFunc predictor);
		void initialize(rg::InferenceEngineParamConstPtr param);
		bool initialized() const;
		
		rg::OutputTensorType execute(const rg::InputTensorType& inputs) const;
		void destroy();
		void shrink() const;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}

#include "RigelLearningCommon/RgLearningImageAdjustment.h"
#include "RigelLearningCommon/RgLearningImageAdjustParam.h"

RIGELLEARNING_API rg::InferenceEngine::ShapePredictFunc rgGetImageEnhanceOutputShapePredictor();

RIGELLEARNING_API rg::InputTensorType rgCreateImageEnhanceInputTensor(
	rg::BufferedImage2Ptr inputImg,
	rg::LearningImageAdjustPipeline& pipeline,
	rg::LearningImageAdjustParamConstPtr param = nullptr
);

RIGELLEARNING_API rg::InputTensorType rgCreateImageEnhanceInputTensor(
	rg::BufferedImage<2>* inputImg,
	rg::LearningImageAdjustPipeline& pipeline,
	rg::LearningImageAdjustParamConstPtr param = nullptr
);

RIGELLEARNING_API rg::InputTensorType rgCreateImageEnhanceInputTensor(
	rg::Collection<rg::BufferedImage2Ptr> inputImgs,
	rg::LearningImageAdjustPipeline& pipeline,
	rg::LearningImageAdjustParamConstPtr param = nullptr
);

RIGELLEARNING_API rg::InputTensorType rgCreateImageEnhanceInputTensor(
	rg::Collection<rg::BufferedImage<2>*> inputImgs,
	rg::LearningImageAdjustPipeline& pipeline,
	rg::LearningImageAdjustParamConstPtr param = nullptr
);

RIGELLEARNING_API rg::Collection<rg::BufferedImage2Ptr> rgGetImageEnhanceOutputImages(
	rg::OutputTensorType output_tensor_map,
	const rg::LearningImageAdjustPipeline* pipeline = nullptr
);
