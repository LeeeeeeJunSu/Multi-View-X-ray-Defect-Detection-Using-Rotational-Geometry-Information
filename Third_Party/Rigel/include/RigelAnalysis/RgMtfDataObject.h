#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelAnalysis/RgMtf.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	rgPointerDeclaration(MtfDataObject);

	class RIGELANALYSIS_API MtfDataObject : public PipelineDataObject
	{
	public:
		using Self = MtfDataObject;
		using Pointer = MtfDataObjectPtr;
		rgNewMacro(Self);
		rgClassNameMacro(MtfDataObject);

	public:
		static const String& DataType();
		~MtfDataObject() override;

		void setMtf(MtfPtr mtf);
		MtfPtr getMtf() const;
		PipelineCurve1DDataObjectPtr toCurve1D() const;

	protected:
		MtfDataObject();

	private:
		MtfPtr m_mtf;
	};
}
