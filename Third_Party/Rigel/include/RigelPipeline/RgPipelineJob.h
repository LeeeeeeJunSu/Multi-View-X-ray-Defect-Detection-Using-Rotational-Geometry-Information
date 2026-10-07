#pragma once
#include "RgPipelineGraph.h"
#include "RgPipelineProgressPreview.h"
#include "RgPipelineSerializationState.h"






namespace rg
{
	rgPointerDeclaration(PipelineToolRegistry);
	rgPointerDeclaration(PipelineToolGroup);
	// 배포 public header 는 자기가 쓰는 타입의 전방선언을 스스로 갖는다. 지금은
	// RgPipelineGraph.h → RgPipelineTool.h 를 타고 들어오지만 그 경로가 바뀌면 조용히 깨진다.
	// 중복 선언은 무해하다.
	rgPointerDeclaration(ComputationDevices);

	/**
	 * @brief PipelineJob 실행 진행률을 외부 객체에 통지하는 observer 인터페이스.
	 *
	 * PipelineProgressObserver는 동기/비동기 실행 중 현재 실행 Tool, Tool 인덱스, Job 전체 진행률,
	 * Tool 내부 진행률과 메시지를 받을 수 있게 한다. UI 또는 로그 계층은 이 인터페이스를 구현해
	 * PipelineJob에 등록한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineProgressObserver
	{
	public:
		/**
		 * @brief 진행률 observer를 소멸한다.
		 */
		virtual ~PipelineProgressObserver() = default;

