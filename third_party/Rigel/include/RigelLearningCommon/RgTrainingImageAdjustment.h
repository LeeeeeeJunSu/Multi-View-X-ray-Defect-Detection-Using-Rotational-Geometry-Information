#pragma once
#include "RgTrainingDataAdjustment.h"
#include "RgLearningImageAdjustment.h"

namespace rg
{
	rgPointerDeclaration(TrainingImageAdjustment);
	class RIGELLEARNINGCOMMON_API TrainingImageAdjustment : public rg::TrainingDataAdjustment
	{
	public:
		using Self = TrainingImageAdjustment;
		using Pointer = std::shared_ptr<Self>;		
		using ImageType = rg::BufferedImage<2>;
		using ImageTypePtr = std::shared_ptr<ImageType>;
		rgNewVariadicMacro(Self);

	public:
		explicit TrainingImageAdjustment(rg::LearningImageAdjustmentPtr input_img_adj, rg::LearningImageAdjustmentPtr label_img_adj);

	public:
		std::tuple<ImageTypePtr, ImageTypePtr> transformImages(ImageType* input_in, ImageType* label_in) const;
		std::tuple<ImageTypePtr, ImageTypePtr> transformImages_inverse(ImageType* input_in, ImageType* label_in) const;
	private:
		using TrainingDataAdjustment::transform;
		using TrainingDataAdjustment::transform_inverse;
	};



	class RIGELLEARNINGCOMMON_API TrainingImageAdjustPipeline : public rg::Collection<rg::TrainingImageAdjustmentPtr>
	{
	public:
		using ImageType = rg::TrainingImageAdjustment::ImageType;
		using ImageTypePtr = rg::TrainingImageAdjustment::ImageTypePtr;

	public:
		std::tuple<ImageTypePtr, ImageTypePtr> transformImages(ImageType* input_in, ImageType* label_in) const;
		std::tuple<ImageTypePtr, ImageTypePtr> transformImages_inverse(ImageType* input_in, ImageType* label_in) const;
	};
}
