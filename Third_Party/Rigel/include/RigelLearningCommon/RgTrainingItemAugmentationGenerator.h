#pragma once
#include "RgDataAugmentationSpec.h"
#include "RgTrainingItem.h"
#include <random>
#include <vector>

namespace rg
{
	rgPointerDeclaration(TrainingItemAugmentationGenerator);
	rgPointerDeclaration(ImageEnhancementTrainingItemAugmentationGenerator);

	class RIGELLEARNINGCOMMON_API TrainingItemAugmentationOptions
	{
	public:
		TrainingItemAugmentationOptions();
		~TrainingItemAugmentationOptions();

	public:
		int AugmentationPercent = 0;
		bool HorizontalFlip = false;
		bool VerticalFlip = false;
		bool UseTranslation = false;
		RgVec2f TranslationPercent = rgVec2f(0.0f, 0.0f);
		bool UseRotation = false;
		float RotationDegree = 0.0f;
		bool UseScale = false;
		float ScalePercent = 0.0f;
		bool UseIntensityGain = false;
		float IntensityGainPercent = 0.0f;
		bool UseIntensityBias = false;
		float IntensityBiasPercent = 0.0f;
		bool UseNoise = false;
		float NoiseStdPercent = 0.0f;
		float InputIntensityRange = 1.0f;
		bool UseFixedRandomSeed = false;
		uint RandomSeed = 0;
	};

	class RIGELLEARNINGCOMMON_API TrainingItemAugmentationGenerator : public rg::Object
	{
	public:
		using Self = TrainingItemAugmentationGenerator;
		rgClassNameMacro(TrainingItemAugmentationGenerator);

	public:
		~TrainingItemAugmentationGenerator() override;

		void setOptions(const rg::TrainingItemAugmentationOptions& options);
		const rg::TrainingItemAugmentationOptions& getOptions() const;

		void generate(
			const rg::TrainingItem::Collection& source_items,
			const RgSize2u& image_size,
			uint first_item_index,
			rg::TrainingItem::Collection& output_items) const;
		void generate(
			const rg::TrainingItem::Collection& source_items,
			const std::vector<RgSize2u>& image_sizes,
			uint first_item_index,
			rg::TrainingItem::Collection& output_items) const;

	protected:
		TrainingItemAugmentationGenerator();

		virtual bool supportsItem(rg::TrainingItemConstPtr item) const;
		virtual rg::TrainingItemPtr cloneTrainingItemForAugmentation(rg::TrainingItemConstPtr item) const = 0;

	private:
		rg::DataAugmentationSpec createRandomSpec(const RgSize2u& image_size, std::mt19937& rng) const;
		bool hasAugmentationPotential() const;

	private:
		rg::TrainingItemAugmentationOptions m_options;
	};

	class RIGELLEARNINGCOMMON_API ImageEnhancementTrainingItemAugmentationGenerator : public TrainingItemAugmentationGenerator
	{
	public:
		using Self = ImageEnhancementTrainingItemAugmentationGenerator;
		using SuperClass = TrainingItemAugmentationGenerator;
		rgNewMacro(Self);
		rgClassNameMacro(ImageEnhancementTrainingItemAugmentationGenerator);

	public:
		~ImageEnhancementTrainingItemAugmentationGenerator() override;

	protected:
		ImageEnhancementTrainingItemAugmentationGenerator();

		bool supportsItem(rg::TrainingItemConstPtr item) const override;
		rg::TrainingItemPtr cloneTrainingItemForAugmentation(rg::TrainingItemConstPtr item) const override;
	};

	RIGELLEARNINGCOMMON_API DataAugmentationSpec createPreviewAugmentationSpec(
		const TrainingItemAugmentationOptions& options,
		const RgSize2u& image_size);
}
