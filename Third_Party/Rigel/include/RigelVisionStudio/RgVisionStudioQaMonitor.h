#pragma once
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolModuleProvider.h"
#include <chrono>
#include <functional>
#include <memory>

namespace rg { class QaMonitorQueryResult; class QaMonitorQuerySpec; struct QaMonitorColumnKey; class QaBaseline; class QaRuleSet; class QaPlanRevision; struct QaBaselineApprovalSpec; namespace rvs {
class StudioQaBaselinePreview; struct StudioQaBaselineCatalog; struct StudioQaRuleSetCatalog; struct StudioQaRuleTrial;
struct StudioQaPlanApproval; struct StudioQaPlanSelection;
struct StudioQaPlanRunRequest; struct StudioQaPlanRunState; struct StudioImage2DProviderItem; class StudioQaCapturedInput;
/** @brief 앱 전체가 공유하는 세 저장소의 UTF-8 경로다. @ingroup Pipeline */
struct StudioQaMonitorConnectionSpec {
    std::string RunRoot; ///< 검사 기록 경로.
    std::string BaselineRoot; ///< 기준 데이터 경로.
    std::string MonitoringRoot; ///< Plan과 평가 기록 경로.
};
/** @brief 읽기 전용 측정 package의 명시적으로 동결한 참조다. @ingroup Pipeline */
struct StudioQaMonitorReference {
    std::string Path; ///< UTF-8 package 경로.
    std::string Digest; ///< 공식 manifest의 소문자 SHA-256 digest.
    unsigned Version = 1; ///< manifest reader 계약 버전이며 현재는 1만 지원한다.
};
/** @brief 앱 공유 연결 상태다. @ingroup Pipeline */
enum class StudioQaMonitorConnectionState {
    Disconnected, ///< 저장소 연결 전 또는 명시적 해제 상태.
    Connecting, ///< worker가 연결을 준비한다.
    Connected, ///< 공유 bundle을 열었다.
    Failed, ///< 연결 실패이며 진단 코드가 제공된다.
    Stopped ///< 종료를 시작하여 새 요청을 거절한다.
};
/** @brief 비동기 작업의 완료 상태다. @ingroup Pipeline */
enum class StudioQaMonitorTicketStatus {
    Pending, ///< 대기 또는 실행 중이다.
    Succeeded, ///< 작업을 완료했다.
    Failed, ///< 진단 코드와 함께 실패했다.
    Canceled ///< 세대 변경 또는 종료로 결과를 폐기했다.
};
/** @brief 저장소나 worker 포인터 없이 복사되는 연결 상태다. @ingroup Pipeline */
struct StudioQaMonitorConnectionSnapshot {
    StudioQaMonitorConnectionState State = StudioQaMonitorConnectionState::Disconnected; ///< 연결 상태.
    std::uint64_t Generation = 0; ///< root 변경, 해제, 종료 시 무효화 세대.
    std::uint64_t Revision = 0; ///< 상태 표시 변경 횟수.
    StudioQaMonitorConnectionSpec Roots; ///< 마지막으로 요청한 경로.
    std::string ReasonCode; ///< 실패 코드 또는 빈 문자열.
};
/** @brief 조회 결과와 진단을 독립 소유하는 작업 snapshot이다. @ingroup Pipeline */
struct StudioQaMonitorTicketSnapshot {
    StudioQaMonitorTicketStatus Status = StudioQaMonitorTicketStatus::Pending; ///< 완료 상태.
    std::uint64_t Generation = 0; ///< 요청의 연결 세대.
    std::string ReasonCode; ///< 실패 코드 또는 빈 문자열.
    std::shared_ptr<const QaMonitorQueryResult> Result; ///< 성공 조회만 제공하는 불변 결과. 상세 접근은 RgQaMonitorQuery.h가 필요하다.
    StudioQaMonitorReference Reference; ///< 참조 확인 성공 시 제공하는 후보.
    std::shared_ptr<const StudioQaBaselinePreview> BaselinePreview; ///< 성공한 기준선 미리보기.
    std::shared_ptr<const StudioQaBaselineCatalog> Baselines; ///< 승인본 목록 복사.
    std::shared_ptr<const QaBaseline> ApprovedBaseline; ///< 명시 승인으로 저장한 기준선.
    std::shared_ptr<const StudioQaRuleSetCatalog> RuleSets; ///< exact RuleSet 목록.
    std::shared_ptr<const QaRuleSet> SavedRuleSet; ///< immutable 저장 결과.
    std::shared_ptr<const StudioQaRuleTrial> RuleTrial; ///< 임시 평가.
    std::shared_ptr<const QaPlanRevision> ApprovedPlan; ///< 명시 승인으로 저장한 exact Plan.
    std::shared_ptr<const StudioQaCapturedInput> CapturedInput;
    std::vector<std::string> PendingWorkIds;
    bool CommitStarted=false; ///< 쓰기 경계를 통과했으면 취소 대신 최종 결과를 기다린다.
    std::string StorageRoot; ///< 쓰기가 수행된 원래 저장소 경로.
};
class StudioQaMonitorSessionService;
class StudioQaMonitorViewStore;
class StudioQaMonitorTestAccess;
/** @brief Editor가 닫힌 뒤에도 안전하게 완료되는 소유 작업 handle이다. @ingroup Pipeline */
class RIGELVISIONSTUDIO_API StudioQaMonitorTicket final {
public:
    /** @return mutex로 보호되는 현재 결과의 값 복사. */ StudioQaMonitorTicketSnapshot snapshot() const;
    /** @param timeout 최대 대기 시간. UI thread에서는 호출하지 않는다. @return 완료 여부. */
    bool waitFor(std::chrono::milliseconds timeout) const;
    /** @brief 대기 요청과 늦은 완료를 취소한다. 실행 중 읽기는 완료 후 폐기하며 commit 진입 뒤 쓰기는 최종 결과를 보존한다. */ void cancel();
private:
    friend class StudioQaMonitorSessionService;
    friend class StudioQaMonitorTool;
    struct State;
    StudioQaMonitorTicket();
    void finish(StudioQaMonitorTicketSnapshot snapshot);
    bool beginCommit();
    std::shared_ptr<State> state_;
};
/** @brief 앱 수명 동안 저장소 bundle 하나를 직렬 worker에서 소유한다.
 * @details Tool/Editor는 weak binding을 보유한다. 종료는 대기 요청을 취소하고 실행 중 읽기 완료 후 join한다.
 * @code{.cpp}
 * auto service = rg::rvs::StudioQaMonitorSessionService::create();
 * auto connected = service->connect({"runs", "baselines", "monitoring"});
 * // UI에서는 snapshot으로 완료를 확인한다. worker에서는 waitFor를 사용할 수 있다.
 * auto query = service->query(); // FIFO에서 연결 완료 뒤 조회한다.
 * service->shutdown();
 * @endcode
 * @ingroup Pipeline */
class RIGELVISIONSTUDIO_API StudioQaMonitorSessionService final {
public:
    /** @return 독립 worker를 시작한 앱 세션 서비스. */ static std::shared_ptr<StudioQaMonitorSessionService> create();
    /** @param connectionSettingsPath 공통 연결 설정 파일. 마지막 성공 경로를 복원하여 비동기로 재연결한다. @return 앱 공통 서비스. */
    static std::shared_ptr<StudioQaMonitorSessionService> create(const String& connectionSettingsPath);
    /** @brief shutdown을 호출하여 worker와 저장소를 정리한다. */ ~StudioQaMonitorSessionService();
    /** @param roots 서로 독립된 저장소 경로. @return 연결 ticket. 같은 실제 경로 세트는 재사용한다. */
    std::shared_ptr<StudioQaMonitorTicket> connect(StudioQaMonitorConnectionSpec roots);
    /** @return 연결 해제 ticket. 요청 순간 기존 응답 세대를 무효화한다. */ std::shared_ptr<StudioQaMonitorTicket> disconnect();
    /** @param reference 선택적인 변경 검증 참조이며 Run 필터가 아니다. @return 전체 Run의 0열 M1 조회 ticket. */
    std::shared_ptr<StudioQaMonitorTicket> query(StudioQaMonitorReference reference = {});
    /** @param reference 측정 참조. @param spec 소유 복사할 명세. @return 표 조회 ticket. */
    std::shared_ptr<StudioQaMonitorTicket> queryTable(StudioQaMonitorReference reference, const QaMonitorQuerySpec& spec);
    /** @param runs 명시 선택 Run UUID. @param columns 전체 정의/source 항목. @param minimum 최소 표본. @param reference 검증 참조. @return 항목별 독립 미리보기 ticket. */
    std::shared_ptr<StudioQaMonitorTicket> previewBaseline(std::vector<std::string> runs,std::vector<QaMonitorColumnKey> columns,std::size_t minimum=2,StudioQaMonitorReference reference={});
    /** @param preview 서비스가 발급한 미리보기. @param items 승인할 Ready 항목 IDs. @param approval 명시 승인 metadata. @return 저장 결과를 소유하는 ticket. */
    std::shared_ptr<StudioQaMonitorTicket> approveBaseline(std::shared_ptr<const StudioQaBaselinePreview> preview,std::vector<std::string> items,const QaBaselineApprovalSpec& approval);
    /** @return 승인 Baseline 값과 진단 목록 ticket. */ std::shared_ptr<StudioQaMonitorTicket> listBaselines();
    std::shared_ptr<StudioQaMonitorTicket> listRuleSets();
    std::shared_ptr<StudioQaMonitorTicket> approvePlan(StudioQaPlanApproval approval);
    std::shared_ptr<StudioQaMonitorTicket> captureInput(StudioImage2DProviderItem item);
    bool acceptCapturedInput(std::shared_ptr<const StudioQaCapturedInput> input);
    std::vector<std::shared_ptr<const StudioQaCapturedInput>> capturedInputs()const;
    std::shared_ptr<StudioQaMonitorTicket> runPlan(StudioQaPlanRunRequest request);
    std::shared_ptr<StudioQaMonitorTicket> retryPlanCompletion();
    std::shared_ptr<StudioQaMonitorTicket> recoverPlanCompletions(StudioQaPlanRunRequest request);
    std::shared_ptr<StudioQaMonitorTicket> pendingPlanCompletions();
    StudioQaPlanRunState planRunState()const;
    void cancelPlanRun();
    bool requestClose(bool unsavedAccepted);
    void clearCapturedInputs();
    std::shared_ptr<StudioQaMonitorTicket> saveRuleSet(const QaRuleSet& value,std::uint32_t expectedRevision,std::string expectedDigest,StudioQaMonitorReference reference={});
    std::shared_ptr<StudioQaMonitorTicket> dryRunRuleSet(const QaRuleSet& value,std::vector<std::string> runs,std::shared_ptr<const QaPlanRevision> comparison={},StudioQaMonitorReference reference={});
    /** @param path 읽기 전용 package UTF-8 경로. @return 동결 후보이며 영속 설정은 자동 변경하지 않는다. */
    std::shared_ptr<StudioQaMonitorTicket> freezeReference(std::string path);
    /** @return 앱 공유 연결 상태 복사. */ StudioQaMonitorConnectionSnapshot connection() const;
    /** @return 앱 수명의 사용자 표시 설정 저장소. */ std::shared_ptr<StudioQaMonitorViewStore> viewStore() const;
    /** @return canonical 저장소 경로 조합 또는 빈 값. */ std::string viewScope() const;
    /** @brief 새 요청을 거절하고 작업과 저장소를 정리한다. 중복 호출 가능하다. */ void shutdown();
private:
    friend class StudioQaMonitorTestAccess;
    StudioQaMonitorSessionService();
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
/** @brief 실제 registry/package에서 사용하는 RVS QA 조회 Tool이다.
 * @details Run은 저장된 기록만 읽는다. 설정과 영속화는 UI thread, Run은 host의 실행 경계에서 호출한다.
 * service와 ticket은 직렬화되지 않으며 RVS 문서 로드 시 host에 다시 연결된다. @ingroup Pipeline */
class RIGELVISIONSTUDIO_API StudioQaMonitorTool final : public PipelineTool {
public:
    using Self = StudioQaMonitorTool; ///< 자기 형식.
    using Pointer = std::shared_ptr<Self>; ///< 공유 소유 포인터.
    rgNewMacro(Self);
    rgClassNameMacro(StudioQaMonitorTool);
    static String ToolTypeId(); ///< 안정적인 영속 Tool type ID.
    /** @brief host가 없는 조회 Tool을 생성한다. */ StudioQaMonitorTool();
    /** @brief 비영속 ticket과 weak binding을 정리한다. */ ~StudioQaMonitorTool() override;
    /** @param stopEvent 실행 취소 이벤트. @return 조회 상태와 건수 또는 실패 진단. */ PipelineRunResultPtr run(Win32Event& stopEvent) override;
    /** @return 참조 설정과 weak host만 복사하고 결과를 비운 새 Tool. */ PipelineToolPtr copy() const override;
    /** @param rhs 복사할 Tool. 영속 상태를 복사하고 결과를 비운다. */ void copyFrom(const PipelineTool* rhs) override;
    /** @param service 앱이 소유하는 비영속 서비스. */ void bind(std::weak_ptr<StudioQaMonitorSessionService> service);
    /** @return 현재 host 서비스 또는 nullptr. */ std::shared_ptr<StudioQaMonitorSessionService> service() const;
    /** @return 새 조회 ticket. 연결/승인/측정 실행을 하지 않는다. */ std::shared_ptr<StudioQaMonitorTicket> submitQuery();
    /** @param spec 검증된 명세. @return 이전 요청을 대체한 조회. 영속값은 바꾸지 않는다. */
    std::shared_ptr<StudioQaMonitorTicket> applyQuerySpec(const QaMonitorQuerySpec& spec);
    /** @return Run/Auto와 공유하는 적용 명세의 독립 복사. */ QaMonitorQuerySpec querySpec() const;
    /** @param scope root 조합. @param initial 최초 복원 설정. @param spec 최초 조회 명세.
     * @return 기존 Tool/scope가 있으면 그 표시 설정을 우선 반환한다. */
    std::string activateView(const std::string& scope,const std::string& initial,const QaMonitorQuerySpec& spec);
    /** @param payload 현재 scope의 표시 설정. */ void setViewPayload(std::string payload);
    /** @return 현재 Tool 표시 설정. */ std::string viewPayload() const;
    /** @return 현재 참조에 대응하는 마지막 ticket 또는 nullptr. 외부 Run/Auto도 게시한다. */ std::shared_ptr<StudioQaMonitorTicket> lastTicket() const;
    /** @return 영속 참조 단일 payload. */ String referencePayload() const;
    StudioQaPlanSelection selectedPlan() const;
    void selectPlan(const StudioQaPlanSelection& selection);
    String planSelectionPayload()const;
    static String encodePlanSelection(const StudioQaPlanSelection& selection);
    static bool decodePlanSelection(const String& payload,StudioQaPlanSelection& selection);
    /** @param reference 검증된 참조. @return path/digest/version을 담은 payload. */ static String encodeReference(const StudioQaMonitorReference& reference);
    /** @param payload 영속 값. @param reference 복원 값. @return 형식 유효 여부. */ static bool decodeReference(const String& payload, StudioQaMonitorReference& reference);
private:
    struct Runtime;
    std::shared_ptr<StudioQaMonitorTicket> submitQueryLocked();
    std::unique_ptr<Runtime> runtime_;
    rgPipelineToolDefaultSerialization(StudioQaMonitorTool);
};
/** @param service factory가 weak로 보존할 앱 서비스. @return RVS QA Tool provider. @ingroup Pipeline */
RIGELVISIONSTUDIO_API PipelineToolModuleProviderPtr CreateStudioQaMonitorToolProvider(std::weak_ptr<StudioQaMonitorSessionService> service = {});
} }
rgRegisterSerializableClass(rg::rvs::StudioQaMonitorTool, rg::PipelineTool, 0);