		/**
		 * @brief PipelineJob 진행률 변경을 통지한다.
		 * @param job 진행 중인 Job.
		 * @param runningTool 현재 실행 중인 Tool.
		 * @param runningToolIndex 현재 실행 중인 Tool의 Job 내 인덱스.
		 * @param jobProgressPercent Job 전체 진행률 퍼센트.
		 * @param toolProgress 현재 Tool 내부 진행률.
		 * @param message 진행 상태 메시지.
		 */
		virtual void onPipelineProgress(PipelineJob* job, PipelineToolPtr runningTool, size_t runningToolIndex,
			float jobProgressPercent, float toolProgress, const String& message) = 0;
	};

	/**
	 * @brief PipelineJob 진행률 한 시점의 전체 상태를 담는 snapshot.
	 *
	 * OverallProgress/ToolProgress는 0~1 정규화 값이고, ToolIndex/ToolCount는 실행 plan 기준
	 * 위치/총개수이다. GraphIndex는 Job graph 내 Tool 위치이며 결과 조회에 사용한다.
	 * HasPreview는 항상 Preview의 nullptr 여부와 일치한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineProgressSnapshot
	{
		PipelineToolPtr Tool; ///< 현재 실행 중인 Tool.
		size_t GraphIndex = static_cast<size_t>(-1); ///< Job graph 내 Tool 인덱스.
		size_t ToolIndex = static_cast<size_t>(-1); ///< 실행 plan 내 0-based 위치.
		size_t ToolCount = 0; ///< 실행 plan에 포함된 Tool 총개수.
		size_t CompletedToolCount = 0; ///< 성공적으로 완료된 실행 plan Tool 개수.
		float OverallProgress = 0.0f; ///< Job 전체 진행률(0~1).
		float ToolProgress = 0.0f; ///< 현재 Tool 내부 진행률(0~1).
		String Message; ///< 진행 상태 메시지.
		bool IsProgressUpdate = false; ///< 일반 progress throttle을 통과한 snapshot이면 true이다.
		PipelineProgressPreviewSnapshotPtr Preview; ///< 새 revision의 transient preview.
		bool HasPreview = false; ///< Preview가 nullptr이 아니면 true이다.
		PipelineProgressPreviewRuntimeControlPtr PreviewRuntimeControl; ///< 실행 중 preview 옵션 capability.
		String ToolName; ///< UI display name for the current progress item.
		String ToolPath; ///< UI display path including ToolGroup child context.
		std::vector<PipelineProgressLevel> ProgressLevels; ///< 현재 Tool이 제공한 구조화된 하위 진행 단계.
	};

	/**
	 * @brief PipelineProgressSnapshot을 받는 진행률 observer 인터페이스.
	 *
	 * 비동기 실행 시 worker thread에서 호출되므로, UI 계층은 자체 thread로 marshalling해야 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineProgressSnapshotObserver
	{
	public:
		/**
		 * @brief snapshot observer를 소멸한다.
		 */
		virtual ~PipelineProgressSnapshotObserver() = default;

		/**
		 * @brief 진행률 snapshot 변경을 통지한다.
		 * @param job 진행 중인 Job.
		 * @param snapshot 현재 진행률 snapshot.
		 */
		virtual void onPipelineProgressSnapshot(PipelineJob* job, const PipelineProgressSnapshot& snapshot) = 0;
	};


	rgPointerDeclaration(PipelineJob);

	enum class PipelineJobPackageStatus
	{
		Succeeded,
		MissingPackageFolder,
		PackageFolderCreateFailed,
		AssetsFolderCreateFailed,
		JobFileWriteFailed,
		JobFileReadFailed,
		MissingRegistry,
		InvalidJobState,
		MissingToolFactory,
		AssetSaveFailed,
		AssetLoadFailed,
		JobIsRunning
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineJobPackageDiagnostic
	{
		PipelineJobPackageStatus Status;
		String Message;
		String Path;

		PipelineJobPackageDiagnostic();
		PipelineJobPackageDiagnostic(PipelineJobPackageStatus status,
			const String& message = String(), const String& path = String());
		bool succeeded() const;
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineJobPackageLoadResult
	{
		PipelineJobPackageDiagnostic Diagnostic;
		PipelineJobPtr Job;

		PipelineJobPackageLoadResult();
		PipelineJobPackageLoadResult(const PipelineJobPackageDiagnostic& diagnostic,
			PipelineJobPtr job = nullptr);
		bool succeeded() const;
	};

	/**
	 * @brief PipelineTool들을 순서와 연결 그래프로 묶어 실행하는 파이프라인 작업 단위.
	 *
	 * PipelineJob은 Tool 목록, stable node ID, 터미널 연결, 영상 intensity parameter domain,
	 * 실행 결과 캐시, 진행률과 비동기 실행 상태를 관리한다. Job은 연결 그래프에서 필요한 Tool 실행
	 * 순서를 계산하고, source 출력 데이터를 target 입력으로 전달한 뒤 각 Tool의 run()을 호출한다.
	 * 저장/복원 API는 ToolRegistry를 통해 Tool type ID를 실제 Tool 인스턴스로 재구성한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineJob : public Object
	{
	public:
		using Self = PipelineJob;
		using Pointer = PipelineJobPtr;

		/**
		 * @brief 기본 intensity parameter domain을 사용하는 새 PipelineJob을 생성한다.
		 * @return 새 PipelineJob.
		 */
		static Pointer New();
		rgClassNameMacro(PipelineJob);

		/**
		 * @brief 지정한 intensity parameter domain을 사용하는 새 PipelineJob을 생성한다.
		 * @param imageIntensityParameterDomain Job에 포함될 Tool들에 적용할 intensity parameter domain.
		 * @return 새 PipelineJob.
		 */
		static Pointer New(PipelineImageIntensityParameterDomain imageIntensityParameterDomain);

	public:
		/**
		 * @brief PipelineJob을 소멸한다.
		 */
		~PipelineJob() override;

		/**
		 * @brief 구성 변경 revision을 반환한다. 실행 데이터와 결과 갱신은 제외한다.
		 * @details 저장되지 않는 값이며, 파라미터 직접 편집과 별도 메타데이터의 값 비교를 대체하지 않는다.
		 */
		ModifiedTimeType getConfigurationRevision() const;

		/** @brief 기존 수정 시각과 구성 변경 revision을 함께 갱신한다. */
		void modified() override;

		/**
		 * @brief Job의 Tool, 연결, 설정을 복사한 새 Job을 생성한다.
		 * @return 복사된 Job.
		 */
		PipelineJobPtr copy() const;

		/**
		 * @brief 다른 Job의 Tool, 연결, 설정을 현재 Job에 복사한다.
		 * @param rhs 복사할 원본 Job.
		 */
		void copyFrom(const PipelineJob* rhs);

		/**
		 * @brief 다른 Job과 Tool 구성, 연결, 설정이 같은지 비교한다.
		 * @param rhs 비교할 Job.
		 * @return 동등하면 true이다.
		 */
		bool equals(const PipelineJob* rhs) const;

		/**
		 * @brief 다른 Job 포인터와 Tool 구성, 연결, 설정이 같은지 비교한다.
		 * @param rhs 비교할 Job 포인터.
		 * @return 동등하면 true이다.
		 */
		bool equals(PipelineJobPtr rhs) const { return equals(rhs.get()); }

		/**
		 * @brief Job을 파일로 저장한다.
		 * @param fileName 저장할 파일 이름.
		 * @param archiveType 사용할 serialization archive 형식.
		 * @return 저장에 성공하면 true이다.
		 */
		bool save(const String& fileName, ArchiveType archiveType = ArchiveAuto) const;

		/**
		 * @brief 기본 Tool 레지스트리로 Job 파일을 로드한다.
		 * @param fileName 로드할 파일 이름.
		 * @param archiveType 사용할 serialization archive 형식.
		 * @return 로드에 성공하면 true이다.
		 */
		bool load(const String& fileName, ArchiveType archiveType = ArchiveAuto);

		/**
		 * @brief 지정한 Tool 레지스트리로 Job 파일을 로드한다.
		 * @param fileName 로드할 파일 이름.
		 * @param registry 저장된 Tool type ID를 생성할 레지스트리.
		 * @param archiveType 사용할 serialization archive 형식.
		 * @return 로드에 성공하면 true이다.
		 */
		bool load(const String& fileName, PipelineToolRegistryPtr registry, ArchiveType archiveType = ArchiveAuto);

		PipelineJobPackageDiagnostic savePackage(const String& folder) const;
		PipelineJobPackageDiagnostic loadPackage(const String& folder, PipelineToolRegistryPtr registry);
		static PipelineJobPackageLoadResult LoadPackage(const String& folder, PipelineToolRegistryPtr registry);

		bool saveState(PipelineSerializedJobState& state,
			const PipelineSerializationContext* context = nullptr) const;
		bool loadState(const PipelineSerializedJobState& state, PipelineToolRegistryPtr registry,
			const PipelineSerializationContext* context = nullptr,
			String* errorMessage = nullptr);

		/**
		 * @brief Job이 소유한 모든 Tool의 외부 asset 파일을 저장한다.
		 * @param context 직렬화 대상 폴더 정보.
		 * @param errorMessage 실패 사유를 받을 문자열. 필요 없으면 nullptr이다.
		 * @return 저장에 성공하면 true이다.
		 */
		bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const;

		/**
		 * @brief Job이 소유한 모든 Tool의 외부 asset 파일을 복원한다.
		 * @param context 직렬화 대상 폴더 정보.
		 * @param errorMessage 실패 사유를 받을 문자열. 필요 없으면 nullptr이다.
		 * @return 복원에 성공하면 true이다.
		 */
		bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr);

		/**
		 * @brief Job 이름을 반환한다.
		 * @return Job 이름.
		 */
		const String& getName() const;

		/**
		 * @brief Job 이름을 설정한다.
		 * @param name 새 Job 이름.
		 */
		void setName(const String& name);

		/**
		 * @brief Job의 영상 intensity parameter domain을 반환한다.
		 * @return intensity parameter domain.
		 */
		PipelineImageIntensityParameterDomain getImageIntensityParameterDomain() const;

		/**
		 * @brief Tool을 Job 끝에 추가한다.
		 * @param tool 추가할 Tool.
		 * @param progressWeight 진행률 계산에 사용할 Tool 가중치.
		 */
		void addTool(PipelineToolPtr tool, float progressWeight = 1.0f);

		/**
		 * @brief Tool을 지정한 위치에 삽입한다.
		 * @param index 삽입 위치.
		 * @param tool 삽입할 Tool.
		 * @param progressWeight 진행률 계산에 사용할 Tool 가중치.
		 * @return 삽입에 성공하면 true이다.
		 */
		bool insertTool(size_t index, PipelineToolPtr tool, float progressWeight = 1.0f);

		/**
		 * @brief 지정한 위치의 Tool을 제거한다.
		 * @param index 제거할 Tool 인덱스.
		 * @return 제거에 성공하면 true이다.
		 */
		bool removeTool(size_t index);

		/**
		 * @brief Tool을 다른 위치로 이동한다.
		 * @param fromIndex 이동할 Tool의 현재 인덱스.
		 * @param toIndex 이동할 대상 인덱스.
		 * @return 이동에 성공하면 true이다.
		 */
		bool moveTool(size_t fromIndex, size_t toIndex);

		/**
		 * @brief 지정한 위치의 Tool을 새 Tool로 교체한다.
		 * @param index 교체할 Tool 인덱스.
		 * @param tool 새 Tool.
		 * @return 교체에 성공하면 true이다.
		 */
		bool replaceTool(size_t index, PipelineToolPtr tool);

		/**
		 * @brief 모든 Tool과 연결을 제거한다.
		 */
		void clearTools();

		/**
		 * @brief 다른 Job의 graph 전체를 현재 Job으로 deep copy한다.
		 * @details Existing tools and runtime result/cache are cleared, so existing
		 * terminal connection state also disappears. Tool pointers are not shared.
		 * Source NodeIds and connection topology are restored in the copied graph.
		 * This API is not for copying, pasting, or merging a subset of Tools.
		 * @param job Tool graph를 복사할 원본 Job. nullptr이면 현재 tools/runtime state를 비운다.
		 */
		void copyToolsFrom(PipelineJobPtr job);

		/**
		 * @brief Job에 포함된 Tool 개수를 반환한다.
		 * @return Tool 개수.
		 */
		size_t numberOfTools() const;

		/**
		 * @brief 인덱스로 Tool을 반환한다.
		 * @param index 조회할 Tool 인덱스.
		 * @return Tool 포인터. 범위를 벗어나면 nullptr이다.
		 */
		PipelineToolPtr getTool(size_t index) const;

		/**
		 * @brief 인덱스로 Tool 노드 ID를 반환한다.
		 * @param index 조회할 Tool 인덱스.
		 * @return Tool 노드 ID. 범위를 벗어나면 InvalidPipelineToolNodeId이다.
		 */
		PipelineToolNodeId getToolNodeId(size_t index) const;

		/**
		 * @brief Tool 노드 ID로 Tool 인덱스를 반환한다.
		 * @param nodeId 조회할 Tool 노드 ID.
		 * @return Tool 인덱스. 찾지 못하면 static_cast<size_t>(-1)이다.
		 */
		size_t getToolIndexByNodeId(PipelineToolNodeId nodeId) const;

		/**
		 * @brief Tool 노드 ID로 Tool을 반환한다.
		 * @param nodeId 조회할 Tool 노드 ID.
		 * @return Tool 포인터. 찾지 못하면 nullptr이다.
		 */
		PipelineToolPtr getToolByNodeId(PipelineToolNodeId nodeId) const;

		String getToolName(size_t index) const;
		String getToolNameByNodeId(PipelineToolNodeId nodeId) const;
		String getToolParameterScopeKey(size_t index) const;
		String getToolParameterScopeKeyByNodeId(PipelineToolNodeId nodeId) const;
		std::vector<String> getToolParameterScopePath(PipelineToolPtr tool) const;
		PipelineToolPtr findToolByParameterScopePath(const std::vector<String>& scopePath) const;
		PipelineToolPtr getTool(const String& name) const;
		PipelineToolNodeId getToolNodeId(const String& name) const;
		size_t getToolIndex(const String& name) const;
		String makeUniqueToolName(const String& baseName) const;
		PipelineToolNameValidationResult validateToolName(const String& name,
			PipelineToolNodeId selfNodeId = InvalidPipelineToolNodeId) const;
		/**
		 * @brief 직접 소유 Tool의 사용자 이름을 검증하여 변경한다.
		 * @param nodeId 이 Job에서 변경할 stable node ID.
		 * @param newName ASCII 공백을 정리할 새 이름. UTF-16 128단위 제한과 형제 이름의
		 * ASCII 대소문자 무시 중복 검사를 적용하며 자동 suffix는 붙이지 않는다.
		 * @return 정규화된 이름과 검증 결과. 실패하면 기존 이름을 보존한다.
		 * @details 실제 변경에만 Object 수정 시각을 갱신한다. 이름은 metadata이므로
		 * configuration revision, NodeId, parameter scope, 연결과 실행 cache는 유지한다.
		 */
		PipelineToolNameValidationResult renameTool(PipelineToolNodeId nodeId, const String& newName);

		/**
		 * @brief Tool 진행률 가중치를 반환한다.
		 * @param index 조회할 Tool 인덱스.
		 * @return 진행률 가중치. 범위를 벗어나면 0이다.
		 */
		float getToolProgressWeight(size_t index) const;

		/**
		 * @brief Tool 진행률 가중치를 설정한다.
		 * @param index 설정할 Tool 인덱스.
		 * @param progressWeight 새 진행률 가중치.
		 * @return 설정에 성공하면 true이다.
		 */
		bool setToolProgressWeight(size_t index, float progressWeight);

		/**
		 * @brief Tool 노드 ID로 Tool을 다른 위치로 이동한다.
		 * @param nodeId 이동할 Tool 노드 ID.
		 * @param toIndex 이동할 대상 인덱스.
		 * @return 이동에 성공하면 true이다.
		 */
		bool moveToolByNodeId(PipelineToolNodeId nodeId, size_t toIndex);

		PipelineParameterOperationResult saveSchema(const String& folder) const;
		PipelineParameterOperationResult loadSchema(const String& folder, PipelineToolRegistryPtr registry);
		PipelineParameterOperationResult saveParameter(const String& fileName) const;
		PipelineParameterOperationResult loadParameter(const String& fileName);

		/**
		 * @brief source 출력 터미널과 target 입력 터미널을 연결할 수 있는지 검증한다.
		 * @param sourceTool source Tool.
		 * @param sourceOutputId source 출력 터미널 ID.
		 * @param targetTool target Tool.
		 * @param targetInputId target 입력 터미널 ID.
		 * @return 연결 검증 결과.
		 */
		PipelineConnectionResult canConnect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId) const;

		/**
		 * @brief source 출력 터미널과 target 입력 터미널을 연결하고 상세 결과를 반환한다.
		 * @param sourceTool source Tool.
		 * @param sourceOutputId source 출력 터미널 ID.
		 * @param targetTool target Tool.
		 * @param targetInputId target 입력 터미널 ID.
		 * @return 연결 수행 결과.
		 */
		PipelineConnectionResult connectWithResult(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief source 출력 터미널과 target 입력 터미널을 연결한다.
		 * @param sourceTool source Tool.
		 * @param sourceOutputId source 출력 터미널 ID.
		 * @param targetTool target Tool.
		 * @param targetInputId target 입력 터미널 ID.
		 * @return 연결에 성공하면 true이다.
		 */
		bool connect(PipelineToolPtr sourceTool, const String& sourceOutputId,
			PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief target 입력 터미널의 source 연결을 해제한다.
		 * @param targetTool 연결을 해제할 target Tool.
		 * @param targetInputId target 입력 터미널 ID.
		 * @return 연결 해제에 성공하면 true이다.
		 */
		bool disconnect(PipelineToolPtr targetTool, const String& targetInputId);

		/**
		 * @brief Job에 존재하는 모든 터미널 연결을 반환한다.
		 * @return 연결 목록.
		 */
		std::vector<PipelineConnection> getConnections() const;

		/**
		 * @brief 지정한 target Tool 실행에 필요한 실행 계획을 생성한다.
		 * @param targetTool 실행 대상 Tool.
		 * @return target Tool의 선행 의존성을 포함한 실행 순서.
		 */
		std::vector<PipelineToolPtr> buildExecutionPlan(PipelineToolPtr targetTool) const;

		/**
		 * @brief Job 전체를 동기 실행한다.
		 * @return Job 실행 결과.
		 */
		PipelineRunResultPtr run();

		/**
		 * @brief Job 전체를 동기 실행한다.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return Job 실행 결과.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent);

		/**
		 * @brief 지정한 target Tool까지 필요한 Tool만 동기 실행한다.
		 * @param targetTool 실행 대상 Tool.
		 * @return target Tool 실행 계획의 실행 결과.
		 */
		PipelineRunResultPtr run(PipelineToolPtr targetTool);

		/**
		 * @brief 지정한 target Tool까지 필요한 Tool만 동기 실행한다.
		 * @param targetTool 실행 대상 Tool.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return target Tool 실행 계획의 실행 결과.
		 */
		PipelineRunResultPtr run(PipelineToolPtr targetTool, Win32Event& stopEvent);

		/**
		 * @brief Job과 Tool의 마지막 실행 결과 및 입력 snapshot 캐시를 무효화한다.
		 */
		void invalidateRunCache();

		/**
		 * @brief Tool의 in-place 실행 허가 정책을 설정한다.
		 * @details 런타임 전용 디버그 스위치이며 기본값은 true이다. 실행 직전에 내부 ToolGroup과
		 * 중첩 그룹까지 전파된다.
		 * @param enabled 허가를 허용하면 true.
		 */
		void setInPlaceExecutionEnabled(bool enabled);

		/**
		 * @brief Tool의 in-place 실행 허가 정책을 반환한다.
		 * @return 허가가 허용되어 있으면 true이다.
		 */
		bool isInPlaceExecutionEnabled() const;

		/**
		 * @brief 이 Job 이 실행할 Tool 들에 지시할 계산 디바이스 집합을 설정한다.
		 * @details 앱이 소유하는 실행 환경 값이다. Job 은 실행 직전에 각 Tool 에 주입하고 실행이
		 * 끝나면(예외 경로 포함) 원래 값을 되돌리며, ToolGroup 이 자식에 이어서 전파한다.
		 * 지정하지 않으면 Tool 이 시스템의 모든 디바이스로 폴백한다.
		 *
		 * 세 함수가 이 값을 다르게 다루는 근거는 각자가 답하는 질문이 다르기 때문이다.
		 * - copy() = "같은 Job 인가" → **옮긴다.**
		 * - equals() = "같은 내용인가" → **보지 않는다.** GPU 가 다른 장비의 같은 Job 은 같은 Job 이다.
		 * - saveState() = "저장할 문서인가" → **넣지 않는다.** device id 는 장비마다 다르다.
		 * @param devices 사용할 디바이스 집합. nullptr 은 "지정 없음"이다.
		 */
		void setComputationDevices(ComputationDevicesPtr devices);

		/**
		 * @brief 이 Job 에 설정된 계산 디바이스 집합을 반환한다.
		 * @return 설정된 디바이스 집합. 지정이 없으면 nullptr 이다.
		 */
		ComputationDevicesPtr getComputationDevices() const;

		/**
		 * @brief Job 전체를 worker thread에서 비동기 실행한다.
		 * @return 실행 시작에 성공하면 true이다.
		 */
		bool startRunAsync();

		/**
		 * @brief 실행 중인 Job에 중지 요청을 보낸다.
		 */
		void stop();

		/**
		 * @brief 비동기 실행 thread가 끝날 때까지 기다리고 마지막 실행 결과를 반환한다.
		 * @return 마지막 실행 결과.
		 */
		PipelineRunResultPtr wait();

		/**
		 * @brief Job이 현재 실행 중인지 확인한다.
		 * @return 실행 중이면 true이다.
		 */
		bool isRunning() const;

		/**
		 * @brief 현재 실행 중인 Tool을 반환한다.
		 * @return 실행 중인 Tool. 없으면 nullptr이다.
		 */
		PipelineToolPtr getRunningTool() const;

		/**
		 * @brief 현재 실행 중인 Tool 인덱스를 반환한다.
		 * @return 실행 중인 Tool 인덱스. 없으면 static_cast<size_t>(-1)이다.
		 */
		size_t getRunningToolIndex() const;

		/**
		 * @brief Job 전체 진행률을 반환한다.
		 * @return 0부터 100까지의 진행률 퍼센트.
		 */
		float getProgressPercent() const;

		/**
		 * @brief 마지막 Job 실행 결과를 반환한다.
		 * @return 마지막 실행 결과. 없으면 nullptr이다.
		 */
		PipelineRunResultPtr getLastRunResult() const;

		/**
		 * @brief 마지막 실행에서 지정한 Tool의 경과 시간을 반환한다.
		 * @param index Tool 인덱스.
		 * @return 경과 시간 밀리초. 범위를 벗어나면 0이다.
		 */
		double getLastToolElapsedMilliseconds(size_t index) const;

		/**
		 * @brief 마지막 실행의 총 경과 시간을 반환한다.
		 * @return 전체 경과 시간 밀리초.
		 */
		double getLastTotalElapsedMilliseconds() const;

		/**
		 * @brief 진행률 observer를 추가한다.
		 * @param observer 추가할 observer. Job은 소유권을 갖지 않는다.
		 */
		void addProgressObserver(PipelineProgressObserver* observer);

		/**
		 * @brief 진행률 observer를 제거한다.
		 * @param observer 제거할 observer.
		 */
		void removeProgressObserver(PipelineProgressObserver* observer);

		/**
		 * @brief 진행률 snapshot observer를 추가한다.
		 * @param observer 추가할 observer. Job은 소유권을 갖지 않는다.
		 */
		void addProgressSnapshotObserver(PipelineProgressSnapshotObserver* observer);

		/**
		 * @brief 진행률 snapshot observer를 제거한다.
		 * @param observer 제거할 observer.
		 */
		void removeProgressSnapshotObserver(PipelineProgressSnapshotObserver* observer);

	protected:
		PipelineJob();

	private:
		struct Impl;

		PipelineRunResultPtr runInternal(Win32Event& stopEvent);
		PipelineRunResultPtr runInternal(Win32Event& stopEvent, const std::vector<PipelineToolPtr>& plan);
		bool initializeImageIntensityParameterDomain(PipelineImageIntensityParameterDomain domain);
		bool applyImageIntensityParameterDomain(PipelineToolPtr tool) const;
		void transferConnectedInputData(PipelineToolPtr tool) const;
		PipelineRunResultPtr makeToolStatusResult(PipelineRunStatus status, const String& message = String()) const;
		void attachJobRootReportSection(const PipelineRunResultPtr& result, const String& startedAt,
			double elapsedMilliseconds) const;
		bool isSuccessfulToolStatus(PipelineRunStatus status) const;
		bool copyFromIfNotRunning(const PipelineJob* rhs);
		void notifyProgress(PipelineToolPtr runningTool, size_t runningToolIndex, float toolProgress,
			const String& message, bool samplePreview = false, bool toolCompleted = false);
		bool saveToolSchema(PipelineToolPtr tool, PipelineToolSchemaState& state) const;
		bool loadToolSchema(const PipelineToolSchemaState& state, PipelineToolRegistryPtr registry,
			PipelineToolPtr& tool, PipelineParameterOperationResult* result = nullptr) const;
		bool saveToolGroupSchema(PipelineToolGroup* group, PipelineToolGroupSchemaState& state) const;
		bool loadToolGroupSchema(PipelineToolGroup* group, const PipelineToolGroupSchemaState& state,
			PipelineToolRegistryPtr registry, PipelineParameterOperationResult* result = nullptr) const;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

	private:
		std::unique_ptr<Impl> m_impl;
	};

	/**
	 * @brief Job의 Tool 목록과 연결 요약을 wide stream에 출력한다.
	 * @param os 출력 대상 wide stream.
	 * @param job 출력할 PipelineJob.
	 * @return 출력 stream.
	 */
	RIGELPIPELINE_API std::wostream& operator<<(std::wostream& os, const PipelineJob& job);
}

rgRegisterSerializableClass(rg::PipelineJob, rg::Object, 0);
