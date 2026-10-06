#pragma once

#include "RgPipelineDef.h"
#include "RgPipelineImageItemMetadata.h"
#include <cereal/types/memory.hpp>

namespace rg
{
	rgPointerDeclaration(PipelineImage2DItemDescriptor);

	/**
	 * @brief Image2D Provider 항목을 pixel I/O 없이 조회하기 위한 불변 descriptor 값 객체이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineImage2DItemDescriptor : public Object
	{
	public:
		using Self = PipelineImage2DItemDescriptor;
		using Pointer = PipelineImage2DItemDescriptorPtr;
		using ConstPointer = PipelineImage2DItemDescriptorConstPtr;
		using SuperClass = Object;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineImage2DItemDescriptor);

	public:
		~PipelineImage2DItemDescriptor() override;

		PipelineImageStorageKind getStorageKind() const;
		void setStorageKind(PipelineImageStorageKind storageKind);

		PipelineImage2DItemMetadataConstPtr getMetadata() const;
		void setMetadata(PipelineImage2DItemMetadataPtr metadata);

		bool hasFileType() const;
		PipelineImage2DFileType getFileType() const;
		void setFileType(PipelineImage2DFileType fileType);
		void clearFileType();

		bool hasSize() const;
		const RgSize2u& getSize() const;
		void setSize(const RgSize2u& size);
		void clearSize();

		bool hasSpacing() const;
		const RgVec2f& getSpacing() const;
		void setSpacing(const RgVec2f& spacing);
		void clearSpacing();

		bool hasPixelFormat() const;
		ImageFormat getPixelFormat() const;
		void setPixelFormat(ImageFormat pixelFormat);
		void clearPixelFormat();

		const String& getIdentity() const;
		void setIdentity(const String& identity);

		Pointer copy() const;

	protected:
		friend class cereal::access;

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const;

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version);

		PipelineImage2DItemDescriptor();

	private:
		PipelineImageStorageKind m_storageKind;
		PipelineImage2DItemMetadataPtr m_metadata;
		PipelineImage2DFileType m_fileType;
		bool m_hasFileType;
		RgSize2u m_size;
		bool m_hasSize;
		RgVec2f m_spacing;
		bool m_hasSpacing;
		ImageFormat m_pixelFormat;
		bool m_hasPixelFormat;
		String m_identity;
	};
}

rgRegisterSerializableClass(rg::PipelineImage2DItemDescriptor, rg::Object, 0);
