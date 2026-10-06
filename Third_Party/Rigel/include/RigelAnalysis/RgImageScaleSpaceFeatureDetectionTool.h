#pragma once
#include "RigelAnalysis/RgImageFeatureDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	enum class ScaleSpaceFeatureDetectionAlgorithm
	{
		LoG,
		DoG,
		DoH
	};

	rgPointerDeclaration(Image2DScaleSpaceFeatureDetectionTool);
	rgPointerDeclaration(Image2DScaleSpaceFeatureDetectionToolFactory);

	class RIGELANALYSIS_API Image2DScaleSpaceFeatureDetectionTool : public PipelineTool
	{
	public:
		using Self = Image2DScaleSpaceFeatureDetectionTool;
		using Pointer = Image2DScaleSpaceFeatureDetectionToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DScaleSpaceFeatureDetectionTool);

	public:
		~Image2DScaleSpaceFeatureDetectionTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAlgorithm(ScaleSpaceFeatureDetectionAlgorithm algorithm);
		ScaleSpaceFeatureDetectionAlgorithm getAlgorithm() const;
		void setMinRadius(float radius);
		float getMinRadius() const;
		void setMaxRadius(float radius);
		float getMaxRadius() const;
		void setNumScales(int count);
		int getNumScales() const;
		void setResponseThreshold(float threshold);
		float getResponseThreshold() const;
		void setMaxFeatures(int count);
		int getMaxFeatures() const;
		void setFindBright(bool findBright);
		bool getFindBright() const;
		void setSubpixelRefinement(bool enabled);
		bool getSubpixelRefinement() const;
		void setSubpixelWindowSize(int size);
		int getSubpixelWindowSize() const;
		void setDoGSigmaRatio(float ratio);
		float getDoGSigmaRatio() const;
		void setMaskThreshold(float threshold);
		float getMaskThreshold() const;

		const std::vector<FeaturePoint<2>>& getFeatures() const;
		RgImage2fPtr getResponseImage() const;
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DScaleSpaceFeatureDetectionTool);

	protected:
		Image2DScaleSpaceFeatureDetectionTool();

	private:
		std::vector<FeaturePoint<2>> m_features;
		RgImage2bPtr m_cachedMask;
		RgImage2bPtr m_cachedRegionMask;
		RgImage2bPtr m_cachedCombinedMask;
		RgImage2fPtr m_responseImage;
	};

	class RIGELANALYSIS_API Image2DScaleSpaceFeatureDetectionToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DScaleSpaceFeatureDetectionToolFactory;
		using Pointer = Image2DScaleSpaceFeatureDetectionToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DScaleSpaceFeatureDetectionToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DScaleSpaceFeatureDetectionToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DScaleSpaceFeatureDetectionToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DScaleSpaceFeatureDetectionTool, rg::PipelineTool, 0);
