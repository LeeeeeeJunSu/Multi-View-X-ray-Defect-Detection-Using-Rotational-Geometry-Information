#pragma once

/**
 * @file RigelUI.h
 * @brief RigelUI 모듈의 export 설정과 주요 공개 타입 전방선언을 제공하는 경량 대표 헤더이다.
 *
 * 전체 공개 API 편의 include가 필요하면 RigelUIAll.h를 사용한다.
 */

#include "Rigel/RgLibraryDef.h"
#include "RigelCore/RigelCore.h"

#ifdef RIGELUI_EXPORTS
#	define RIGELUI_API __declspec(dllexport)
#else
#	define RIGELUI_API __declspec(dllimport)
#	ifndef __RIGELUI_LINKAGE__
#	define __RIGELUI_LINKAGE__
__RG_LINK_LIBRARY__("RigelUI")
#	endif
#endif

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DAdornerLayer);
		rgPointerDeclaration(D2DButton);
		rgPointerDeclaration(D2DChart);
		rgPointerDeclaration(D2DCheckBox);
		rgPointerDeclaration(D2DComboBox);
		rgPointerDeclaration(D2DComboDropDownList);
		rgPointerDeclaration(D2DConnectionCanvas);
		rgPointerDeclaration(D2DContextMenu);
		rgPointerDeclaration(D2DContextMenuControl);
		rgPointerDeclaration(D2DControl);
		rgPointerDeclaration(D2DDescriptionPane);
		rgPointerDeclaration(D2DFilePathEdit);
		rgPointerDeclaration(D2DFocusManager);
		rgPointerDeclaration(D2DForm);
		rgPointerDeclaration(D2DGroupBox);
		rgPointerDeclaration(D2DGridControl);
		rgPointerDeclaration(D2DHwndHost);
		rgPointerDeclaration(D2DIconButton);
		rgPointerDeclaration(D2DInputInteractor);
		rgPointerDeclaration(D2DItemList);
		rgPointerDeclaration(D2DLabel);
		rgPointerDeclaration(D2DListControl);
		rgPointerDeclaration(D2DMessageBoxArea);
		rgPointerDeclaration(D2DNativeChildWindowControl);
		rgPointerDeclaration(D2DNativeWindowSlot);
		rgPointerDeclaration(D2DNumericEdit);
		rgPointerDeclaration(D2DOutlineList);
		rgPointerDeclaration(D2DParameterGrid);
		rgPointerDeclaration(D2DPixelMapControl);
		rgPointerDeclaration(D2DPixelMapEditor);
		rgPointerDeclaration(D2DPopupHost);
		rgPointerDeclaration(D2DPopupService);
		rgPointerDeclaration(D2DRootView);
		rgPointerDeclaration(D2DSlider);
		rgPointerDeclaration(D2DSpinDragBox);
		rgPointerDeclaration(D2DTabControl);
		rgPointerDeclaration(D2DTextBox);
		rgPointerDeclaration(D2DThumbnailControl);
		rgPointerDeclaration(D2DThumbnailSource);
		rgPointerDeclaration(D2DTooltipPopupControl);
		rgPointerDeclaration(D2DTooltipService);
		rgPointerDeclaration(D2DToolBar);
		rgPointerDeclaration(D2DToolBarIconList);
		rgPointerDeclaration(D2DWindow);
	}
}

#if !defined(RIGEL_INTERNAL_BUILD)
#include "RigelUIAll.h"
#endif
