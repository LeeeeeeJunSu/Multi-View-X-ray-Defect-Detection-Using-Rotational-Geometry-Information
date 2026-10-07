#pragma once
#include "RigelVisionStudio/RgVisionStudioQaRuleSet.h"
#include "RigelQa/RgQaMonitorQuery.h"
namespace rg { namespace rvs {
/** @brief immutable 저장본, 편집 draft, 임시 평가의 수명을 분리한다. */
class RIGELVISIONSTUDIO_PM_API StudioQaRuleSetPM final {
public:
    explicit StudioQaRuleSetPM(std::shared_ptr<StudioQaMonitorTool> tool):tool_(tool){}
    ~StudioQaRuleSetPM(){shutdown();}
    void sync(std::shared_ptr<const QaMonitorQueryResult>,std::uint64_t,StudioQaMonitorReference);
    void open(){visible_=true;list();} void closeView(){visible_=false;} bool visible()const{return visible_;}
    void list();bool poll();void shutdown();
    bool create();bool select(std::size_t index);bool selectValue(const QaRuleSet& value);bool editLatest();
    bool rename(std::string name);bool add(const QaRuleDefinition& rule);bool replace(const std::string& id,const QaRuleDefinition& rule);bool remove(const std::string& id);
    bool save();bool trial(std::shared_ptr<const QaPlanRevision> comparison={});
    std::uint64_t editGeneration()const{return editGeneration_;}
    void selectCondition(std::string id);const std::string& selectedCondition()const{return selected_;}
    bool readonly()const{return readonly_;}bool pending()const{return bool(saveTicket_)||bool(trialTicket_);}
    const std::vector<QaRuleSetCondition>& conditions()const{return conditions_;}
    const std::string& name()const{return name_;}const std::string& reason()const{return reason_;}
    const std::string& id()const{return id_;}std::uint32_t revision()const{return revision_;}
    const std::shared_ptr<const StudioQaRuleSetCatalog>& catalog()const{return catalog_;}
    const std::shared_ptr<const StudioQaRuleTrial>& trialValue()const{return trial_;}
    const StudioQaMonitorTicketSnapshot& saveResult()const{return save_;}
    const QaRuleDefinition* original(const std::string& condition)const;
    std::shared_ptr<const QaRuleSet> draft()const;
private:
    void invalidate();bool editable()const{return !readonly_&&!id_.empty()&&!saveTicket_;}
    std::weak_ptr<StudioQaMonitorTool> tool_;std::shared_ptr<const QaMonitorQueryResult> source_;
    std::uint64_t generation_=0,editGeneration_=0;StudioQaMonitorReference reference_;bool visible_=false,readonly_=true;
    std::string id_,name_,reason_,expectedDigest_,selected_;std::uint32_t revision_=0,expectedRevision_=0;
    std::vector<QaRuleSetCondition> conditions_;std::shared_ptr<const QaRuleSet> base_,intent_;
    std::shared_ptr<StudioQaMonitorTicket> listTicket_,saveTicket_,trialTicket_;
    std::shared_ptr<const StudioQaRuleSetCatalog> catalog_;std::shared_ptr<const StudioQaRuleTrial> trial_;
    StudioQaMonitorTicketSnapshot save_;
};
} }
