#pragma once
#include "RgPipelineJob.h"
#include <vector>

namespace rg
{
	enum class JobParameterPresentationMode
	{
		Standard,
		RuntimeTuning
	};

	enum class JobGraphConnectionMode
	{
		Manual,
		LinearAutoConnect
	};

	enum class JobTemplateInputSourcePolicy
	{
		FactoryDefault = 0,
		Image2DFile = 1,
		Image2DFolder = 2,
		Image2DSequence = 3
	};

	struct RIGELPIPELINE_API JobLinearConnectionPolicy
	{
		String InputTerminalId;
		String OutputTerminalId;
		String DataType;

		bool isValid() const;
	};

	/**
	 * @brief JobEditor가 PipelineJob 편집 가능 여부를 판단할 때 사용하는 정책.
	 *
	 * PipelineJob 자체에는 저장되지 않으며 UI 또는 application Job 계층에서 보관한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API JobEditorPolicy
	{
	public:
		JobEditorPolicy();

		static JobEditorPolicy Unrestricted();
		static JobEditorPolicy RuntimeTuningFrom(const JobEditorPolicy& basePolicy);

		void setLockedPrefixCount(size_t count);
		size_t getLockedPrefixCount() const;

		void lockTool(PipelineToolNodeId nodeId);
		void unlockTool(PipelineToolNodeId nodeId);
		void clearLockedTools();
		bool isToolLocked(PipelineToolNodeId nodeId) const;
		std::vector<PipelineToolNodeId> getLockedToolNodeIds() const;
		bool isUnrestricted() const;

		void setAllowGraphStructureEdit(bool allow);
		void setAllowToolList(bool allow);
		void setAllowJobRename(bool allow);
		void setAllowToolBypass(bool allow);
		void setAllowTerminalConnect(bool allow);
		void setAllowTerminalDisconnect(bool allow);
		void setShowTerminalGraph(bool show);
		void setLinearAutoConnectPolicy(const JobLinearConnectionPolicy& policy);
		void clearLinearAutoConnectPolicy();
		void setLinearImage2DProcessing(bool enabled);
		void setParameterPresentationMode(JobParameterPresentationMode mode);
		JobParameterPresentationMode getParameterPresentationMode() const;

		bool canEditToolStructure() const;
		bool canShowToolList() const;
		bool canRenameJob() const;
		/// 정책 수준의 전역 허용 게이트일 뿐이다. Tool 별 최종 판정은 Tool 오버로드를 사용한다.
		bool canToggleToolBypass() const;
		bool canConnectTerminals() const;
		bool canDisconnectTerminals() const;
		bool canShowTerminalGraph() const;
		bool isLinearAutoConnect() const;
		const JobLinearConnectionPolicy& getLinearAutoConnectPolicy() const;
		bool isLinearImage2DProcessing() const;
		bool canUseTool(PipelineToolPtr tool) const;

		bool canRemoveTool(const PipelineJob* job, PipelineToolNodeId nodeId) const;
		bool canMoveTool(const PipelineJob* job, PipelineToolNodeId nodeId, size_t toIndex) const;
		bool canReplaceTool(const PipelineJob* job, PipelineToolNodeId nodeId) const;
		bool canInsertTool(const PipelineJob* job, size_t index) const;
		bool canClearTools(const PipelineJob* job) const;
		bool canToggleToolBypass(const PipelineJob* job, PipelineToolNodeId nodeId) const;
		/**
		 * @brief 특정 Tool 의 bypass 편집 가능 여부를 판정한다.
		 * @details Deploy(RuntimeTuning) 모드는 전역적으로 bypass 편집을 막지만, Tool 이 opt-in
		 * (isBypassDeployEditable)한 경우에만 예외로 허용한다. Job graph 위치를 모르는 그룹 자식도
		 * 같은 규칙으로 판정할 수 있도록 Tool 을 직접 받는다.
		 * @param tool 판정 대상 Tool.
		 * @return bypass 편집이 허용되면 true 이다.
		 */
		bool canToggleToolBypass(const PipelineTool* tool) const;
		bool canConnectTerminals(const PipelineJob* job,
			PipelineToolNodeId sourceNodeId,
			const String& sourceOutputId,
			PipelineToolNodeId targetNodeId,
			const String& targetInputId) const;
		bool canDisconnectTerminal(const PipelineJob* job,
			PipelineToolNodeId targetNodeId,
			const String& targetInputId) const;

	private:
		bool isPrefixTool(const PipelineJob* job, PipelineToolNodeId nodeId) const;
		bool hasValidLockedPrefix(const PipelineJob* job) const;
		bool isValidLinearAutoConnectTool(PipelineToolPtr tool) const;

	private:
		size_t m_lockedPrefixCount;
		std::vector<PipelineToolNodeId> m_lockedToolNodeIds;
		bool m_allowToolStructureEdit;
		bool m_allowToolList;
		bool m_allowJobRename;
		bool m_allowToolBypass;
		bool m_allowTerminalConnect;
		bool m_allowTerminalDisconnect;
		bool m_showTerminalGraph;
		JobGraphConnectionMode m_graphConnectionMode;
		JobLinearConnectionPolicy m_linearConnectionPolicy;
		JobParameterPresentationMode m_parameterPresentationMode;
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API JobTemplateResult
	{
		PipelineJobPtr Job;
		JobEditorPolicy Policy;
		String JobKindId;
		String Message;
		bool Succeeded;

		JobTemplateResult();
		bool succeeded() const;
	};

	/**
	 * @brief Application 작업 종류별 PipelineJob 초기 구조와 JobEditor 정책을 생성한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API JobTemplate
	{
	public:
		JobTemplate();
		JobTemplate(
			const String& jobKindId,
			const String& inputToolTypeId,
			const String& displayName,
			PipelineImageIntensityParameterDomain imageIntensityParameterDomain,
			const JobLinearConnectionPolicy& linearConnectionPolicy,
			JobTemplateInputSourcePolicy inputSourcePolicy);

		const String& getJobKindId() const;
		const String& getInputToolTypeId() const;
		const String& getDisplayName() const;
		PipelineImageIntensityParameterDomain getImageIntensityParameterDomain() const;
		JobTemplateInputSourcePolicy getInputSourcePolicy() const;
		bool isLinearAutoConnect() const;
		const JobLinearConnectionPolicy& getLinearAutoConnectPolicy() const;
		bool isValid() const;

		JobTemplateResult createJob(PipelineToolRegistryPtr registry) const;
		JobTemplateResult bindLoadedJob(PipelineJobPtr job) const;
		bool validateJob(PipelineJobPtr job) const;
		JobEditorPolicy createEditorPolicy(PipelineJobPtr job) const;

	private:
		JobTemplateResult makeFailure(const String& message, PipelineJobPtr job = nullptr) const;
		bool applyInputSourcePolicy(PipelineJobPtr job) const;

	private:
		String m_jobKindId;
		String m_inputToolTypeId;
		String m_displayName;
		PipelineImageIntensityParameterDomain m_imageIntensityParameterDomain;
		JobLinearConnectionPolicy m_linearConnectionPolicy;
		JobTemplateInputSourcePolicy m_inputSourcePolicy;
	};
}
