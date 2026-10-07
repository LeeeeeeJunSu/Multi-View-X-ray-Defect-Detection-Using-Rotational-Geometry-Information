#pragma once

/**
 * @file RigelPipelineUI.h
 * @brief RigelPipelineUI public API를 한 번에 포함하는 대표 헤더이다.
 * @ingroup Pipeline
 *
 * 외부 클라이언트는 JobEditor, ToolWorkspace, Tool display renderer, ImageProcessingJobEditor
 * API가 필요할 때 가능한 한 이 헤더를 포함한다.
 */

#include "Rigel/RgLibraryDef.h"
#include "RigelCore/RigelCore.h"
#include "RigelAnalysis/RigelAnalysis.h"
#include "RigelUI/RigelUI.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelImageProcessing/RigelImageProcessing.h"
#include "RigelLearning/RigelLearning.h"
#include "RigelRegistration/RigelRegistration.h"
#include "RigelViz/RigelViz.h"

#ifdef RIGELPIPELINEUI_EXPORTS
#	define RIGELPIPELINEUI_API __declspec(dllexport)
#else
#	define RIGELPIPELINEUI_API __declspec(dllimport)
#	ifndef __RIGELPIPELINEUI_LINKAGE__
#	define __RIGELPIPELINEUI_LINKAGE__
__RG_LINK_LIBRARY__("RigelPipelineUI")
#	endif
#endif

#if defined(RIGELPIPELINEUI_SUPPRESS_DEPRECATED) || defined(RIGELPIPELINEUI_EXPORTS)
#	define RIGELPIPELINEUI_DEPRECATED(message)
#elif defined(_MSC_VER)
#	define RIGELPIPELINEUI_DEPRECATED(message) __declspec(deprecated(message))
#else
#	define RIGELPIPELINEUI_DEPRECATED(message) [[deprecated(message)]]
#endif

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(Command);
		rgPointerDeclaration(JobEditorPanel);
		rgPointerDeclaration(JobEditorWindow);
		rgPointerDeclaration(JobReportPanel);
		rgPointerDeclaration(ImageProcessingJobEditorPanel);
		rgPointerDeclaration(ImageProcessingJobEditorWindow);
		rgPointerDeclaration(ToolDisplayRenderer);
		rgPointerDeclaration(ToolListPanel);
		rgPointerDeclaration(ToolPanelTabsControl);
		rgPointerDeclaration(ToolUiService);
		rgPointerDeclaration(ToolWorkspace);
		rgPointerDeclaration(ToolWorkspacePopupHost);
	}
}

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelPipelineUIAll.h"
#endif
