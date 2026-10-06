#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelAnalysis/RgDqeAnalyzer.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	rgPointerDeclaration(DqeDataObject);

	class RIGELANALYSIS_API DqeDataObject : public PipelineDataObject
	{
	public:
		using Self = DqeDataObject;
		using Pointer = DqeDataObjectPtr;
		rgNewMacro(Self);
		rgClassNameMacro(DqeDataObject);

	public:
		static const String& DataType();
		~DqeDataObject() override;

		void setDqe(DqeAnalysisResultPtr dqe);
		DqeAnalysisResultPtr getDqe() const;
		PipelineCurve1DDataObjectPtr toCurve1D() const;

	protected:
		DqeDataObject();

	private:
		DqeAnalysisResultPtr m_dqe;
	};
}
