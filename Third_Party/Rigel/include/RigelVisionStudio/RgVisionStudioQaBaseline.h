#pragma once
#include "RgVisionStudioQaMonitor.h"
#include "RigelQa/RgQaBaselineRepository.h"
#include "RigelQa/RgQaMonitorQuery.h"

namespace rg { namespace rvs {
/** @brief 승인 전 전체 선택 Run의 존재·상태·digest를 함께 보존하는 서비스 발급 미리보기다. */
class RIGELVISIONSTUDIO_API StudioQaBaselinePreview final {
public:
    /** @return 항목별 독립 통계와 전체 선택 감사. */ const QaBaselinePreview& value() const {return preview_;}
    /** @return 미리보기를 만든 저장소 세대. */ std::uint64_t generation() const {return generation_;}
    /** @return 승인 저장소의 canonical 경로. */ const std::string& root() const {return root_;}
private:
    friend class StudioQaMonitorSessionService;
    struct Stamp {std::string Id,Digest;bool Exists=false;std::uint32_t Status=0;};
    StudioQaBaselinePreview(QaBaselinePreview preview,std::uint64_t generation,std::string root,StudioQaMonitorReference reference,std::vector<Stamp> stamps)
        :preview_(std::move(preview)),generation_(generation),root_(std::move(root)),reference_(std::move(reference)),stamps_(std::move(stamps)){}
    QaBaselinePreview preview_;
    std::uint64_t generation_;
    std::string root_;
    StudioQaMonitorReference reference_;
    std::vector<Stamp> stamps_;
};
/** @brief 저장소 포인터와 독립적으로 보존하는 승인 Baseline 목록이다. */
struct RIGELVISIONSTUDIO_API StudioQaBaselineCatalog {
    std::vector<QaBaseline> Items; ///< 승인된 immutable 값 복사.
    std::vector<QaBaselineRepositoryDiagnostic> Diagnostics; ///< replay·lineage 진단.
    std::string Root; ///< 원래 저장소 경로.
};
} }
