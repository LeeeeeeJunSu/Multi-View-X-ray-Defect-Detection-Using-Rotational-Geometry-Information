#pragma once

#include "RgRadApi.h"
#include "RigelCore/RigelCore.h"
#include "RgRadDef.h"
#include "RgThreeDGeometry.h"
#include "RigelCore/RgPoint.hpp"
#include "RigelCore/RgSize.hpp"
#include "RigelCore/RgVector.hpp"
#include "RigelPipeline/RgPipelineApi.h"
#include "RigelPipeline/RgPipelineDataObject.h"

namespace rg
{
	namespace rad
	{
		struct GeometryInputEntrySnapshot
		{
			String StableId;
			String FileName;
			bool Enabled = true;
			std::string ContentSha256;
			size_t ProjectionCount = 0;
		};

		struct AnalyzedGeometrySnapshot
		{
			String StableId;
			String FileName;
			std::vector<GeometryParameter> Parameters;
		};

		struct ProjectedPointPairSnapshot
		{
			RgPoint2f ReferencePoint;
			RgPoint2f TargetPoint;
			float DistanceMm = 0.0f;
		};

		struct GeometryPairAnalysisSnapshot
		{
			String ReferenceStableId;
			String TargetStableId;
			size_t ReferenceIndex = 0;
			size_t TargetIndex = 0;
			double OverallMismatchMm = 0.0;
			std::vector<double> PerProjectionMismatchMm;
			std::vector<double> PerVirtualPointMismatchMm;
			std::vector<std::vector<ProjectedPointPairSnapshot>>
				PerProjectionPointPairs;
		};

		struct GeometryAnalysisSnapshot
		{
			String InputFingerprint;
			String GeometryConventionName = L"DicomBasedCoord";
			String AnalyzerVersion = L"radgeometrics-bpm-v1";
			RgSize2u ProjectionImageSize{ 1000, 1000 };
			RgVec2f DetectorSpacingMm{ 0.1f, 0.1f };
			std::vector<GeometryInputEntrySnapshot> InputEntries;
			std::vector<AnalyzedGeometrySnapshot> AnalyzedGeometries;
			std::vector<String> AnalyzedStableIds;
			double OverallMismatchMm = 0.0;
			std::vector<RgPoint3f> VirtualPoints;
			std::vector<GeometryPairAnalysisSnapshot> Pairs;
		};

		rgPointerDeclaration(GeometryReproducibilityAnalysisResult);

		class RIGELRAD_API GeometryReproducibilityAnalysisResult
			: public PipelineDataObject
		{
		public:
			using Self = GeometryReproducibilityAnalysisResult;
			using Pointer = GeometryReproducibilityAnalysisResultPtr;
			rgNewMacro(Self);
			rgClassNameMacro(GeometryReproducibilityAnalysisResult);

			~GeometryReproducibilityAnalysisResult() override;

			void setSnapshot(
				std::shared_ptr<const GeometryAnalysisSnapshot> snapshot);
			std::shared_ptr<const GeometryAnalysisSnapshot>
				getSnapshot() const;

		protected:
			GeometryReproducibilityAnalysisResult();

		private:
			std::shared_ptr<const GeometryAnalysisSnapshot> m_snapshot;
		};
	}
}
