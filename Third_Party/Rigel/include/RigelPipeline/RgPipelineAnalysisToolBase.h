#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include <memory>
#include <vector>

namespace rg
{
	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineImage2DAnalysisToolBase : public PipelineTool
	{
	public:
		using Self = PipelineImage2DAnalysisToolBase;
		using Pointer = std::shared_ptr<PipelineImage2DAnalysisToolBase>;

	public:
		~PipelineImage2DAnalysisToolBase() override;

		void setInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getInputImage() const;

	protected:
		PipelineImage2DAnalysisToolBase();

		void initializeImage2DAnalysisInputTerminal(const String& inputId = "image");
		void initializeRequiredFixedBoxRegionPolicy(const std::vector<PipelineInputRegionSlot>& slots);
	};

	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineImagePair2DAnalysisToolBase : public PipelineTool
	{
	public:
		using Self = PipelineImagePair2DAnalysisToolBase;
		using Pointer = std::shared_ptr<PipelineImagePair2DAnalysisToolBase>;

	public:
		~PipelineImagePair2DAnalysisToolBase() override;

		void setInputImages(BufferedImage2Ptr firstImage, BufferedImage2Ptr secondImage);
		void setFirstInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getFirstInputImage() const;
		void setSecondInputImage(BufferedImage2Ptr image);
		BufferedImage2Ptr getSecondInputImage() const;

	protected:
		PipelineImagePair2DAnalysisToolBase();

		void initializeImagePair2DAnalysisInputTerminals(
			const String& firstInputId = "firstImage",
			const String& secondInputId = "secondImage");
		void initializeRequiredFixedBoxRegionPolicy(const std::vector<PipelineInputRegionSlot>& slots);
	};

	using Image2DAnalysisToolBase = PipelineImage2DAnalysisToolBase;
	using ImagePair2DAnalysisToolBase = PipelineImagePair2DAnalysisToolBase;
}
