#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DBlobTool);
	rgPointerDeclaration(Image2DBlobToolFactory);

	class RIGELANALYSIS_API Image2DBlobTool : public PipelineTool
	{
	public:
		using Self = Image2DBlobTool;
		using Pointer = Image2DBlobToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBlobTool);

	public:
		~Image2DBlobTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMinElementCount(int count);
		int getMinElementCount() const;
		void setConnectivity(PixelConnectivityType connectivity);
		PixelConnectivityType getConnectivity() const;

		void setShapeFeaturesEnabled(bool enabled);
		bool getShapeFeaturesEnabled() const;
		void setStatisticsFeaturesEnabled(bool enabled);
		bool getStatisticsFeaturesEnabled() const;
		void setContourFeaturesEnabled(bool enabled);
		bool getContourFeaturesEnabled() const;
		void setIncludeHoles(bool includeHoles);
		bool getIncludeHoles() const;
		void setApproximateSimple(bool approximateSimple);
		bool getApproximateSimple() const;

		BlobMap2Ptr getBlobMap() const;
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DBlobTool);

	protected:
		Image2DBlobTool();
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

	private:
		void updateParameterVisibility();
		BlobMap2Ptr m_blobMap;
	};

	class RIGELANALYSIS_API Image2DBlobToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DBlobToolFactory;
		using Pointer = Image2DBlobToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DBlobToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DBlobToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DBlobToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DBlobTool, rg::PipelineTool, 1);
