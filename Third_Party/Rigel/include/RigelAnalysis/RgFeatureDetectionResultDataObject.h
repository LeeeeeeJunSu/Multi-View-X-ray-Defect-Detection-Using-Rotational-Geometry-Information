#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	rgPointerDeclaration(PipelineFeatureDetectionResult2DDataObject);

	class RIGELANALYSIS_API PipelineFeatureDetectionResult2DDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineFeatureDetectionResult2DDataObject;
		using Pointer = PipelineFeatureDetectionResult2DDataObjectPtr;

		rgClassNameMacro(PipelineFeatureDetectionResult2DDataObject);

	public:
		static const String& DataType();

		~PipelineFeatureDetectionResult2DDataObject() override;

	protected:
		PipelineFeatureDetectionResult2DDataObject();
	};
}
