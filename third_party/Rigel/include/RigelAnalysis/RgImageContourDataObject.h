#pragma once
#include "RigelAnalysis/RgContour.h"
#include "RigelAnalysis/RgFeatureDetectionResultDataObject.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineContourCollection2DDataObject);

	class RIGELANALYSIS_API PipelineContourCollection2DDataObject : public PipelineFeatureDetectionResult2DDataObject
	{
	public:
		using Self = PipelineContourCollection2DDataObject;
		using Pointer = PipelineContourCollection2DDataObjectPtr;
		using ContourList = std::vector<ContourPtr>;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineContourCollection2DDataObject);

	public:
		static const String& DataType();

		~PipelineContourCollection2DDataObject() override;

		const ContourList& getContours() const;
		void setContours(ContourList contours);

	protected:
		PipelineContourCollection2DDataObject();

	private:
		ContourList m_contours;
	};
}
