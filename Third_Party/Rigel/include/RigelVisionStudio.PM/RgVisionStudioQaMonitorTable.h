#pragma once
#include "RigelQa/RgQaMonitorQuery.h"
#include <memory>
#include <functional>

namespace rg
{
namespace rvs
{
/** @brief 사용자 표시 열 설정이다. @ingroup Pipeline */
struct StudioQaMonitorColumn
{
    std::string Key, Title, Group;      ///< canonical identity와 표시 이름·그룹.
    float Width = 160;                  ///< 논리 픽셀 폭.
    bool Visible = true, Fixed = false; ///< 표시와 고정 설정.
    size_t Source = size_t(-1);         ///< M1 열 index. 메타데이터는 미지정.
    std::vector<size_t> Sources;        ///< 논리 표시 열에 속하는 정확한 원본 열들.
};
/** @brief 원래 Run identity와 미리 포맷한 셀이다. @ingroup Pipeline */
struct StudioQaMonitorTableRow
{
    std::string RunId;                     ///< 원본 Run UUID.
    std::vector<std::string> Cells;        ///< 표시 열 순서의 값.
    std::vector<QaMonitorStatus> Statuses; ///< 각 셀의 저장 판정.
};
/** @brief 선택 Tool의 원본 후보를 구조화한 표시 행이다. */
struct StudioQaToolMetricRow
{
    std::string Key, Name, Value, Unit, State, Source;
    QaMonitorStatus Status = QaMonitorStatus::NoEvaluation;
};
/** @brief 원본 JSON을 생성하지 않는 Tool 상세이다. */
struct StudioQaToolDetail
{
    std::string Title, Representative, Execution, Summary;
    QaMonitorStatus Status = QaMonitorStatus::NoEvaluation;
    std::vector<StudioQaToolMetricRow> Metrics;
};
/** @brief 저장 조회 결과를 표로 투영한다. I/O 및 판정 재계산을 하지 않는다. @ingroup Pipeline */
class RIGELVISIONSTUDIO_PM_API StudioQaMonitorTable final
{
  public:
    StudioQaMonitorTable();  ///< 전체 열 기본 표시.
    ~StudioQaMonitorTable(); ///< 소유 상태 해제.
    /** @return 요약 표의 표시 열/전체 열/행이다. 기존 metric catalog와 독립적이다. */
    const std::vector<StudioQaMonitorColumn>& summaryColumns() const;
    const std::vector<StudioQaMonitorColumn>& summaryCatalog() const;
    const std::vector<StudioQaMonitorTableRow>& summaryRows() const;
    /** @brief 요약 표 표시 설정과 선택을 변경한다. */
    void configureSummary(const std::string& key,bool visible,float width,bool fixed);
    void moveSummary(const std::string& key,int offset);
    void sortSummary(const std::string& key,bool descending);
    void selectTool(const std::string& run,const std::string& key);
    const std::string& activeTool() const;
    /** @return 선택 기록·Tool의 accepted 측정 상세. 미채택 측정은 실행 상태만 포함한다. */
    StudioQaToolDetail toolDetail(const std::string& run,const std::string& key) const;
    /** @brief 오른쪽 상세의 사용자 설정이다. */
    void setToolDetailLayout(float width,bool collapsed);
    float toolDetailWidth() const;
    bool toolDetailCollapsed() const;
    /** @param resolver metric key와 영문 fallback을 받는 표시 번역 함수. */
    void setLabelResolver(std::function<std::string(const std::string&,const std::string&)> resolver);
    /** @param run Run UUID. @param column 논리 열. @return 후보 하나인 정확한 열 index, 없거나 복수이면 npos. */
    size_t resolveSource(const std::string& run,const std::string& column) const;
    /** @param exact 정확한 열 키. @return 대응 논리 키, 발견되지 않으면 입력 키. */
    std::string logicalKey(const std::string& exact) const;
    /** @param result 독립 소유 불변 결과. null이면 표시를 비운다. */ void setResult(
        std::shared_ptr<const QaMonitorQueryResult> result);
    /** @return 표시 열. */ const std::vector<StudioQaMonitorColumn> &columns() const;
    /** @return 숨김을 포함한 현재 catalog. */ const std::vector<StudioQaMonitorColumn> &catalog() const;
    /** @return 정렬된 표시 행. */ const std::vector<StudioQaMonitorTableRow> &rows() const;
    /** @param key 열 identity. @param visible 표시 여부. @param width 폭. @param fixed 고정 여부. */ void configure(
        const std::string &key, bool visible, float width, bool fixed);
    /** @param key 이동 열. @param offset 이동 방향. */ void move(const std::string &key, int offset);
    /** @param key 정렬 열. @param descending 내림차순 여부. */ void sortBy(std::string key, bool descending);
    /** @param run Run UUID. @param column 열 identity. */ void select(std::string run, std::string column);
    /** @return 선택된 Run UUID. */ const std::string &selectedRun() const;
    /** @return 활성 열 identity. */ const std::string &activeColumn() const;
    /** @param spec 적용 명세. */ void setSpec(const QaMonitorQuerySpec &spec);
    /** @return 적용 명세. */ QaMonitorQuerySpec spec() const;
    /** @return 표시 설정 UTF-8 JSON. */ std::string serialize() const;
    /** @param json UTF-8 JSON. @return 검증 후 전체 복원 성공 여부. 실패 시 이전 상태 유지. */ bool restore(
        const std::string &json);
    /** @param key 전체 정의/source. @return 충돌 없는 canonical 열 identity. */ static std::string columnKey(
        const QaMonitorColumnKey &key);
    /** @param status 저장 판정. @return 색과 독립적인 기호·문구. */ static std::string statusText(
        QaMonitorStatus status);

  private:
    struct State;
    std::unique_ptr<State> state_;
    void rebuild();
    void rebuildSummary();
};
} // namespace rvs
} // namespace rg
