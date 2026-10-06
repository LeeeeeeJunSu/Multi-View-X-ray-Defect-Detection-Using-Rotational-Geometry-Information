#pragma once

#include "RigelLearningCommon/RgTrainingItemAugmentationGenerator.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	rgPointerDeclaration(Image2DTrainingAugmentationDataObject);

	class RIGELLEARNING_API Image2DTrainingAugmentationDataObject : public PipelineDataObject
	{
	public:
		using Self = Image2DTrainingAugmentationDataObject;
		using Pointer = Image2DTrainingAugmentationDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DTrainingAugmentationDataObject);

	public:
		~Image2DTrainingAugmentationDataObject() override;

		static const String& DataType();

		void setOptions(const TrainingItemAugmentationOptions& options);
		const TrainingItemAugmentationOptions& getOptions() const;

		void setTrainingItems(const TrainingItem::Collection& items);
		const TrainingItem::Collection& getTrainingItems() const;
		TrainingItem::Collection& getTrainingItems();
		bool empty() const;
		uint size() const;

	protected:
		Image2DTrainingAugmentationDataObject();

	private:
		TrainingItemAugmentationOptions m_options;
		TrainingItem::Collection m_trainingItems;
	};
}
