#pragma once

/**
 * @file RigelQaAll.h
 * @brief RigelQa의 상세 공개 헤더를 한 번에 포함한다.
 * @ingroup Qa
 * @details 대표 헤더의 transitive include와 문서 생성에 사용하며 상세 헤더는 직접 필요한 배포 dependency만 포함한다.
 */

#include "RgQaValues.h"
#include "RgQaCapabilityCatalog.h"
#include "RgQaRecipeExecutionDefinition.h"
#include "RgQaRecipeRunSession.h"
#include "RgQaExecutionBridge.h"
#include "RgQaResultProcessor.h"
#include "RgQaRecipeRunner.h"
#include "RgQaRunRecordRepository.h"
#include "RgQaComparableSeries.h"
#include "RgQaRunQuery.h"
#include "RgQaMonitorQuery.h"
#include "RgQaBaseline.h"
#include "RgQaBaselineRepository.h"
#include "RgQaRuleDefinition.h"
#include "RgQaRuleEvaluator.h"
#include "RgQaRuleEvaluationService.h"
#include "RgQaPlanAutomation.h"
