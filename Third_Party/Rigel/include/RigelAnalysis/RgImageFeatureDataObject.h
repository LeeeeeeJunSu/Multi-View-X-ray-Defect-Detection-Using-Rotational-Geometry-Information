#pragma once
#include "RigelAnalysis/RgFeatureDetectionResultDataObject.h"
#include "RigelAnalysis/RgFeatureDetector.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineFeaturePointCollection2DDataObject);

	class RIGELANALYSIS_API PipelineFeaturePointCollection2DDataObject : public PipelineFeatureDetectionResult2DDataObject
	{
	public:
		using Self = PipelineFeaturePointCollection2DDataObject;
		using Pointer = PipelineFeaturePointCollection2DDataObjectPtr;
		using FeatureList = std::vector<FeaturePoint<2>>;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineFeaturePointCollection2DDataObject);

	public:
		static const String& DataType();

		~PipelineFeaturePointCollection2DDataObject() override;

		const FeatureList& getFeatures() const;
		void setFeatures(FeatureList features);

	protected:
		PipelineFeaturePointCollection2DDataObject();

	private:
		FeatureList m_features;
	};
}
