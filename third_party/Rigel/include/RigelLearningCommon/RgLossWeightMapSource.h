#pragma once
#include "RgLearningDef.h"
#include "RigelCore/RgCollection.hpp"
#include "RigelCore/RgImage.h"
#include "RigelCore/RgImageRegion.hpp"
#include <vector>

namespace rg
{
	rgPointerDeclaration(DataAugmentationPipeline);
	rgPointerDeclaration(LossWeightMapSource);
	rgPointerDeclaration(LabelImageLossWeightMapSource);
	rgPointerDeclaration(RegionLossWeightMapSource);
	rgPointerDeclaration(ImageLossWeightMapSource);
	class ImageLabelTrainingItem;
	class Win32Event;

	class RIGELLEARNINGCOMMON_API LossWeightMapSource : public rg::Object
	{
	public:
		using Self = LossWeightMapSource;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgClassNameMacro(LossWeightMapSource);

	public:
		virtual ~LossWeightMapSource() {}
		virtual bool empty() const = 0;
		virtual Pointer copy() const = 0;

		virtual Pointer transformRegistration(
			rg::TransformBasePtr<2, 2> transform,
			const RgSize2u& image_size) const;
		virtual Pointer transform(const rg::DataAugmentationPipeline* pipeline, const RgSize2u& image_size, const RgImageRegion2u& valid_region) const = 0;
		virtual std::vector<float> createPatchLossWeightBuffer(const RgImageRegion2u& valid_region, const RgImageRegion2u& patch_region, const RgSize2u& patch_size, float bg_weight) const = 0;

	public:
		RgImage2fPtr createPatchLossWeightImage(RgMemType memtype, const RgImageRegion2u& valid_region, const RgImageRegion2u& patch_region, const RgSize2u& patch_size, float bg_weight, int devid = 0) const;
		std::vector<float> createLossWeightBuffer(const RgSize2u& image_size, float bg_weight) const;
		RgImage2fPtr createLossWeightImage(RgMemType memtype, const RgSize2u& image_size, float bg_weight, int devid = 0) const;
	};

	class RIGELLEARNINGCOMMON_API LabelImageLossWeightMapSource : public LossWeightMapSource
	{
	public:
		using Self = LabelImageLossWeightMapSource;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = LossWeightMapSource;
		rgClassNameMacro(LabelImageLossWeightMapSource);

	public:
		LossWeightMapSource::Pointer transformRegistration(
			rg::TransformBasePtr<2, 2> transform,
			const RgSize2u& image_size) const override;
		LossWeightMapSource::Pointer transform(
			const rg::DataAugmentationPipeline* pipeline,
			const RgSize2u& image_size,
			const RgImageRegion2u& valid_region) const override;
		std::vector<float> createPatchLossWeightBuffer(
			const RgImageRegion2u& valid_region,
			const RgImageRegion2u& patch_region,
			const RgSize2u& patch_size,
			float bg_weight) const override;
		virtual std::vector<float> createLabelLossWeightBuffer(
			BufferedImage2Ptr transformed_label,
			const RgImageRegion2u& valid_region,
			float background_weight,
			const Win32Event* stop_event = nullptr) const = 0;
	};

	RIGELLEARNINGCOMMON_API std::vector<float> rgCreateLabelLossWeightMapBuffer(
		const ImageLabelTrainingItem* item,
		BufferedImage2Ptr transformed_label,
		const RgImageRegion2u& valid_region,
		float background_weight,
		const Win32Event* stop_event = nullptr);

	struct LossWeightRegion
	{
		RgImageRegion2u Region;
		float Weight = 1.0f;

		bool operator==(const LossWeightRegion& other) const { return Region == other.Region && Weight == other.Weight; }
		bool operator!=(const LossWeightRegion& other) const { return !(*this == other); }
	};
	using LossWeightRegionColl = rg::Collection<LossWeightRegion>;

	class RIGELLEARNINGCOMMON_API RegionLossWeightMapSource : public LossWeightMapSource
	{
	public:
		using Self = RegionLossWeightMapSource;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = LossWeightMapSource;
		rgClassNameMacro(RegionLossWeightMapSource);
		rgNewMacro(Self);

	public:
		bool empty() const override;
		LossWeightMapSource::Pointer copy() const override;
		LossWeightMapSource::Pointer transform(const rg::DataAugmentationPipeline* pipeline, const RgSize2u& image_size, const RgImageRegion2u& valid_region) const override;
		std::vector<float> createPatchLossWeightBuffer(const RgImageRegion2u& valid_region, const RgImageRegion2u& patch_region, const RgSize2u& patch_size, float bg_weight) const override;

		__declspec(property(get = getRegions)) LossWeightRegionColl& Regions;
		const LossWeightRegionColl& getRegions() const { return m_regions; }
		LossWeightRegionColl& getRegions() { return m_regions; }

	private:
		LossWeightRegionColl m_regions;
	};



	class RIGELLEARNINGCOMMON_API ImageLossWeightMapSource : public LossWeightMapSource
	{
	public:
		using Self = ImageLossWeightMapSource;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = LossWeightMapSource;
		rgClassNameMacro(ImageLossWeightMapSource);
		rgNewMacro(Self);

	public:
		bool empty() const override;
		LossWeightMapSource::Pointer copy() const override;
		LossWeightMapSource::Pointer transform(const rg::DataAugmentationPipeline* pipeline, const RgSize2u& image_size, const RgImageRegion2u& valid_region) const override;
		std::vector<float> createPatchLossWeightBuffer(const RgImageRegion2u& valid_region, const RgImageRegion2u& patch_region, const RgSize2u& patch_size, float bg_weight) const override;

		__declspec(property(get = getWeightMapImage, put = setWeightMapImage)) RgImage2fPtr WeightMapImage;
		RgImage2fPtr getWeightMapImage() const { return m_weight_map_image; }
		void setWeightMapImage(RgImage2fPtr image) { m_weight_map_image = image; }

	private:
		RgImage2fPtr m_weight_map_image;
	};
}
