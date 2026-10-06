#pragma once
#include "RgLearningDataAdjustment.h"
#include "RigelCore/RgCollection.hpp"

namespace rg
{
	rgPointerDeclaration(LearningImageAdjustment);
	class RIGELLEARNINGCOMMON_API LearningImageAdjustment : public LearningDataAdjustment
	{
	public:
		using ImageType = rg::BufferedImage<2>;
		using ImageTypePtr = std::shared_ptr<ImageType>;

	public:
		virtual ImageTypePtr transformImage(ImageType* inputImg) const = 0;
		virtual ImageTypePtr transformImage_inverse(ImageType* inputImg) const = 0;

	private:
		DataTypePtr transform(DataType* input) const final;
		DataTypePtr transform_inverse(DataType* input) const final;
	};



	class RIGELLEARNINGCOMMON_API LearningImageAdjustPipeline : public rg::Collection<LearningImageAdjustmentPtr>
	{
	public:
		using ImageType = rg::LearningImageAdjustment::ImageType;
		using ImageTypePtr = rg::LearningImageAdjustment::ImageTypePtr;

	public:
		ImageTypePtr transform(ImageType* input) const;
		ImageTypePtr transform_inverse(ImageType* input) const;
	};
}
