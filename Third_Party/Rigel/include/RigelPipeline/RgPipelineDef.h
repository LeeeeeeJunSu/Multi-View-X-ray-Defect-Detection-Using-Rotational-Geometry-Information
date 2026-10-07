#pragma once

namespace rg
{
	enum class PipelineImageStorageKind
	{
		Memory,
		File
	};

	enum class PipelineImage2DFileType
	{
		Raw8U,
		Raw16S,
		Raw16U,
		Raw32S,
		Raw32U,
		Raw32F,
		RawRGBA,
		RawRGB,
		Dicom,
		Tiff,
		Png,
		Bmp,
		Jpg
	};

	enum class Image2DSourceLoadingMode
	{
		LoadIntoMemory,
		LazyLoad
	};

	enum class Image2DSourceInputMode
	{
		ImageFile,
		ImageFolder
	};

	enum class Image2DSourceUsage
	{
		IndependentImages = 0,
		Sequence = 1
	};

	enum class Image2DSourceFileType
	{
		Raw,
		Dicom,
		Tiff,
		Png,
		Bmp,
		Jpg
	};

	enum class Image2DSourcePixelFormat
	{
		UInt8 = static_cast<int>(PipelineImage2DFileType::Raw8U),
		Int16 = static_cast<int>(PipelineImage2DFileType::Raw16S),
		UInt16 = static_cast<int>(PipelineImage2DFileType::Raw16U),
		Int32 = static_cast<int>(PipelineImage2DFileType::Raw32S),
		UInt32 = static_cast<int>(PipelineImage2DFileType::Raw32U),
		Float32 = static_cast<int>(PipelineImage2DFileType::Raw32F),
		RGBA = static_cast<int>(PipelineImage2DFileType::RawRGBA),
		RGB = static_cast<int>(PipelineImage2DFileType::RawRGB)
	};
}
