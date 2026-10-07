#pragma once
#include "RgPipelineGraph.h"
#include "RgPipelineToolFactory.h"
#include <cstdint>
#include <functional>

namespace rg
{
	rgPointerDeclaration(PipelineToolGroupFactory);
	rgPointerDeclaration(PipelineToolGroupPreset);
	rgPointerDeclaration(PipelineToolRegistry);

	/**
	 * @brief 여러 PipelineTool을 하나의 Tool처럼 묶어 실행하는 복합 Tool.
	 *
	 * PipelineToolGroup은 내부 Tool 목록을 순서대로 보관하고, run() 호출 시 복합 Tool의
	 * 실행 결과를 생성한다. 단순한 Tool chain을 하나의 Tool 단위로 다루거나 UI에서 그룹 Tool을
	 * 구성할 때 사용할 수 있는 컨테이너 역할을 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolGroup : public PipelineTool
	{
	public:
		using Self = PipelineToolGroup;
		using Pointer = PipelineToolGroupPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineToolGroup);

	public:
		/**
		 * @brief 복합 Tool을 소멸한다.
		 */
		~PipelineToolGroup() override;

		/**
		 * @brief 내부 Tool을 목록 끝에 추가한다.
		 * @param tool 추가할 Tool.
		 */
		void addTool(PipelineToolPtr tool);

		/**
		 * @brief 지정한 위치에 내부 Tool을 삽입한다.
		 * @param index 삽입 위치.
		 * @param tool 삽입할 Tool.
		 * @return 삽입에 성공하면 true이다.
		 */
		bool insertTool(size_t index, PipelineToolPtr tool);

		/**
		 * @brief 지정한 위치의 내부 Tool을 제거한다.
		 * @param index 제거할 Tool 인덱스.
		 * @return 제거에 성공하면 true이다.
		 */
		bool removeTool(size_t index);

		/**
		 * @brief 내부 Tool을 새 위치로 이동한다.
		 * @param fromIndex 이동할 Tool 인덱스.
		 * @param toIndex 이동 대상 인덱스.
		 * @return 이동에 성공하면 true이다.
		 */
		bool moveTool(size_t fromIndex, size_t toIndex);

		/**
		 * @brief 내부 Tool을 stable node ID 기준으로 새 위치로 이동한다.
		 * @param nodeId 이동할 Tool node ID.
		 * @param toIndex 이동 대상 인덱스.
		 * @return 이동에 성공하면 true이다.
		 */
		bool moveToolByNodeId(PipelineToolNodeId nodeId, size_t toIndex);

		/**
		 * @brief 지정한 위치의 내부 Tool을 교체한다.
		 * @param index 교체할 Tool 인덱스.
		 * @param tool 새 Tool.
		 * @return 교체에 성공하면 true이다.
		 */
		bool replaceTool(size_t index, PipelineToolPtr tool);

		/**
		 * @brief 모든 내부 Tool을 제거한다.
		 */
		void clearTools();

		/**
		 * @brief 내부 Tool 개수를 반환한다.
		 * @return Tool 개수.
		 */
		size_t numberOfTools() const;

		/**
		 * @brief 인덱스로 내부 Tool을 반환한다.
		 * @param index 조회할 Tool 인덱스.
		 * @return 내부 Tool. 범위를 벗어나면 nullptr이다.
		 */
		PipelineToolPtr getTool(size_t index) const;
		String getToolParameterScopeKey(size_t index) const;

		/**
		 * @brief stable node ID로 내부 Tool을 반환한다.
		 * @param nodeId 내부 Tool node ID.
		 * @return 내부 Tool. 없으면 nullptr이다.
		 */
		PipelineToolPtr getToolByNodeId(PipelineToolNodeId nodeId) const;

		/**
		 * @brief 같은 그룹의 직접 자식 이름 정책을 검사한다.
		 * @param name 검사할 이름. ASCII 공백을 정리한 UTF-16 128단위 이하 이름이다.
		 * @param selfNodeId 중복 검사에서 제외할 자식 ID. 신규 이름은 기본값을 사용한다.
		 * @return 정규화된 이름과 빈 이름, 금지문자, 길이, ASCII 대소문자 무시 중복 검사 결과.
		 */
		PipelineToolNameValidationResult validateToolName(const String& name,
			PipelineToolNodeId selfNodeId = InvalidPipelineToolNodeId) const;

