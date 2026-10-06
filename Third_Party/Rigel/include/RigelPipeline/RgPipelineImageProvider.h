#pragma once

#include "RgPipelineDef.h"
#include "RgPipelineImageItemDescriptor.h"
#include "RgPipelineImageDataObject.h"
#include "RigelCore/RgVariantHelper.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineImage2DProvider);

	struct RIGELPIPELINE_API PipelineImage2DFileEntry
	{
		String Path;
		PipelineImage2DFileType FileType = PipelineImage2DFileType::Png;
		RgSize2u Size = rgSize2u(0, 0);
		bool HasSize = false;
		RgVec2f Spacing = rgVec2f(1.0f, 1.0f);
		bool HasSpacing = false;
		PipelineImage2DItemMetadataPtr Metadata =
			PipelineImage2DItemMetadata::New();
	};

	RIGELPIPELINE_API bool getSupportedPipelineImage2DFileTypes(
		const String& extension, std::vector<PipelineImage2DFileType>& formats);
	RIGELPIPELINE_API bool inferPipelineImage2DFileType(
		const String& path, PipelineImage2DFileType& format);
	RIGELPIPELINE_API bool isSupportedPipelineImage2DFilePath(const String& path);
	RIGELPIPELINE_API bool isRawPipelineImage2DFileType(PipelineImage2DFileType fileType);
	RIGELPIPELINE_API ImagePixelTypeVariant getPipelineImage2DPixelTypeVariant(
		PipelineImage2DFileType fileType);
	RIGELPIPELINE_API ImageFormat getPipelineImage2DRawFormat(PipelineImage2DFileType fileType);

	class RIGELPIPELINE_API PipelineImage2DProvider
	{
	public:
		using Self = PipelineImage2DProvider;
		using Pointer = PipelineImage2DProviderPtr;

	public:
		virtual ~PipelineImage2DProvider();

		static Pointer NewMemory(
			PipelineImage2DDataObjectPtr entry,
			PipelineImage2DItemMetadataPtr metadata = nullptr);
		static Pointer NewMemory(
			const std::vector<PipelineImage2DDataObjectPtr>& entries,
			const std::vector<PipelineImage2DItemMetadataPtr>& metadata =
				std::vector<PipelineImage2DItemMetadataPtr>(),
			ImageInfo<3>::Pointer sequenceImageInfo = nullptr);
		static Pointer NewMemory(
			const std::vector<PipelineImage2DDataObjectPtr>& entries,
			const std::vector<PipelineImage2DItemMetadataPtr>& metadata,
			ImageInfo<3>::Pointer sequenceImageInfo,
			const PipelineImageSequenceDomainInfo& sequenceDomainInfo);
		static Pointer NewFile(const PipelineImage2DFileEntry& entry);
		static Pointer NewFile(const std::vector<PipelineImage2DFileEntry>& entries);
		static Pointer NewFile(
			const std::vector<PipelineImage2DFileEntry>& entries,
			ImageInfo<3>::Pointer sequenceImageInfo,
			const PipelineImageSequenceDomainInfo& sequenceDomainInfo);

		virtual size_t size() const = 0;
		virtual PipelineImage2DItemDescriptorPtr descriptor(size_t index) const = 0;
		virtual PipelineImage2DDataObjectPtr materialize(
			size_t index, RgMemType memType, int deviceId = 0) const = 0;
		virtual Pointer copy() const = 0;
		virtual ImageInfo<3>::Pointer getSequenceImageInfo() const = 0;
		virtual const PipelineImageSequenceDomainInfo& getSequenceDomainInfo() const = 0;
	};
}
