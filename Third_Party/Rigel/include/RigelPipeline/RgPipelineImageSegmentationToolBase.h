#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include <memory>

namespace rg
{
	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineImage2DSegmentationToolBase : public PipelineTool
	{
	public:
		using Self = PipelineImage2DSegmentationToolBase;
		using Pointer = std::shared_ptr<PipelineImage2DSegmentationToolBase>;

	public:
		~PipelineImage2DSegmentationToolBase() override;

		void setInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getInputImage() const;
		RgImage2bPtr getOutputSegmentation() const;

	protected:
		PipelineImage2DSegmentationToolBase();
	};

	using Image2DSegmentationToolBase = PipelineImage2DSegmentationToolBase;
}
