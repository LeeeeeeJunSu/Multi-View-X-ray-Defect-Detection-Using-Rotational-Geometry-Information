#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DSeparateTouchingBlobsTool);
	rgPointerDeclaration(Image2DSeparateTouchingBlobsToolFactory);

	class RIGELANALYSIS_API Image2DSeparateTouchingBlobsTool : public PipelineTool
	{
	public:
		using Self = Image2DSeparateTouchingBlobsTool;
		using Pointer = Image2DSeparateTouchingBlobsToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSeparateTouchingBlobsTool);

	public:
		~Image2DSeparateTouchingBlobsTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setHDepth(float value);
		float getHDepth() const;
		void setConnectivity(PixelConnectivityType value);
		PixelConnectivityType getConnectivity() const;
		void setMinElementCount(int value);
		int getMinElementCount() const;
		void setMaskThreshold(float value);
		float getMaskThreshold() const;
		void setFillHoles(bool value);
		bool getFillHoles() const;

		BlobMap2Ptr getBlobMap() const;
		RgImage2usPtr getLabelImage() const;
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DSeparateTouchingBlobsTool);

	protected:
		Image2DSeparateTouchingBlobsTool();

	private:
		RgImage2bPtr m_cachedBinaryMask;
		RgImage2bPtr m_cachedRegionMask;
		RgImage2usPtr m_cachedLabelImage;
		BlobMap2Ptr m_blobMap;
		RgImage2usPtr m_labelImage;
	};

	class RIGELANALYSIS_API Image2DSeparateTouchingBlobsToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DSeparateTouchingBlobsToolFactory;
		using Pointer = Image2DSeparateTouchingBlobsToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSeparateTouchingBlobsToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DSeparateTouchingBlobsToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DSeparateTouchingBlobsToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DSeparateTouchingBlobsTool, rg::PipelineTool, 0);
