#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgBpcAnalyzer.h"

namespace rg
{
	rgPointerDeclaration(PipelineImage2DProviderDataObject);
	rgPointerDeclaration(BpcTool);
	rgPointerDeclaration(BpcToolFactory);

	class RIGELANALYSIS_API BpcTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = BpcTool;
		using Pointer = BpcToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(BpcTool);

		~BpcTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setImageProvider(PipelineImage2DProviderDataObjectPtr provider);
		PipelineImage2DProviderDataObjectPtr getImageProvider() const;
		void setFlat50ImageIndex(int index);
		int getFlat50ImageIndex() const;
		void setOffsetImageIndex(int index);
		int getOffsetImageIndex() const;
		void setLagImageIndex(int index);
		int getLagImageIndex() const;
		void setOverRespondingRatio(float ratio);
		float getOverRespondingRatio() const;
		void setUnderRespondingRatio(float ratio);
		float getUnderRespondingRatio() const;
		void setDeadPixelRatio(float ratio);
		float getDeadPixelRatio() const;
		void setLaggingRatio(float ratio);
		float getLaggingRatio() const;
		void setMinBadLineLength(int length);
		int getMinBadLineLength() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the bad pixel map export file path (*.bpm).
		///
		/// When the path is not empty, the analyzed bad pixel map is exported to the file
		/// after a successful run. Leave empty to skip the export.

		void setBadPixelMapExportFile(const String& fileName);
		const String& getBadPixelMapExportFile() const;

		/**
		 * @brief 마지막 실행의 Bad Pixel 분석 결과를 반환한다.
		 * @return Bad Pixel 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		BpcAnalysisResultPtr getBpcResult() const;

		rgPipelineToolDefaultSerialization(BpcTool);

	protected:
		BpcTool();
	};

	class RIGELANALYSIS_API BpcToolFactory : public PipelineToolFactory
	{
	public:
		using Self = BpcToolFactory;
		using Pointer = BpcToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(BpcToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~BpcToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		BpcToolFactory();
	};
}

rgRegisterSerializableClass(rg::BpcTool, rg::PipelineTool, 0);
