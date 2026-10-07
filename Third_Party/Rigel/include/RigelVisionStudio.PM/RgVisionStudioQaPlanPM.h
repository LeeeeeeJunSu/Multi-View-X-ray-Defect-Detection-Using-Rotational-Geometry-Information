#pragma once
#include "RigelVisionStudio/RgVisionStudioQaPlan.h"
#include "RigelVisionStudio/RgVisionStudioQaRuleSet.h"
#include "RigelVisionStudio/RgVisionStudioQaBaseline.h"
namespace rg { namespace rvs {
class RIGELVISIONSTUDIO_PM_API StudioQaPlanPM final {
public:
    using Commit=std::function<bool(const String&,const StudioQaPlanSelection&)>;
    StudioQaPlanPM(std::shared_ptr<StudioQaMonitorTool> tool,Commit commit):tool_(tool),commit_(std::move(commit)){}
    void list();bool poll();
    bool approve(StudioQaPlanApproval request);bool retryApproval();
    bool select(const QaPlanRevision& plan);
    bool loadInput(const std::string& json);
    bool run(PipelineToolRegistryPtr registry);bool recover(PipelineToolRegistryPtr registry);void retry();void cancel();
    const std::string& reason()const{return reason_;}
    const std::shared_ptr<const StudioQaRuleSetCatalog>& catalog()const{return catalog_;}
    const std::shared_ptr<const StudioQaBaselineCatalog>& baselines()const{return baselines_;}
    const std::shared_ptr<const QaPlanRevision>& approved()const{return approved_;}
    const std::shared_ptr<const StudioQaRunInputDocument>& input()const{return input_;}
    const StudioQaPlanRunState& state()const{return state_;}
    const std::vector<std::string>& pending()const{return pending_;}
    StudioQaPlanSelection selection()const;
    std::string evidence()const;
private:
    StudioQaPlanRunRequest request(PipelineToolRegistryPtr registry)const;
    std::weak_ptr<StudioQaMonitorTool> tool_;Commit commit_;std::string reason_;
    std::shared_ptr<StudioQaMonitorTicket> catalogTicket_,baselineTicket_,approvalTicket_,runTicket_,pendingTicket_;
    std::shared_ptr<const StudioQaRuleSetCatalog> catalog_;std::shared_ptr<const StudioQaBaselineCatalog> baselines_;
    std::shared_ptr<const QaPlanRevision> approved_;std::shared_ptr<const StudioQaRunInputDocument> input_;
    std::shared_ptr<const StudioQaPlanApproval> intent_;StudioQaPlanRunState state_;std::uint64_t generation_=~std::uint64_t(0);
    std::vector<std::string> pending_;
};
} }
