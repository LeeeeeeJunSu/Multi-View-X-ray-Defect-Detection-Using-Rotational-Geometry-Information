#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelAnalysis/RgNps.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	rgPointerDeclaration(NpsDataObject);

	class RIGELANALYSIS_API NpsDataObject : public PipelineDataObject
	{
	public:
		using Self = NpsDataObject;
		using Pointer = NpsDataObjectPtr;
		rgNewMacro(Self);
		rgClassNameMacro(NpsDataObject);

	public:
		static const String& DataType();
		~NpsDataObject() override;

		void setNps(NpsPtr nps);
		NpsPtr getNps() const;
		PipelineCurve1DDataObjectPtr toCurve1D() const;

	protected:
		NpsDataObject();

	private:
		NpsPtr m_nps;
	};
}
