#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelAnalysis/RgImageWatershedSegmentation.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	enum class Image2DWatershedSegmentationMode
	{
		Distance,
		Marker
	};

	rgPointerDeclaration(Image2DWatershedSegmentationTool);
	rgPointerDeclaration(Image2DWatershedSegmentationToolFactory);

	class RIGELANALYSIS_API Image2DWatershedSegmentationTool : public PipelineTool
	{
	public:
		using Self = Image2DWatershedSegmentationTool;
		using Pointer = Image2DWatershedSegmentationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DWatershedSegmentationTool);

	public:
		~Image2DWatershedSegmentationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

		void setMode(Image2DWatershedSegmentationMode mode);
		Image2DWatershedSegmentationMode getMode() const;
		void setConnectivity(PixelConnectivityType connectivity);
		PixelConnectivityType getConnectivity() const;
		void setMaskThreshold(float threshold);
		float getMaskThreshold() const;
		void setMaxIterations(int count);
		int getMaxIterations() const;
		void setMarkerRadius(const RgSize2u& radius);
		RgSize2u getMarkerRadius() const;
		void setMarkerThreshold(float threshold);
		float getMarkerThreshold() const;
		void setFloodMode(WatershedFloodMode mode);
		WatershedFloodMode getFloodMode() const;

		RgImage2usPtr getLabelImage() const;
		BlobMap2Ptr getBlobMap() const;
		void clearRuntimeResults();
		void updateModeParameterVisibility();

		rgPipelineToolDefaultSerialization(Image2DWatershedSegmentationTool);

	protected:
		Image2DWatershedSegmentationTool();
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

	private:
		RgImage2bPtr m_cachedMask;
		RgImage2bPtr m_cachedRegionMask;
		RgImage2fPtr m_cachedPriority;
		RgImage2usPtr m_cachedMarker;
		RgImage2bPtr m_distanceLabelImage;
		RgImage2usPtr m_labelImage;
		RgImage2uPtr m_uintLabelImage;
		BlobMap2Ptr m_blobMap;
	};

	class RIGELANALYSIS_API Image2DWatershedSegmentationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DWatershedSegmentationToolFactory;
		using Pointer = Image2DWatershedSegmentationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DWatershedSegmentationToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DWatershedSegmentationToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DWatershedSegmentationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DWatershedSegmentationTool, rg::PipelineTool, 0);
