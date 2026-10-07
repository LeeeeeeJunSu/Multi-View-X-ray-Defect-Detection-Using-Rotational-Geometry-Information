#pragma once
#include "RgVisionStudioQaMonitor.h"
#include "RigelQa/RgQaPlanAutomation.h"

namespace rg { namespace rvs {
/** @brief 편집기가 지원하는 v1 경계 입력이다. */
struct StudioQaRuleSettings {
    bool Percent=false;
    QaRuleLimitDirection Direction=QaRuleLimitDirection::Upper;
    double FailLower=0,WarningLower=0,WarningUpper=0,FailUpper=0;
};
/** @brief core helper를 통한 설정 생성과 원본 Rule identity 보존을 담당한다. */
class RIGELVISIONSTUDIO_API StudioQaRuleEditor final {
public:
    static bool number(const std::string& text,double& value);
    static bool decode(const QaRuleDefinition& rule,StudioQaRuleSettings& value,std::string& reason);
    static std::shared_ptr<const QaRuleSettings> settings(const StudioQaRuleSettings& value);
    /** @brief 원본의 다음 revision을 만든다. 같은 draft 재편집에는 항상 원본을 넘긴다. */
    static std::shared_ptr<const QaRuleDefinition> replace(const QaRuleDefinition& original,const StudioQaRuleSettings& value,const std::vector<QaRuleInputBinding>& bindings,const QaRuleBaselineBinding* baseline);
};
/** @brief exact revision 목록의 소유 복사다. */
struct StudioQaRuleSetCatalog {std::vector<QaRuleSet> Items;std::vector<QaPlanRevision> Plans;std::string Root;};
/** @brief 공식 저장 없이 한 조건의 trusted 결과 또는 입력 실패를 보존한다. */
struct StudioQaRuleTrialCondition {std::string Id,Reason,Comparison;std::shared_ptr<const QaRuleEvaluationResult> Result;};
struct StudioQaRuleTrialRow {
    std::string RunId,ComparisonReason;
    std::vector<StudioQaRuleTrialCondition> Conditions;
    QaAggregateStatus Status=QaAggregateStatus::Incomplete;
    QaAggregateCoverage Coverage=QaAggregateCoverage::Partial;
    bool Comparable=false,Changed=false;
    std::size_t Added=0,Removed=0,ConditionChanges=0;
};
/** @brief 검증된 exact Plan 결과와 임시 조건을 stable ID로 비교한다. */
RIGELVISIONSTUDIO_API void compareStudioQaRuleTrial(StudioQaRuleTrialRow& row,const QaRuleSet& draft,const QaPlanRevision& plan,const QaEvaluationRecord& stored);
/** @brief draft와 조회 선택에 고정한 임시 평가다. 공식 EvaluationRecord가 아니다. */
struct StudioQaRuleTrial {
    std::string DraftDigest;std::vector<StudioQaRuleTrialRow> Rows;
    std::size_t Pass=0,Warning=0,Fail=0,Incomplete=0,Comparable=0,Changed=0,Unavailable=0;
};
} }
