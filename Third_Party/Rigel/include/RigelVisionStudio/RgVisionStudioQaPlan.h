#pragma once
#include "RgVisionStudioQaMonitor.h"
#include "RigelQa/RgQaPlanAutomation.h"
#include "RgVisionStudioApplication.h"

namespace rg { namespace rvs {
// RVS 업무 입력 값이다. 코어 Plan/Run 저장 계약을 확장하지 않는다.
struct RIGELVISIONSTUDIO_API StudioQaPlanSelection {
    std::string Id, Digest;
    std::uint32_t Revision=0;
    static StudioQaPlanSelection from(const QaPlanRevision& plan);
};
struct StudioQaPlanApproval {
    StudioQaMonitorReference Reference;
    std::string Id, Name, RuleSetId, RuleSetDigest, BaselineId, BaselineDigest, ExpectedDigest;
    std::uint32_t Revision=1, RuleSetRevision=0, ExpectedRevision=0;
};
struct StudioQaInputSource {std::uint64_t NodeId=0;std::string ItemId;};
struct StudioQaInputJob {
    std::uint32_t Index=0;std::uint64_t TargetNodeId=0;
    std::vector<StudioQaInputSource> Sources;std::vector<QaRunInput> Inputs;
};
struct StudioQaInputDocumentResult;
struct RIGELVISIONSTUDIO_API StudioQaRunInputDocument {
    std::vector<QaAcquisitionEntry> Acquisitions;
    std::vector<StudioQaInputJob> Jobs;
    std::shared_ptr<const QaRunContext> Context;
    std::string ExternalRunId;
    static StudioQaInputDocumentResult parse(const std::string& json);
};
struct StudioQaInputDocumentResult {
    struct Error {std::string Reason;const std::string& code()const{return Reason;}};
    std::shared_ptr<const StudioQaRunInputDocument> Value;Error Failure;
    bool isSuccess()const{return bool(Value);}bool isFailure()const{return !Value;}
    const StudioQaRunInputDocument& value()const{return *Value;}
    const Error& diagnostic()const{return Failure;}
};
class RIGELVISIONSTUDIO_API StudioQaCapturedInput final {
public:
    const std::string& id()const{return id_;}
    const String& identity()const{return identity_;}
    const String& originPath()const{return path_;}
    size_t originalItemIndex()const{return originalIndex_;}
    RgSize2u size()const;
    const std::string& fileSha256()const{return fileHash_;}
    bool apply(Image2DSourceToolPtr tool)const;
    static std::shared_ptr<const StudioQaCapturedInput> capture(const StudioImage2DProviderItem& item);
private:
    StudioQaCapturedInput()=default;
    std::string id_,fileHash_;String identity_,path_;size_t originalIndex_=0;
    StudioImage2DProviderItem frozen_;
};
struct StudioQaPlanRunRequest {
    StudioQaMonitorReference Reference;StudioQaPlanSelection Selection;
    StudioQaRunInputDocument Input;
    PipelineToolRegistryPtr Registry;
};
enum class StudioQaPlanRunPhase {Idle,Preparing,Executing,Completing,CompletionFailed,Completed,Failed};
struct StudioQaPlanRunState {
    StudioQaPlanRunPhase Phase=StudioQaPlanRunPhase::Idle;
    std::string Reason,Root;std::shared_ptr<const QaEvaluationRecord> Result;
    bool Busy=false,CancelRequested=false;
    std::uint64_t Revision=0;
};
} }
