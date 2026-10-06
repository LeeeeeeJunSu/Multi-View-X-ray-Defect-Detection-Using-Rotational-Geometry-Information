#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelAnalysis/RgImageRegionGrowing.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	enum class Image2DRegionGrowingMode
	{
		ConnectedThreshold,
		NeighborhoodConnected,
		ConfidenceConnected
	};

	rgPointerDeclaration(Image2DRegionGrowingTool);
	rgPointerDeclaration(Image2DRegionGrowingToolFactory);

	class RIGELANALYSIS_API Image2DRegionGrowingTool : public PipelineTool
	{
	public:
		using Self = Image2DRegionGrowingTool;
		using Pointer = Image2DRegionGrowingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRegionGrowingTool);

	public:
		~Image2DRegionGrowingTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

		void setMode(Image2DRegionGrowingMode mode);
		Image2DRegionGrowingMode getMode() const;
		void setConnectivity(PixelConnectivityType connectivity);
		PixelConnectivityType getConnectivity() const;
		void setMaxIterations(int count);
		int getMaxIterations() const;
		void setBoundingMaskThreshold(float threshold);
		float getBoundingMaskThreshold() const;
		void setLower(float value);
		float getLower() const;
		void setUpper(float value);
		float getUpper() const;
		void setNeighborhoodRadius(int radius);
		int getNeighborhoodRadius() const;
		void setMultiplier(float multiplier);
		float getMultiplier() const;
		void setNumberOfIterations(int count);
		int getNumberOfIterations() const;
		void setInitialNeighborhoodRadius(int radius);
		int getInitialNeighborhoodRadius() const;

		RgImage2bPtr getLabelImage() const;
		BlobMap2Ptr getBlobMap() const;
		void clearRuntimeResults();
		void updateModeParameterVisibility();

		rgPipelineToolDefaultSerialization(Image2DRegionGrowingTool);

	protected:
		Image2DRegionGrowingTool();
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

	private:
		RgImage2bPtr m_cachedMarker;
		RgImage2bPtr m_cachedBoundingMask;
		RgImage2bPtr m_cachedRegionMask;
		RgImage2bPtr m_effectiveBoundingMask;
		RgImage2bPtr m_labelImage;
		RgImage2uPtr m_uintLabelImage;
		BlobMap2Ptr m_blobMap;
	};

	class RIGELANALYSIS_API Image2DRegionGrowingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DRegionGrowingToolFactory;
		using Pointer = Image2DRegionGrowingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRegionGrowingToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DRegionGrowingToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DRegionGrowingToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DRegionGrowingTool, rg::PipelineTool, 0);
