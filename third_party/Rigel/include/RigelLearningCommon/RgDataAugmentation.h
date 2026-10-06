#pragma once
#include "RgLearningDef.h"
#include "RgDataAugmentationSpec.h"
#include "RigelImageProcessing/RgImageFlipRotate.h"
#include "RigelImageProcessing/RgImageRandomNumGenerator.h"
#include "RigelImageProcessing/RgImageTransform.h"
#include "RigelImageProcessing/RgImageWarpAffine.h"
#include "RigelCore/RgFunctional.hpp"

namespace rg
{
	rgPointerDeclaration(DataAugmentation);
	class RIGELLEARNINGCOMMON_API DataAugmentation
	{
	public:
		using Self = DataAugmentation;
		using ImageType = rg::BufferedImage<2>;
		using ImageTypePtr = std::shared_ptr<ImageType>;
		using RegionType = RgImageRegion2u;
		enum Type { Geometry, Reflect, Intensity, Noise };

	protected:
		DataAugmentation(Self::Type type, const DataAugmentationSpec& spec);

	public:
		virtual ~DataAugmentation();

	public:
		__declspec(property(get = getAugmentationType)) Self::Type AugmentationType;
		__declspec(property(get = getAugmentationSpec)) const DataAugmentationSpec& AugmentationSpec;

		Self::Type getAugmentationType() const { return m_type; }
		const DataAugmentationSpec& getAugmentationSpec() const { return m_spec; }

		virtual ImageTypePtr execute(ImageType* inputImg) const = 0;
		virtual RgImageRegion2u execute(RgImageRegion2u region, const RgSize2u& image_size) const { return region; };
		
	private:
		const Self::Type m_type;
		const DataAugmentationSpec m_spec;
	};

	rgPointerDeclaration(DataAugmentationGeometry);
	class RIGELLEARNINGCOMMON_API DataAugmentationGeometry : public DataAugmentation
	{
	public:
		using Self = DataAugmentationGeometry;
		rgClassNameMacro(DataAugmentationGeometry);
		rgNewVariadicMacro(Self);

	public:
		DataAugmentationGeometry(const DataAugmentationSpec& spec);
		virtual ~DataAugmentationGeometry();

	public:
		ImageTypePtr execute(ImageType* inputImg) const final;
		RgImageRegion2u execute(RgImageRegion2u region, const RgSize2u& image_size) const final;
	};

	rgPointerDeclaration(DataAugmentationReflect);
	class RIGELLEARNINGCOMMON_API DataAugmentationReflect : public DataAugmentation
	{
	public:
		using Self = DataAugmentationReflect;
		rgClassNameMacro(DataAugmentationReflect);
		rgNewVariadicMacro(Self);

	public:
		DataAugmentationReflect(const DataAugmentationSpec& spec);
		virtual ~DataAugmentationReflect();

	public:
		ImageTypePtr execute(ImageType* inputImg) const final;
		RgImageRegion2u execute(RgImageRegion2u region, const RgSize2u& image_size) const final;

	private:
		bool m_horizontal_flip = false;
		bool m_vertical_flip = false;
	};

	rgPointerDeclaration(DataAugmentationIntensity);
	class RIGELLEARNINGCOMMON_API DataAugmentationIntensity : public DataAugmentation
	{
	public:
		using Self = DataAugmentationIntensity;
		rgClassNameMacro(DataAugmentationIntensity);
		rgNewVariadicMacro(Self);

	public:
		DataAugmentationIntensity(const DataAugmentationSpec& spec);
		virtual ~DataAugmentationIntensity();

	public:
		ImageTypePtr execute(ImageType* inputImg) const final;

	private:
		float m_intensity_gain = 1.0f;
		float m_intensity_bias = 0.0f;
	};

	rgPointerDeclaration(DataAugmentationNoise);
	class RIGELLEARNINGCOMMON_API DataAugmentationNoise : public DataAugmentation
	{
	public:
		using Self = DataAugmentationNoise;
		rgClassNameMacro(DataAugmentationNoise);
		rgNewVariadicMacro(Self);

	public:
		DataAugmentationNoise(const DataAugmentationSpec& spec);
		virtual ~DataAugmentationNoise();

	public:
		ImageTypePtr execute(ImageType* inputImg) const final;

	private:
		float m_noise_std = 0.0f;
	};

	rgPointerDeclaration(DataAugmentationPipeline);
	class RIGELLEARNINGCOMMON_API DataAugmentationPipeline : public rg::Collection<DataAugmentationPtr>
	{
	public:
		using ImageType = DataAugmentation::ImageType;
		using ImageTypePtr = DataAugmentation::ImageTypePtr;
		using RegionType = DataAugmentation::RegionType;

	public:
		ImageTypePtr execute(ImageType* inputImg) const;
		RegionType execute(RegionType region, const RgSize2u& image_size) const;
	};



	RIGELLEARNINGCOMMON_API DataAugmentationPipelinePtr rgCreateDataAugmentationPipeline(
		const DataAugmentationSpec& spec,
		TransformTargetType target);
}
