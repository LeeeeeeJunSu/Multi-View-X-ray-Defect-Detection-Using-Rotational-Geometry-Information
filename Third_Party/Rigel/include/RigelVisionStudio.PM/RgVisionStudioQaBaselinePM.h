#pragma once
#include "RigelVisionStudio/RgVisionStudioQaBaseline.h"
#include <set>

namespace rg { namespace rvs {
/** @brief 기준 후보와 명시 승인 의도를 UI 수명 동안 소유한다. @ingroup Pipeline */
class RIGELVISIONSTUDIO_PM_API StudioQaBaselinePM final {
public:
    explicit StudioQaBaselinePM(std::shared_ptr<StudioQaMonitorTool> tool);
    ~StudioQaBaselinePM();
    /** @brief 적용 조회와 저장소 세대를 동기화한다. */
    void sync(std::shared_ptr<const QaMonitorQueryResult> source,std::uint64_t generation,StudioQaMonitorReference reference);
    /** @brief 화면 snapshot이 현재 것일 때만 후보를 토글한다. */
    bool toggleRun(const std::string& id,const std::shared_ptr<const QaMonitorQueryResult>& expected);
    const std::set<std::string>& selected() const {return selected_;}
    void clearCandidates();
    void openReview() {visible_=true;}
    void closeView() {visible_=false;}
    bool visible() const {return visible_;}
    /** @brief 전체 정의/source 열을 명시 선택한다. 충돌 정의는 거절한다. */
    bool toggleMetric(const QaMonitorColumnKey& column);
    const std::vector<QaMonitorColumnKey>& metrics() const {return metrics_;}
    bool setMinimum(std::size_t minimum);
    std::size_t minimum() const {return minimum_;}
    void preview();
    /** @brief 선택 기록의 모든 정확한 항목을 계산하며 충돌 정의는 별도로 남긴다. */
    void previewAll();
    /** @return 선택 기록에서 발견된 원본 열이다. */
    std::vector<QaMonitorColumnKey> availableMetrics() const;
    /** @return 자동 미리보기에서 제외한 정의 충돌 열이다. */
    const std::set<std::string>& conflictingMetrics() const {return conflicts_;}
    /** @brief 저장 중이 아닐 때 작성 상태를 초기화한다. */
    bool resetDraft();
    /** @brief 통계를 다시 확인해야 할 때 승인 포함 선택만 해제한다. */
    void clearApproval();
    bool saving() const {return bool(saveTicket_);}
    bool toggleApproval(const std::string& id);
    const std::set<std::string>& approvedItems() const {return items_;}
    bool approve(std::string name,std::string by,std::string reason);
    void list();
    bool poll();
    void shutdown();
    const std::shared_ptr<const StudioQaBaselinePreview>& previewValue() const {return preview_;}
    const std::shared_ptr<const StudioQaBaselineCatalog>& catalog() const {return catalog_;}
    const StudioQaMonitorTicketSnapshot& saveResult() const {return save_;}
    const std::string& reason() const {return reason_;}
    std::size_t removedCount() const {return removed_;}
    bool pending() const {return bool(previewTicket_)||bool(saveTicket_);}
    /** @return 재시도에도 보존하는 승인 identity. */ const std::string& approvalId() const {return intent_.baselineId;}
    /** @brief 원래 감사의 exact source와 제외 사유를 출력한다. */ static std::string auditEvidence(const QaBaselinePreview& preview);
private:
    void invalidate();
    std::weak_ptr<StudioQaMonitorTool> tool_;
    std::shared_ptr<const QaMonitorQueryResult> source_;
    std::uint64_t generation_=0;
    StudioQaMonitorReference reference_;
    std::set<std::string> selected_,items_;
    std::vector<QaMonitorColumnKey> metrics_;
    std::size_t minimum_=2,removed_=0;
    bool visible_=false;
    std::shared_ptr<StudioQaMonitorTicket> previewTicket_,saveTicket_,listTicket_;
    std::shared_ptr<const StudioQaBaselinePreview> preview_;
    std::shared_ptr<const StudioQaBaselineCatalog> catalog_;
    StudioQaMonitorTicketSnapshot save_;
    QaBaselineApprovalSpec intent_;
    std::set<std::string> intentItems_;
    std::string reason_;
    std::set<std::string> conflicts_;
    std::uint64_t editRevision_=0,saveRevision_=0;
};
} }
