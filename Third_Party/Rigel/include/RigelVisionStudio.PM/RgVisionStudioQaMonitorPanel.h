#pragma once
#include "RigelUI/RgD2DStringResolver.h"
#include "RgVisionStudioQaMonitorTable.h"
#include "RgVisionStudioQaMonitorDetail.h"
#include "RgVisionStudioQaBaselinePM.h"
#include "RgVisionStudioQaRuleSetPM.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelVisionStudio/RgVisionStudioQaMonitor.h"
#include "RigelVisionStudio/RgVisionStudioApplication.h"

namespace rg { namespace rvs {
/** @brief UI thread에서 비동기 조회와 참조 후보의 수명을 관리한다.
 * @details 활성 상태에서 poll을 호출하고 Editor 종료 시 close한다. worker는 이 PM을 호출하지 않는다.
 * @ingroup Pipeline */
class RIGELVISIONSTUDIO_PM_API StudioQaMonitorPM final {
public:
    /** @brief 이전 영속 값이 유효할 때 명령으로 참조를 적용하는 host callback. */
    using ReferenceCommit = std::function<bool(const String&, const StudioQaMonitorReference&)>;
    /** @param tool 해당 Editor의 Tool. @param commit 참조 명령 경계. */
    StudioQaMonitorPM(std::shared_ptr<StudioQaMonitorTool> tool, ReferenceCommit commit);
    /** @brief 공유 저장소를 닫지 않고 Editor의 소유 상태만 해제한다. */ ~StudioQaMonitorPM();
    /** @param active 활성 패널이면 true. 활성화 후 호출자가 poll로 즉시 갱신한다. */ void activate(bool active);
    /** @return 표시할 snapshot이 변경됐으면 true. 비활성 패널은 조회하지 않는다. */ bool poll();
    /** @brief Editor 수명을 종료하고 늦은 후보를 폐기한다. */ void close();
    /** @param path 사용자가 편집한 UTF-8 측정 package 경로. */ void setReferencePath(std::string path);
    /** @return PM 내부 편집 경로 참조. 이후 intent/poll로 내용이 바뀔 수 있으며 PM 수명 동안만 유효하다. */ const std::string& referencePath() const;
    /** @brief 현재 경로를 확인하고 유효한 완료만 commit callback에 전달한다. */ void freezeReference();
    /** @brief 연결 저장소를 읽기 전용으로 조회한다. */ void query();
    /** @param filters Run 필터. @param context 평가 context. @param statuses 저장 종합 판정. @return 적용 성공. */
    bool apply(QaRunQueryFilterSpec filters,QaMonitorPlanContext context,std::vector<QaMonitorStatus> statuses);
    /** @return UI thread 전용 표 projection. 변경 후 displayChanged를 호출한다. */ StudioQaMonitorTable& table();
    /** @return 현재 상세 projection. */ const StudioQaMonitorDetail& detail() const;
    /** @param run Run UUID. @param column canonical 열. @param expected 표시 snapshot. @return 유효한 셀 여부. */
    bool openCell(std::string run,std::string column,const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @brief 요약 셀을 선택한다. metric 명령 선택과 Tool 선택을 분리한다. */
    bool openTool(std::string run,std::string column,const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @brief 명시적 디버그 요청으로 선택 Run 원본을 생성한다. @param expected 표시 snapshot. @return 요청 수락 여부. */
    bool openDebug(const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @param column canonical 열. @param expected 표시 snapshot. @return 유효한 열 여부. */
    bool openTrend(std::string column,const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @return 독립적인 기준 후보와 승인 상태. */ StudioQaBaselinePM& baseline();
    StudioQaRuleSetPM& rules();
    /** @brief 상세와 선택을 닫는다. */ void closeDetail();
    /** @param debounce 폭 변경이면 지연 저장. */ void displayChanged(bool debounce=false);
    /** @param reset 손상 설정 명시 초기화. */ void saveDisplay(bool reset=false);
    /** @return 입력/저장 진단. */ const std::string& displayReason() const;
    /** @return PM 내부 연결 snapshot 참조. 이후 poll로 갱신되며 PM 수명 동안만 유효하다. */ const StudioQaMonitorConnectionSnapshot& connection() const;
    /** @return PM 내부 결과 snapshot 참조. 이후 intent/poll로 갱신된다. 장기 보존하려면 복사한다. */ const StudioQaMonitorTicketSnapshot& result() const;
    /** @return PM 내부 진단 코드 참조. 이후 intent/poll로 갱신되며 PM 수명 동안만 유효하다. */ const std::string& referenceReason() const;
private:
    struct State;
    std::unique_ptr<State> state_;
};
/** @brief 앱 시작 시 공개 Tool UI contribution에 최소 Monitor 패널을 등록한다.
 * @param application 명령을 소유하는 앱 controller의 weak 참조.
 * @param strings RVS 도메인의 번역 resolver. 기본값은 영문 fallback을 사용한다. @ingroup Pipeline */
RIGELVISIONSTUDIO_PM_API void RegisterStudioQaMonitorPanels(std::weak_ptr<StudioApplicationController> application,
    pipelineui::D2DStringResolver strings = {},
    std::function<bool(pipelineui::D2DControlPtr,pipelineui::D2DControlPtr)> popup = {});
/** @brief 표시 중인 QA 기준선 대화상자가 앱 단축키보다 입력을 우선 처리해야 하는지 반환한다. */
RIGELVISIONSTUDIO_PM_API bool HasStudioQaBaselineModal(const pipelineui::D2DControlPtr& root);
/** @brief 상위 앱에서 전달한 Tab/Escape를 QA 대화상자 범위 안에서 처리한다. */
RIGELVISIONSTUDIO_PM_API bool RouteStudioQaBaselineModalKey(const pipelineui::D2DControlPtr& root, WPARAM key, bool shift);
} }