		/**
		 * @brief 직접 자식의 인스턴스 이름을 검증하여 변경한다.
		 * @param nodeId 이 그룹 안에서 변경할 자식의 stable node ID.
		 * @param newName 새 이름. 자동 중복 suffix를 붙이지 않는다.
		 * @return 정규화된 이름과 검증 결과. 실패하면 기존 이름을 보존한다.
		 * @details 다른 그룹의 이름은 검사하지 않는다. NodeId, 연결, parameter scope와
		 * configuration revision은 유지하며 실제 변경에만 Object 수정 시각을 갱신한다.
		 * @code{.cpp}
		 * const auto result = group->renameTool(group->getToolNodeId(0), L"검사 단계");
		 * // result.succeeded()와 result.Message로 결과를 확인한다.
		 * @endcode
		 */
		PipelineToolNameValidationResult renameTool(PipelineToolNodeId nodeId, const String& newName);

		/**
		 * @brief 내부 Tool의 stable node ID를 반환한다.
		 * @param index 내부 Tool index.
		 * @return Tool node ID. 범위를 벗어나면 InvalidPipelineToolNodeId.
		 */
		PipelineToolNodeId getToolNodeId(size_t index) const;

		/**
		 * @brief stable node ID로 내부 Tool index를 조회한다.
		 * @param nodeId 내부 Tool node ID.
		 * @return Tool index. 없으면 size_t(-1).
		 */
		size_t getToolIndexByNodeId(PipelineToolNodeId nodeId) const;

