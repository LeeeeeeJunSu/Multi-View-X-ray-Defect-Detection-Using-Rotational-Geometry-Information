#pragma once
#include "RigelAnalysis/RgBlobMap.h"
#include "RigelAnalysis/RgFeatureDetectionResultDataObject.h"

namespace rg
{
	enum class BlobFeatureAvailability
	{
		Unknown,
		Known
	};

	enum class BlobFeatureGroup : uint
	{
		None = 0,
		Shape = 1,
		Statistics = 2
	};

	rgPointerDeclaration(PipelineBlobMap2DDataObject);

	class RIGELANALYSIS_API PipelineBlobMap2DDataObject : public PipelineFeatureDetectionResult2DDataObject
	{
	public:
		using Self = PipelineBlobMap2DDataObject;
		using Pointer = PipelineBlobMap2DDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineBlobMap2DDataObject);

	public:
		static const String& DataType();

		~PipelineBlobMap2DDataObject() override;

		BlobMap2Ptr getBlobMap() const;
		void setBlobMap(BlobMap2Ptr blobMap);
		BlobFeatureAvailability getFeatureAvailability() const;
		BlobFeatureGroup getAvailableFeatures() const;
		void setAvailableFeatures(BlobFeatureGroup features);
		bool hasFeature(BlobFeatureGroup feature) const;

	protected:
		PipelineBlobMap2DDataObject();

	private:
		BlobMap2Ptr m_blobMap;
		BlobFeatureAvailability m_featureAvailability;
		BlobFeatureGroup m_availableFeatures;
	};
}
