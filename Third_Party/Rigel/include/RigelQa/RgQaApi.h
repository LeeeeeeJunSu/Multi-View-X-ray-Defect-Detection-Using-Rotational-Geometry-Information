#pragma once

/**
 * @file RgQaApi.h
 * @brief RigelQa DLL export와 자동 링크 경계를 정의한다.
 * @ingroup Qa
 */

#include "Rigel/RgLibraryDef.h"

#ifdef RIGELQA_EXPORTS
/**
 * @brief RigelQa 공개 심벌의 DLL export/import 지정자이다.
 * @ingroup Qa
 */
#	define RIGELQA_API __declspec(dllexport)
#else
/**
 * @brief RigelQa 공개 심벌의 DLL export/import 지정자이다.
 * @ingroup Qa
 */
#	define RIGELQA_API __declspec(dllimport)
#	ifndef __RIGELQA_LINKAGE__
#	define __RIGELQA_LINKAGE__
__RG_LINK_LIBRARY__("RigelQa")
#	endif
#endif
