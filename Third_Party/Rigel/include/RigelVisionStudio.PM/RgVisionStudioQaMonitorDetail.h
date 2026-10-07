#pragma once
#include "RgVisionStudioQaMonitorTable.h"

namespace rg { namespace rvs {
/** @brief 상세 영역의 명시적 표시 상태. */
enum class StudioQaMonitorDetailMode { Closed, Cell, Trend };
/** @brief 그래프 변환과 독립적으로 보존하는 원본 이력. */
struct StudioQaMonitorHistoryRow {
    std::string RunId, Value, Reason, AttemptId;
    std::int64_t StartedAtUtcMs = 0;
    bool Plottable = false;
    double NumericValue = 0;
};
/** @brief 동일한 전체 비교 키에 속하고 결측을 건너지 않는 선분. */
struct StudioQaMonitorTrendSegment {
    std::shared_ptr<const QaComparableSeriesKey> Key;
    std::vector<StudioQaMonitorHistoryRow> Points;
};
/** @brief 불변 조회 결과로 상세·추세를 만드는 순수 표시 모델. 추가 I/O나 재평가를 하지 않는다. */
class RIGELVISIONSTUDIO_PM_API StudioQaMonitorDetail final {
public:
    /** @param result 현재 표시 snapshot. 선택 identity가 없어지면 닫는다. */
    void setResult(std::shared_ptr<const QaMonitorQueryResult> result);
    /** @param run 검사 UUID. @param column canonical 열 key 또는 메타데이터 key. @param expected 이벤트가 발생한 표시 snapshot. @return 유효한 대상 여부. */
    bool openCell(std::string run, std::string column, const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @param column canonical metric/source key. @param expected 이벤트의 표시 snapshot. @return 유효한 대상 여부. */
    bool openTrend(std::string column, const std::shared_ptr<const QaMonitorQueryResult>& expected);
    /** @brief 선택과 표시 내용을 닫는다. */ void close();
    /** @return 현재 표시 상태. */ StudioQaMonitorDetailMode mode() const { return mode_; }
    /** @return 현재 결과 소유 참조. */ const std::shared_ptr<const QaMonitorQueryResult>& source() const { return source_; }
    /** @return 선택 Run UUID. */ const std::string& runId() const { return run_; }
    /** @return 선택 canonical 열 key. */ const std::string& columnKey() const { return column_; }
    /** @return 전체 저장 근거. */ const std::string& evidence() const { return evidence_; }
    /** @return 모든 후보·부재·불일치를 보존한 시간순 이력. */ const std::vector<StudioQaMonitorHistoryRow>& history() const { return history_; }
    /** @return 서로 연결하지 않는 비교 계열 선분. */ const std::vector<StudioQaMonitorTrendSegment>& segments() const { return segments_; }
    /** @return 선택 열의 정의/source 제목. */ const std::string& title() const { return title_; }
private:
    bool rebuild();
    std::shared_ptr<const QaMonitorQueryResult> source_;
    StudioQaMonitorDetailMode mode_ = StudioQaMonitorDetailMode::Closed;
    std::string run_, column_, evidence_, title_;
    std::vector<StudioQaMonitorHistoryRow> history_;
    std::vector<StudioQaMonitorTrendSegment> segments_;
};
} }
