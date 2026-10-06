#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include <memory>

namespace rg
{
	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineImage2DProcessingToolBase : public PipelineTool
	{
	public:
		using Self = PipelineImage2DProcessingToolBase;
		using Pointer = std::shared_ptr<PipelineImage2DProcessingToolBase>;

	public:
		~PipelineImage2DProcessingToolBase() override;

		void setInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getInputImage() const;
		BufferedImage2Ptr getOutputImage() const;

	protected:
		PipelineImage2DProcessingToolBase();

		void initializeImage2DProcessingTerminals(
			const String& inputId = "image",
			const String& outputId = "image");
		void initializeOptionalVariableImage2DRegionPolicy();
	};

	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineImage3DProcessingToolBase : public PipelineTool
	{
	public:
		using Self = PipelineImage3DProcessingToolBase;
		using Pointer = std::shared_ptr<PipelineImage3DProcessingToolBase>;

	public:
		~PipelineImage3DProcessingToolBase() override;

		void setInputVolume(BufferedImage3Ptr volume);
		BufferedImage3Ptr getInputVolume() const;
		BufferedImage3Ptr getOutputVolume() const;

	protected:
		PipelineImage3DProcessingToolBase();

		void initializeImage3DProcessingTerminals(
			const String& inputId = "image",
			const String& outputId = "image");
	};

	using Image2DProcessingToolBase = PipelineImage2DProcessingToolBase;
	using Image3DProcessingToolBase = PipelineImage3DProcessingToolBase;
}
