#ifndef RIGEL_PIPELINE_HEADER_INCLUDED
#define RIGEL_PIPELINE_HEADER_INCLUDED

/**
 * @file RigelPipeline.h
 * @brief RigelPipeline 모듈의 공개 파이프라인 API를 한 번에 포함하는 대표 헤더이다.
 * @ingroup Pipeline
 */

#include "RigelPipeline/RgPipelineApi.h"

#include "RigelCore/RigelCore.h"
#include "RgPipelineDef.h"

namespace rg
{
	rgPointerDeclaration(PipelineDataObject);
	rgPointerDeclaration(PipelineCurve1DDataObject);
	rgPointerDeclaration(PipelineChartDataObject);
	rgPointerDeclaration(ToolDisplayPayload);
	rgPointerDeclaration(Image2DToolDisplayPayload);
	rgPointerDeclaration(Image3DToolDisplayPayload);
	rgPointerDeclaration(ChartToolDisplayPayload);
	rgPointerDeclaration(TableToolDisplayPayload);
	rgPointerDeclaration(PipelineToolGroup);
	rgPointerDeclaration(PipelineToolGroupPreset);
	rgPointerDeclaration(PipelineJob);
	rgPointerDeclaration(PipelineRecipe);
	rgPointerDeclaration(PipelineRunResult);
	rgPointerDeclaration(PipelineImage2DDataObject);
	rgPointerDeclaration(PipelineImage2DItemMetadata);
	rgPointerDeclaration(PipelineImage2DItemDescriptor);
	rgPointerDeclaration(PipelineImage2DProvider);
	rgPointerDeclaration(PipelineImage2DProviderDataObject);
	rgPointerDeclaration(PipelineImage3DDataObject);
	rgPointerDeclaration(PipelineGraphicDataObject);
	rgPointerDeclaration(PipelineParameterDataObject);
	rgPointerDeclaration(PipelineTerminal);
	rgPointerDeclaration(PipelineTool);
	rgPointerDeclaration(PipelineToolFactory);
	rgPointerDeclaration(PipelineToolModuleProvider);
	rgPointerDeclaration(PipelineToolRegistryBuilder);
	rgPointerDeclaration(PipelineToolRegistry);
	class JobEditorPolicy;
	class JobTemplate;
	rgPointerDeclaration(Image2DSourceTool);
	rgPointerDeclaration(Image3DFileSourceTool);
	rgPointerDeclaration(InputImage3DTool);
	rgPointerDeclaration(Image2DFileSinkTool);
	rgPointerDeclaration(Image3DFileSinkTool);
	rgPointerDeclaration(PipelineImage2DProcessingToolBase);
	rgPointerDeclaration(PipelineImage3DProcessingToolBase);
	rgPointerDeclaration(PipelineImage2DSegmentationToolBase);
	rgPointerDeclaration(PipelineImage2DAnalysisToolBase);
	rgPointerDeclaration(PipelineImagePair2DAnalysisToolBase);
}

namespace rg
{
	/**
	 * @brief 기본 제공 Pipeline Tool Factory들을 레지스트리에 등록한다.
	 * @param registry Tool Factory를 등록할 대상 레지스트리.
	 */
	RIGELPIPELINE_API void RegisterBuiltInPipelineTools(PipelineToolRegistryPtr registry);
}

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelPipelineAll.h"
#endif
