#pragma once
#include "RgPipelineToolNodeId.h"
#include "RgPipelineTool.h"
#include <functional>
#include <vector>

namespace rg
{
	/**
	 * @brief Pipeline graph 안에서 Tool 노드를 식별하는 ID 타입이다.
	 */

	/**
	 * @brief 유효하지 않은 Tool 노드 ID 값이다.
	 */

	/**
	 * @brief Tool 터미널 연결 시도 또는 검증 결과 상태이다.
	 */
	enum class PipelineConnectionStatus
	{
		Succeeded,
		MissingSourceTool,
		MissingTargetTool,
		SourceToolNotInJob,
		TargetToolNotInJob,
		SameTool,
		MissingSourceTerminal,
		MissingTargetTerminal,
		TerminalNotConnectable,
		IncompatibleDataType,
		CycleDetected,
		ConnectFailed,
		NotConnected
	};

	/**
	 * @brief 터미널 연결 검증 또는 수행 결과와 설명 메시지를 보관한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineConnectionResult
	{
		PipelineConnectionStatus Status;
		String Message;

		PipelineConnectionResult();
		PipelineConnectionResult(PipelineConnectionStatus status, const String& message = String());
		bool succeeded() const;
	};

	enum class PipelineToolNameValidationStatus
	{
		Succeeded,
		MissingTool,
		Empty,
		Duplicate,
		InvalidCharacter,
		TooLong
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineToolNameValidationResult
	{
		PipelineToolNameValidationStatus Status;
		String NormalizedName;
		String Message;

		PipelineToolNameValidationResult();
		PipelineToolNameValidationResult(PipelineToolNameValidationStatus status,
			const String& normalizedName = String(), const String& message = String());
		bool succeeded() const;
	};

	/**
	 * @brief Pipeline graph 안에서 하나의 source 출력과 target 입력 연결을 표현한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineConnection
	{
		PipelineToolNodeId SourceToolNodeId;
		PipelineToolPtr SourceTool;
		String SourceOutputId;
		PipelineToolNodeId TargetToolNodeId;
		PipelineToolPtr TargetTool;
		String TargetInputId;

		PipelineConnection();
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineGraphToolSlot
	{
		PipelineToolPtr Tool;
		float ProgressWeight;
		PipelineToolNodeId NodeId;
		String ParameterScopeKey;

		PipelineGraphToolSlot();
		PipelineGraphToolSlot(PipelineToolPtr tool, float progressWeight,
			PipelineToolNodeId nodeId, const String& parameterScopeKey = String());
	};

	/**
	 * @brief PipelineTool 노드, stable node id, 터미널 연결과 실행 계획을 관리하는 공통 graph 모델이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineGraph
	{
	public:
		using ToolSlot = PipelineGraphToolSlot;
		using ToolPrepareCallback = std::function<void(PipelineToolPtr)>;

	public:
		PipelineGraph();

		void clearTools();
		void addTool(PipelineToolPtr tool, float progressWeight = 1.0f);
		bool addToolWithNodeId(PipelineToolPtr tool, const String& toolName,
			float progressWeight, PipelineToolNodeId nodeId, const String& parameterScopeKey = String());
		bool insertTool(size_t index, PipelineToolPtr tool, float progressWeight = 1.0f);
		bool removeTool(size_t index);
		bool moveTool(size_t fromIndex, size_t toIndex);
		bool replaceTool(size_t index, PipelineToolPtr tool);

		size_t numberOfTools() const;
		PipelineToolPtr getTool(size_t index) const;
		PipelineToolNodeId getToolNodeId(size_t index) const;
		size_t getToolIndexByNodeId(PipelineToolNodeId nodeId) const;
		PipelineToolPtr getToolByNodeId(PipelineToolNodeId nodeId) const;
		size_t indexOfTool(PipelineToolPtr tool) const;
		bool containsTool(PipelineToolPtr tool) const;
		bool containsToolExcept(PipelineToolPtr tool, size_t exceptIndex) const;

		String getToolName(size_t index) const;
		String getToolNameByNodeId(PipelineToolNodeId nodeId) const;
		String getToolParameterScopeKey(size_t index) const;
		String getToolParameterScopeKeyByNodeId(PipelineToolNodeId nodeId) const;
		PipelineToolPtr getTool(const String& name) const;
		PipelineToolNodeId getToolNodeId(const String& name) const;
		size_t getToolIndex(const String& name) const;
		String makeUniqueToolName(const String& baseName) const;
		String makeUniqueParameterScopeKey(const String& baseName) const;
		PipelineToolNameValidationResult validateToolName(const String& name,
			PipelineToolNodeId selfNodeId = InvalidPipelineToolNodeId) const;
		PipelineToolNameValidationResult renameTool(PipelineToolNodeId nodeId, const String& newName);

		float getToolProgressWeight(size_t index) const;
		bool setToolProgressWeight(size_t index, float progressWeight);
		bool moveToolByNodeId(PipelineToolNodeId nodeId, size_t toIndex);

		PipelineConnectionResult canConnect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId) const;
		PipelineConnectionResult connectWithResult(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);
		bool connect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);
		bool disconnect(PipelineToolPtr targetTool, const String& targetInputId);
		bool restoreConnection(PipelineToolNodeId sourceToolNodeId, const String& sourceOutputId,
			PipelineToolNodeId targetToolNodeId, const String& targetInputId);
		std::vector<PipelineConnection> getConnections() const;

		std::vector<PipelineToolPtr> buildJobExecutionTargets() const;
		std::vector<PipelineToolPtr> buildJobExecutionPlan() const;
		std::vector<PipelineToolPtr> buildExecutionPlan(PipelineToolPtr targetTool) const;

		void copyFrom(const PipelineGraph& rhs, ToolPrepareCallback prepareCopiedTool = ToolPrepareCallback());
		bool equals(const PipelineGraph& rhs) const;

		const std::vector<ToolSlot>& getToolSlots() const;

	private:
		ToolSlot makeToolSlot(PipelineToolPtr tool, float progressWeight, PipelineToolNodeId nodeId) const;
		ToolSlot makeToolSlot(PipelineToolPtr tool, const String& preferredName,
			float progressWeight, PipelineToolNodeId nodeId) const;
		PipelineToolNodeId allocateToolNodeId();
		void updateNextToolNodeId();
		void assignTerminalOwners(PipelineToolPtr tool) const;
		bool hasPathToTool(PipelineToolPtr fromTool, PipelineToolPtr targetTool) const;
		void buildExecutionPlanRecursive(PipelineToolPtr tool, std::vector<PipelineToolPtr>& plan) const;

		std::vector<ToolSlot> m_tools;
		PipelineToolNodeId m_nextToolNodeId;
	};
}