		/**
		 * @brief 내부 Tool 사이의 terminal 연결 가능 여부를 검사한다.
		 */
		PipelineConnectionResult canConnect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId) const;

		/**
		 * @brief 내부 Tool 사이의 terminal을 연결한다.
		 */
		PipelineConnectionResult connectWithResult(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief 내부 Tool 사이의 terminal을 연결한다.
		 */
		bool connect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief 내부 Tool 입력 terminal 연결을 해제한다.
		 */
		bool disconnect(PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief 내부 Tool 연결 목록을 반환한다.
		 */
		std::vector<PipelineConnection> getConnections() const;

		/**
		 * @brief 내부 입력 터미널을 ToolGroup의 public 입력 터미널로 노출한다.
		 * @param internalTool 입력을 받을 내부 Tool.
		 * @param internalInputId 내부 입력 터미널 ID.
		 * @param groupInputId 생성할 ToolGroup 입력 터미널 ID. 비어 있으면 내부 ID 기반으로 생성한다.
		 * @param displayName 생성할 ToolGroup 입력 표시 이름. 비어 있으면 내부 표시 이름을 사용한다.
		 * @return 생성된 ToolGroup public 입력 터미널. 실패 시 nullptr이다.
		 */
		PipelineTerminalPtr addInputBoundaryTerminal(PipelineToolPtr internalTool, const String& internalInputId,
			const String& groupInputId = String(), const String& displayName = String());

		/**
		 * @brief 기존 ToolGroup public 입력 터미널을 추가 내부 입력 터미널에 fan-out으로 연결한다.
		 * @param groupInputId 기존 ToolGroup 입력 터미널 ID.
		 * @param internalTool 입력을 받을 내부 Tool.
		 * @param internalInputId 내부 입력 터미널 ID.
		 * @return mapping 추가에 성공하면 true이다.
		 */
		bool addInputBoundaryBinding(const String& groupInputId, PipelineToolPtr internalTool, const String& internalInputId);

		/**
		 * @brief ToolGroup public 입력 터미널과 관련 mapping을 제거한다.
		 * @param groupInputId 제거할 ToolGroup 입력 터미널 ID.
		 * @return 제거에 성공하면 true이다.
		 */
		bool removeInputBoundaryTerminal(const String& groupInputId);

		/**
		 * @brief 내부 출력 터미널을 ToolGroup의 public 출력 터미널로 노출한다.
		 * @param internalTool 출력을 제공할 내부 Tool.
		 * @param internalOutputId 내부 출력 터미널 ID.
		 * @param groupOutputId 생성할 ToolGroup 출력 터미널 ID. 비어 있으면 내부 ID 기반으로 생성한다.
		 * @param displayName 생성할 ToolGroup 출력 표시 이름. 비어 있으면 내부 표시 이름을 사용한다.
		 * @return 생성된 ToolGroup public 출력 터미널. 실패 시 nullptr이다.
		 */
		virtual PipelineTerminalPtr addOutputBoundaryTerminal(PipelineToolPtr internalTool, const String& internalOutputId,
			const String& groupOutputId = String(), const String& displayName = String());

		/**
		 * @brief ToolGroup public 출력 터미널과 관련 mapping을 제거한다.
		 * @param groupOutputId 제거할 ToolGroup 출력 터미널 ID.
		 * @return 제거에 성공하면 true이다.
		 */
		bool removeOutputBoundaryTerminal(const String& groupOutputId);

		/**
		 * @brief 내부 Tool 출력이 ToolGroup public 출력으로 노출되어 있는지 확인한다.
		 * @param internalTool 내부 Tool.
		 * @param internalOutputId 내부 출력 터미널 ID.
		 * @return 출력 boundary mapping이 있으면 true이다.
		 */
		bool isInternalOutputExposedAsGroupOutput(PipelineToolPtr internalTool,
			const String& internalOutputId) const;

		/**
		 * @brief 내부 Tool의 in-place 실행 허가 정책을 설정한다.
		 * @details 런타임 전용 디버그 스위치이며 직렬화/복사 대상이 아니다. 기본값은 true이다.
		 * @param enabled 허가를 허용하면 true.
		 */
		void setInPlaceExecutionEnabled(bool enabled);

		/**
		 * @brief 내부 Tool의 in-place 실행 허가 정책을 반환한다.
		 * @return 허가가 허용되어 있으면 true이다.
		 */
		bool isInPlaceExecutionEnabled() const;

		/**
		 * @brief 복합 Tool을 실행한다.
		 * @param stopEvent 중지 요청을 전달하는 이벤트.
		 * @return 실행 결과.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		bool hasInputSnapshotChanged() const override;
		void updateInputSnapshot() override;

		/**
		 * @brief 내부 graph에 재귀 pre-pass를 수행해 group boundary 출력 shape를 채운다.
		 * @details group 입력 boundary shape를 내부 boundary 입력 터미널에 seed한 뒤 내부 plan을
		 * forward로 훑어 child weight를 누적하고, 내부 boundary 출력 shape를 group 출력으로 매핑한다.
		 * @return group 출력 shape를 하나라도 채웠으면 true이다.
		 */
		bool estimateOutputShape() override;

		/**
		 * @brief group 전체 weight로 내부 child weight 합을 반환한다.
		 * @return 내부 weight 합. 내부 plan이 없으면 기본 Tool weight로 fallback한다.
		 */
		float estimateProgressWeight() const override;

		/**
		 * @brief 내부 Tool 술어의 AND 로 group 완전 허가 여부를 판정한다.
		 * @details 중첩 group 은 자식이 다시 이 override 를 타므로 재귀로 처리된다.
		 *
		 * @note **원칙은 "자식이 근거"다.** group Tool 은 setRequiredLicenseFeature() 로 자기 요구를
		 * 선언하지 않는다 — 요구는 자식이 갖고 있어 AND 로 이미 전이되고, 양쪽에 적으면 Tool 술어가
		 * 대응 Factory 선언과 어긋난다(강제 우회될 자식의 Feature 까지 사유에 실린다).
		 * 예외는 **어느 자식도 그 요구를 갖지 않는 group** 뿐이며, 그 경우에만 group 이 스스로 선언하고
		 * 이 함수가 base 술어를 함께 본다. Factory 쪽 선언은 어느 경우든 그대로 둔다(Tool 목록 표시용).
		 *
		 * @note **bypass 상태를 보지 않는다.** 이 술어는 "이 구성이 온전히 돌아가는가"를 답하며
		 * UI 의 회색 표시·사유 문구가 쓴다. 우회로라도 실행될 수 있는지는 별개의 질문이고
		 * rgCanExecutePipelineToolUnderLicense() 가 답한다.
		 * @return 막히는 자식이 하나도 없으면 true 이다(내부 Tool 이 없으면 true).
		 */
		bool isAvailableUnderCurrentLicense() const override;

		/**
		 * @brief 막힌 내부 Tool 들의 사유를 모아 반환한다(group 자신의 요구가 있으면 함께).
		 * @details 같은 Feature 를 요구하는 자식이 여럿이면 사유 문장이 같으므로, 처음 나온
		 * 순서를 지키며 중복을 제거한다. 사유를 비워 둔 자식은 "<Tool 이름>: license required"
		 * 꼴로 맞춘다. 가용하면 빈 문자열이다.
		 * @return 줄바꿈으로 이어 붙인 사유 목록.
		 */
		String getLicenseRequirementMessage() const override;

		/**
		 * @brief 복합 Tool과 내부 Tool 목록을 복사한다.
		 * @return 복사된 Tool.
		 */
		PipelineToolPtr copy() const override;

		/**
		 * @brief 그룹 자신의 보고서 섹션을 만든다.
		 * @details 기본 구현과 달리 Measurements 역할 섹션을 담지 않는다. 그룹은 경계 출력 재수출로
		 * 자식의 측정 결과를 다시 내보내므로, 그대로 두면 같은 측정값이 자식 섹션과 그룹 섹션에
		 * 두 번 실린다. 측정값은 자식 섹션이 담당한다.
		 * @param toolResult 보고서로 만들 실행 결과.
		 * @return 보고서 섹션.
		 */
		ReportSectionPtr buildReportSection(const PipelineRunResultPtr& toolResult) const override;

		/**
		 * @brief 다른 Tool의 상태를 현재 복합 Tool에 복사한다.
		 * @param rhs 복사할 원본 Tool.
		 */
		void copyFrom(const PipelineTool* rhs) override;

		/**
		 * @brief ToolGroup의 내부 graph와 boundary mapping을 포함한 상태를 저장한다.
		 * @param fields 저장할 key/value 필드 목록.
		 * @return 저장에 성공하면 true이다.
		 */
		bool saveState(PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) const override;
		bool saveGroupState(PipelineSerializedToolGroupState& state,
			const PipelineSerializationContext* context = nullptr) const;

		/**
		 * @brief 저장된 ToolGroup 내부 graph와 boundary mapping 상태를 복원한다.
		 * @param fields 저장된 key/value 필드 목록.
		 * @return 복원에 성공하면 true이다.
		 */
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

		/**
		 * @brief 지정한 registry로 ToolGroup 내부 graph와 boundary mapping 상태를 복원한다.
		 * @param fields 저장된 key/value 필드 목록.
		 * @param registry 내부 Tool type ID를 생성할 레지스트리.
		 * @return 복원에 성공하면 true이다.
		 */
		bool loadState(const PipelineSerializedToolCommonState& state,
			std::shared_ptr<PipelineSerializedToolGroupState> groupState,
			PipelineToolRegistryPtr registry,
			const PipelineSerializationContext* context = nullptr);
		bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const override;
		bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) override;

		/**
		 * @brief ToolGroup 내부 graph와 boundary mapping까지 포함해 동등성을 비교한다.
		 * @param rhs 비교할 Tool.
		 * @return 동등하면 true이다.
		 */
		bool equals(const PipelineTool* rhs) const override;

	protected:
		PipelineToolGroup();
		bool hasInternalRunTarget() const;
		void setInternalProgressRange(float base, float scale);
		void resetInternalProgressRange();
		bool initializeImageIntensityParameterDomain(PipelineImageIntensityParameterDomain domain) override;
		bool executeGraphRestore(const std::function<bool()>& restoreAction);
		virtual bool onGraphRestored();

		/**
		 * @brief 파생 ToolGroup의 추가 상태를 state 아카이브에 저장한다.
		 * @param state 저장 대상 state.
		 * @return 저장에 성공하면 true이다.
		 */
		virtual bool saveDerivedGroupState(PipelineSerializedToolGroupState& state) const;

		/**
		 * @brief 파생 ToolGroup의 추가 상태를 복원한다.
		 * @details graph와 boundary mapping 복원이 끝난 뒤 호출되므로 불변식 검증에 사용할 수 있다.
		 * @param state 복원할 state.
		 * @return 복원에 성공하면 true이다.
		 */
		virtual bool loadDerivedGroupState(const PipelineSerializedToolGroupState& state);

		/**
		 * @brief 파생 ToolGroup의 추가 상태를 schema 아카이브에 저장한다.
		 * @param state 저장 대상 schema state.
		 * @return 저장에 성공하면 true이다.
		 */
		virtual bool saveDerivedGroupSchemaState(PipelineToolGroupSchemaState& state) const;

		/**
		 * @brief 파생 ToolGroup의 추가 상태를 schema 아카이브에서 복원한다.
		 * @details graph와 boundary mapping 복원이 끝난 뒤 호출되므로 불변식 검증에 사용할 수 있다.
		 * @param state 복원할 schema state.
		 * @return 복원에 성공하면 true이다.
		 */
		virtual bool loadDerivedGroupSchemaState(const PipelineToolGroupSchemaState& state);

		/**
		 * @brief 출력 boundary mapping이 하나라도 있는지 확인한다.
		 * @return mapping이 있으면 true이다.
		 */
		bool hasOutputBoundaryMappings() const;

		/**
		 * @brief 지정한 내부 입력이 입력 boundary mapping 대상인지 확인한다.
		 * @param internalToolNodeId 내부 Tool node ID.
		 * @param internalInputId 내부 입력 터미널 ID.
		 * @return mapping 대상이면 true이다.
		 */
		bool isInternalInputBoundaryMapped(PipelineToolNodeId internalToolNodeId,
			const String& internalInputId) const;

	private:
		friend class PipelineJob;
		friend class cereal::access;

		struct InputBoundaryMapping
		{
			String GroupInputId;
			PipelineToolNodeId InternalToolNodeId;
			String InternalInputId;
		};

		struct OutputBoundaryMapping
		{
			String GroupOutputId;
			PipelineToolNodeId InternalToolNodeId;
			String InternalOutputId;
		};

		void removeBoundaryMappingsForTool(PipelineToolNodeId nodeId);
		void topologyModified();
		void removeUnmappedBoundaryTerminals();
		void clearBoundaryTerminalsAndMappings();
		bool isBoundaryInputTerminal(const String& terminalId) const;
		bool isBoundaryOutputTerminal(const String& terminalId) const;
		void addBoundaryInputTerminalId(const String& terminalId);
		void addBoundaryOutputTerminalId(const String& terminalId);
		void removeBoundaryInputTerminalId(const String& terminalId);
		void removeBoundaryOutputTerminalId(const String& terminalId);
		std::vector<PipelineTerminalDescriptor> getPermanentInputTerminalDescriptors() const;
		std::vector<PipelineTerminalDescriptor> getPermanentOutputTerminalDescriptors() const;
		void restoreInputTerminalDescriptors(const std::vector<PipelineTerminalDescriptor>& descriptors);
		void restoreOutputTerminalDescriptors(const std::vector<PipelineTerminalDescriptor>& descriptors);
		void rebuildBoundaryTerminalOwnership(
			const std::vector<PipelineTerminalDescriptor>& permanentInputDescriptors,
			const std::vector<PipelineTerminalDescriptor>& permanentOutputDescriptors);
		void propagateInPlaceExecutionEnabled();
		void applyBoundaryInputData();
		void applyBoundaryOutputData(PipelineRunResultPtr result, const std::vector<PipelineToolPtr>& plan);
		std::vector<PipelineToolPtr> buildCurrentExecutionPlan() const;
		void buildInternalProgressPlan(const std::vector<PipelineToolPtr>& plan);
		void setInternalRunTarget(PipelineToolPtr internalTool);
		void clearInternalRunTarget();
		PipelineRunResultPtr runInternalTool(PipelineToolPtr internalTool, Win32Event& stopEvent);
		bool canInitializeImageIntensityParameterDomainRecursively(PipelineToolPtr tool,
			PipelineImageIntensityParameterDomain domain) const;
		bool isImageIntensityParameterDomainUninitializedRecursively(PipelineToolPtr tool) const;
		bool prepareToolImageIntensityParameterDomain(PipelineToolPtr tool);
		bool synchronizeImageIntensityParameterDomainRecursively();

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		template <typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<PipelineToolGroup>& construct, const uint version);

		PipelineGraph m_graph;
		std::vector<InputBoundaryMapping> m_inputMappings;
		std::vector<OutputBoundaryMapping> m_outputMappings;
		std::vector<String> m_boundaryInputTerminalIds;
		std::vector<String> m_boundaryOutputTerminalIds;
		std::uint64_t m_topologyRevision = 0;
		std::uint64_t m_lastTopologyRevisionSnapshot = 0;
		std::vector<PipelineRunResultPtr> m_lastChildRunResultSnapshot;

		// 내부 진행률 plan(child weight). 내부 graph index로 색인한다. 직렬화/copy 대상 아님.
		std::vector<float> m_internalProgressWeight;
		std::vector<float> m_internalProgressCompletedBefore;
		float m_internalTotalProgressWeight = 1.0f;
		bool m_internalProgressPlanReady = false;
		PipelineToolPtr m_internalRunTargetTool;
		float m_internalProgressRangeBase = 0.0f;
		float m_internalProgressRangeScale = 1.0f;
		bool m_inPlaceExecutionEnabled = true; // 런타임 전용 디버그 스위치. 직렬화/복사 대상 아님.
	};

	/**
	 * @brief 실행 직전에 Tool의 in-place 실행 허가 여부를 판정하고 명시적으로 설정한다.
	 * @details 허가 조건은 in-place 선언, 정책 허용, 선언 입력의 source 존재, source 출력의
	 * 단일 소비자, source 데이터 존재, (ToolGroup 내부 실행 시) source 출력이 그룹 출력으로
	 * 노출되지 않음, source 출력 터미널의 owner가 ToolGroup이 아님이다. 조건을 만족하지 않아도
	 * 허가 플래그는 항상 false로 명시 설정한다.
	 * @param tool 실행할 Tool.
	 * @param policyEnabled 실행 엔진의 in-place 정책 허용 여부.
	 * @param owningGroup Tool을 내부에서 실행하는 ToolGroup. Job 최상위 실행이면 nullptr이다.
	 * @return 허가되었으면 true이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API bool TryGrantInPlaceExecution(PipelineToolPtr tool, bool policyEnabled,
		const PipelineToolGroup* owningGroup);

	/**
	 * @brief in-place 소비가 보고되면 상류 Tool의 실행 캐시를 무효화한다.
	 * @details 허가와 캐시 무효화는 한 트랜잭션이다. 누락하면 2회차 실행에서 이미 변환된 버퍼에
	 * 재변환이 걸리는 조용한 오염이 발생한다.
	 * @param tool 방금 실행한 Tool.
	 * @param result 실행 결과.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API void ApplyInPlaceExecutionResult(PipelineToolPtr tool, PipelineRunResultPtr result);

	/**
	 * @brief rgCanExecutePipelineToolUnderLicense() 의 판정을 이 스코프 동안 재사용한다.
	 *
	 * @details 같은 자식 집합을 항목마다 되풀이 실행하는 파생(PipelineForEachToolGroup)이 판정을
	 * 항목 수만큼 재평가하지 않도록 한 번만 평가해 내려보내는 장치다. 판정은 결국
	 * rgSupportFeature() 를 두드리므로 항목이 수백 개면 그만큼 반복된다.
	 *
	 * 스코프는 스레드마다 독립이고 중첩해도 안전하다(가장 바깥 스코프가 수명을 갖는다).
	 * 표는 Tool 원시 포인터를 키로 쓴다 — 전제는 "스코프가 살아 있는 동안 그 Tool 들도 살아
	 * 있다"이고, 자식이 그 사이에 파괴되지 않으므로 오늘 성립한다. 스코프를 아래 두 용도 밖으로
	 * 넓히려면 이 전제부터 다시 봐야 한다.
	 * 스코프 안에서 라이선스 상태가 바뀌어도 판정은 갱신되지 않는다 — 한 번의 작업 동안 판정이
	 * 흔들리지 않는 편이 낫다는 판단이다.
	 *
	 * **허용 용도는 둘이다.** 둘 다 (1) 시작과 끝이 분명한 한 번의 작업이고 (2) 그 사이에 Tool 이
	 * 파괴되지 않으며 (3) 그동안 판정이 흔들리지 않는 편이 나은 단위다. 이 셋을 만족하지 않는
	 * 자리에서 열면 위 전제가 깨진다.
	 *  1. **실행 단위** — Job/ToolGroup 한 번의 실행.
	 *  2. **레이아웃 빌드 단위** — JobEditor 행 목록을 한 번 조립하는 동안
	 *     (RigelPipelineUI 의 JobEditorLayoutModel::buildRows).
	 *
	 * @note **캐시되는 것은 group 행뿐이다.** 조회와 기록이 rgCanExecutePipelineToolUnderLicense()
	 * 안에서만 일어나므로, leaf 를 isAvailableUnderCurrentLicense() 로 직접 판정하는 소비자는 캐시를
	 * 타지 않는다. leaf 술어는 재귀가 없어 값이 싸므로 지장이 없다.
	 * @note 저장소가 벡터 선형 탐색 + raw 포인터 키라, **행마다 다른 Tool 이면 조회가 O(n^2)** 다.
	 * 이득은 같은 자식 집합이 되풀이 나타날 때 나온다. 행 수십 규모에서는 무시할 수준이지만,
	 * 항목이 수천인 자리에서 쓰려면 저장소부터 바꿔야 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ScopedPipelineLicenseDecisionCache
	{
	public:
		ScopedPipelineLicenseDecisionCache();
		~ScopedPipelineLicenseDecisionCache();

		ScopedPipelineLicenseDecisionCache(const ScopedPipelineLicenseDecisionCache&) = delete;
		ScopedPipelineLicenseDecisionCache& operator=(const ScopedPipelineLicenseDecisionCache&) = delete;
	};

	/**
	 * @brief PipelineToolGroup을 생성하는 기본 Factory.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolGroupFactory : public PipelineToolFactory
	{
	public:
		using Self = PipelineToolGroupFactory;
		using Pointer = PipelineToolGroupFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineToolGroupFactory);

	public:
		~PipelineToolGroupFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

		/// Factory 는 **빈** group 을 만든다. 요구는 나중에 담기는 자식이 갖고, 판정은
		/// PipelineToolGroup::isAvailableUnderCurrentLicense() 가 한다. 여기서 항상
		/// true 인 것은 의도이며 선언 누락이 아니다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		PipelineToolGroupFactory();
	};

	/**
	 * @brief ToolGroup preset 로드 중 보존할 수 있는 경고 정보이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineToolGroupPresetLoadWarning
	{
		String Code;
		String Message;
		String ToolTypeId;

		PipelineToolGroupPresetLoadWarning();
		PipelineToolGroupPresetLoadWarning(const String& code, const String& message,
			const String& toolTypeId = String());

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("code", Code),
				rgMakeNvp2("message", Message),
				rgMakeNvp2("toolTypeId", ToolTypeId));
		}
	};

	/**
	 * @brief 파일 기반 ToolGroup preset.
	 *
	 * Preset은 원본 파일 참조가 아니라 ToolGroup instance template을 보관한다.
	 * Job에 추가할 때는 createToolGroupInstance()로 deep copy를 만들어 사용한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolGroupPreset : public Object
	{
	public:
		using Self = PipelineToolGroupPreset;
		using Pointer = PipelineToolGroupPresetPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineToolGroupPreset);

	public:
		~PipelineToolGroupPreset() override;

		const String& getDisplayName() const;
		void setDisplayName(const String& displayName);

		const String& getCategory() const;
		void setCategory(const String& category);

		const String& getDescription() const;
		void setDescription(const String& description);

		unsigned int getVersion() const;

		PipelineToolGroupPtr getToolGroup() const;
		void setToolGroup(PipelineToolGroupPtr toolGroup);
		PipelineToolGroupPtr createToolGroupInstance() const;

		size_t numberOfLoadWarnings() const;
		const PipelineToolGroupPresetLoadWarning& getLoadWarning(size_t index) const;
		std::vector<PipelineToolGroupPresetLoadWarning> getLoadWarnings() const;
		void clearLoadWarnings();

		bool save(const String& fileName, ArchiveType archiveType = ArchiveJson) const;
		bool load(const String& fileName, ArchiveType archiveType = ArchiveJson);
		bool load(const String& fileName, PipelineToolRegistryPtr registry, ArchiveType archiveType = ArchiveJson);

	protected:
		PipelineToolGroupPreset();

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		ArchiveType resolveArchiveType(ArchiveType archiveType) const;
		void addLoadWarning(const String& code, const String& message, const String& toolTypeId = String());

	private:
		String m_displayName;
		String m_category;
		String m_description;
		unsigned int m_version;
		PipelineToolGroupPtr m_toolGroup;
		PipelineToolRegistryPtr m_deserializationRegistry;
		std::vector<PipelineToolGroupPresetLoadWarning> m_loadWarnings;
	};
}

rgRegisterSerializableClass(rg::PipelineToolGroup, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::PipelineToolGroupPreset, rg::Object, 1);
