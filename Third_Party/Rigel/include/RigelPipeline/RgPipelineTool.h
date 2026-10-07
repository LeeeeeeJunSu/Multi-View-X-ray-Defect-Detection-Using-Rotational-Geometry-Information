#pragma once
#include "RgPipelineGraphicDataObject.h"
#include "RgPipelineImageDataObject.h"
#include "RgPipelineParameterDataObject.h"
#include "RgPipelineRunResult.h"
#include "RgPipelineSerializationState.h"
#include "RgPipelineTerminal.h"
#include "RigelCore/RgFeatureDefs.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelCore/RgThreadSync.h"




namespace rg
{
	rgPointerDeclaration(PipelineTool);
	rgPointerDeclaration(PipelineToolRegistry);
	// 실행 환경 값이라 헤더에서는 전방선언만 한다. 정의는 .cpp 에서 include 한다.
	rgPointerDeclaration(ComputationDevices);

	enum class PipelineToolPackageStatus
	{
		Succeeded,
		MissingPackageFolder,
		PackageFolderCreateFailed,
		AssetsFolderCreateFailed,
		ToolFileWriteFailed,
		ToolFileReadFailed,
		MissingRegistry,
		InvalidToolState,
		MissingToolFactory,
		AssetSaveFailed,
		AssetLoadFailed
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineToolPackageDiagnostic
	{
		PipelineToolPackageStatus Status;
		String Message;
		String Path;

		PipelineToolPackageDiagnostic();
		PipelineToolPackageDiagnostic(PipelineToolPackageStatus status,
			const String& message = String(), const String& path = String());
		bool succeeded() const;
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineToolPackageLoadResult
	{
		PipelineToolPackageDiagnostic Diagnostic;
		PipelineToolPtr Tool;

		PipelineToolPackageLoadResult();
		PipelineToolPackageLoadResult(const PipelineToolPackageDiagnostic& diagnostic,
			PipelineToolPtr tool = nullptr);
		bool succeeded() const;
	};

	RIGELPIPELINE_API bool validatePipelineToolRegistryRecursive(PipelineToolPtr tool,
		PipelineToolRegistryPtr registry);

	/**
	 * @brief PipelineTool이 파이프라인 안에서 수행하는 역할을 나타낸다.
	 */
	enum class PipelineToolKind
	{
		Source, ///< 외부 또는 내부 소스에서 데이터를 생성한다.
		Filter, ///< 입력 데이터를 받아 변환하거나 분석한다.
		Sink ///< 입력 데이터를 파일, 외부 시스템, 저장소 등으로 내보낸다.
	};

	/**
	 * @brief Tool 진행률 안의 구조화된 하위 단계를 나타낸다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineProgressLevel
	{
		String Id; ///< UI가 라벨을 해석하는 안정적인 단계 ID.
		String Phase; ///< 같은 단계 안에서 현재 동작을 구분하는 phase ID.
		size_t Completed = 0; ///< 완료된 논리 단위 수.
		size_t Total = 0; ///< 전체 논리 단위 수. 0이면 해당 단계를 표시하지 않는다.
		size_t Current = 0; ///< 현재 실행 중인 1-based 논리 단위 번호. 0이면 현재 단위가 없다.
	};

	/**
	 * @brief Tool이 입력 ROI를 지원하는 방식을 나타낸다.
	 */
	enum class PipelineToolRoiSupport
	{
		None, ///< ROI 입력을 지원하지 않는다.
		Optional, ///< ROI 입력을 선택적으로 사용할 수 있다.
		Required ///< 실행에 ROI 입력이 필요하다.
	};

	/**
	 * @brief PipelineTool 입력 region으로 허용되는 그래픽 geometry 종류이다.
	 */
	enum class PipelineRegionGeometryType
	{
		Box,
		RotatedBox,
		Circle,
		Ellipse,
		Box3D,
		Sphere3D
	};

	/**
	 * @brief 영상 intensity 파라미터 값을 해석하는 domain이다.
	 */
	enum class PipelineInputRegionCountPolicy
	{
		Variable,
		Fixed
	};

	enum class PipelineInputRegionEditPolicy
	{
		Editable,
		ReadOnly
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineInputRegionSlot
	{
		String id;
		String displayName;
		PipelineRegionGeometryType type;
		bool required;

		PipelineInputRegionSlot();
		PipelineInputRegionSlot(const String& id_, const String& displayName_,
			PipelineRegionGeometryType type_, bool required_ = true);

	private:
		friend class cereal::access;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			int geometryType = static_cast<int>(type);
			archive(
				rgMakeNvp2("id", id),
				rgMakeNvp2("displayName", displayName),
				rgMakeNvp2("type", geometryType),
				rgMakeNvp2("required", required));
			type = static_cast<PipelineRegionGeometryType>(geometryType);
		}
	};

	enum class PipelineImageIntensityParameterDomain
	{
		AbsoluteValue, ///< 파라미터 값을 절대 intensity 값으로 해석한다.
		Delta ///< 파라미터 값을 영상 intensity 범위에 대한 정규화 delta로 해석한다.
	};

	/**
	 * @brief 영상 intensity 파라미터가 담당하는 역할이다.
	 */
	enum class PipelineImageIntensityParameterRole
	{
		Value, ///< 기준 intensity 값을 나타낸다.
		Delta ///< intensity 변화량을 나타낸다.
	};

	/**
	 * @brief 파이프라인에서 실행 가능한 모든 Tool의 추상 기반 클래스.
	 *
	 * PipelineTool은 Tool의 식별자, category, 입력/출력 터미널, 파라미터, ROI, bypass,
	 * 실행 캐시와 표시 설정을 한 곳에서 관리한다. 파생 Tool은 생성자에서 metadata, 터미널,
	 * 파라미터를 구성하고 run()과 copy()를 구현한다. PipelineJob은 이 공통 API를 사용해
	 * Tool 연결, 입력 전달, 실행 순서 결정, 진행률 보고, 결과 캐시 무효화를 수행한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineTool : public Object
	{
	public:
		using Self = PipelineTool;
		using Pointer = PipelineToolPtr;

		rgClassNameMacro(PipelineTool);

	public:
		/**
		 * @brief 파이프라인 Tool을 소멸한다.
		 */
		~PipelineTool() override;

		/**
		 * @brief 구성 변경 revision을 반환한다. 실행 데이터와 결과 갱신은 제외한다.
		 * @details 저장되지 않는 값이며, 파라미터 직접 편집과 별도 메타데이터의 값 비교를 대체하지 않는다.
		 */
		ModifiedTimeType getConfigurationRevision() const;

		/** @brief 기존 수정 시각과 구성 변경 revision을 함께 갱신한다. */
		void modified() override;

		// Lifecycle and state persistence
		/**
		 * @brief Tool을 실행하고 결과를 생성한다.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return Tool 실행 결과.
		 */
		virtual PipelineRunResultPtr run(Win32Event& stopEvent) = 0;

		/**
		 * @brief Tool의 편집 가능한 상태와 구성을 복사한 새 Tool을 만든다.
		 * @return 복사된 Tool.
		 */
		virtual PipelineToolPtr copy() const = 0;

		/**
		 * @brief 실행에 필요한 학습 패턴이 준비되었는지 알린다.
		 * @details 패턴형 Tool이 패턴 미설정이면 Run 제출을 차단하기 위한 게이트다.
		 * 패턴 개념이 없는 Tool은 항상 준비된 것으로 본다(기본 true).
		 * @return 실행 가능하면 true이다.
		 */
		virtual bool hasRequiredPattern() const { return true; }

		/**
		 * @brief 현재 라이선스에서 이 Tool 이 **완전히** 허가되었는지 반환한다.
		 * @details Factory 쪽과 달리 기본 구현을 둔다. Tool 인스턴스는 Group 이 자식을 훑을 때처럼
		 * 타입을 모르는 채 질의되므로, 요구가 없는 Tool 이 대다수다. 기본 구현은 생성자에서
		 * setRequiredLicenseFeature() 로 선언한 요구를 rgSupportFeature() 로 판정하고, 선언이
		 * 없으면 true 를 돌려준다.
		 *
		 * @note 이 값은 "이 Tool 이 자기 알고리즘을 돌 수 있는가"다. **실행 가능성과 다르다** —
		 * bypass 를 지원하는 Tool 은 미가용이어도 우회 실행으로 Job 을 완주시킨다. 실행 가능성은
		 * rgCanExecutePipelineToolUnderLicense() 가 답한다.
		 *
		 * @note 집행이 아니라 메타데이터라는 점은 Factory 와 같다 — 실제 차단은 알고리즘 진입점의
		 * rgSupportFeature() 게이트가 한다.
		 * @return 현재 라이선스로 실행 가능하면 true 이다(기본 true).
		 */
		virtual bool isAvailableUnderCurrentLicense() const;

		/**
		 * @brief 미가용 사유를 사용자 표시용 문자열로 반환한다.
		 * @return 미가용 사유. 가용하거나 사유를 제공하지 않으면 빈 문자열이다.
		 */
		virtual String getLicenseRequirementMessage() const;

		/**
		 * @brief 다른 Tool의 상태를 현재 Tool에 복사한다.
		 * @param rhs 복사할 원본 Tool.
		 */
		virtual void copyFrom(const PipelineTool* rhs);

		/**
		 * @brief 다른 Tool과 편집 가능한 상태가 같은지 비교한다.
		 * @param rhs 비교할 Tool.
		 * @return 동등하면 true이다.
		 */
		virtual bool equals(const PipelineTool* rhs) const;

		/**
		 * @brief 다른 Tool 포인터와 편집 가능한 상태가 같은지 비교한다.
		 * @param rhs 비교할 Tool 포인터.
		 * @return 동등하면 true이다.
		 */
		bool equals(PipelineToolPtr rhs) const { return equals(rhs.get()); }

		/**
		 * @brief Tool 상태를 문자열 필드 목록으로 저장한다.
		 * @param fields 저장된 key/value 필드를 받을 벡터.
		 * @return 저장에 성공하면 true이다.
		 */
		virtual bool saveState(PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) const;

		/**
		 * @brief 문자열 필드 목록에서 Tool 상태를 복원한다.
		 * @param fields 복원할 key/value 필드 목록.
		 * @return 복원에 성공하면 true이다.
		 */
		virtual bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr);
		/**
		 * @brief Tool이 소유한 외부 asset 파일을 package 폴더에 저장한다.
		 * @param context 직렬화 대상 폴더 정보.
		 * @param errorMessage 실패 사유를 받을 문자열. 필요 없으면 nullptr이다.
		 * @return 저장에 성공하면 true이다.
		 */
		virtual bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const;

		/**
		 * @brief package 폴더에서 Tool의 외부 asset 파일을 복원한다.
		 * @param context 직렬화 대상 폴더 정보.
		 * @param errorMessage 실패 사유를 받을 문자열. 필요 없으면 nullptr이다.
		 * @return 복원에 성공하면 true이다.
		 */
		virtual bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr);

		static PipelineToolPackageDiagnostic SavePackage(const String& folder, PipelineToolPtr tool);
		static PipelineToolPackageLoadResult LoadPackage(const String& folder, PipelineToolRegistryPtr registry);

		PipelineParameterOperationResult saveSchema(const String& folder) const;
		PipelineParameterOperationResult loadSchema(const String& folder, PipelineToolRegistryPtr registry);
		PipelineParameterOperationResult saveParameter(const String& fileName) const;
		PipelineParameterOperationResult loadParameter(const String& fileName);

		// Identity and tool metadata
		/**
		 * @brief Tool 고유 ID를 반환한다.
		 * @return Tool ID.
		 */
		const String& getId() const;

		/**
		 * @brief Tool category를 반환한다.
		 * @return Tool category.
		 */
		const String& getCategory() const;

		/**
		 * @brief Tool 설명을 반환한다.
		 * @return Tool 설명 문자열.
		 */
		const String& getDescription() const;

		/**
		 * @brief Tool 역할 종류를 반환한다.
		 * @return Source, Filter, Sink 중 하나.
		 */
		PipelineToolKind getToolKind() const;

		// Region-of-interest support
		/**
		 * @brief Tool의 ROI 지원 정책을 반환한다.
		 * @return ROI 지원 정책.
		 */
		PipelineToolRoiSupport getRoiSupport() const;

		/**
		 * @brief ROI 입력을 지원하는지 확인한다.
		 * @return Optional 또는 Required이면 true이다.
		 */
		bool supportsInputRegions() const;

		/**
		 * @brief 입력 ROI로 허용되는 그래픽 geometry 종류를 반환한다.
		 * @return 허용된 ROI geometry 종류 목록.
		 */
		std::vector<PipelineRegionGeometryType> getAllowedInputRegionGeometryTypes() const;

		PipelineInputRegionCountPolicy getInputRegionCountPolicy() const;
		PipelineInputRegionEditPolicy getInputRegionEditPolicy() const;
		std::vector<PipelineInputRegionSlot> getInputRegionSlots() const;

		/**
		 * @brief Tool 내부에 직접 설정된 입력 ROI를 반환한다.
		 * @return 로컬 입력 ROI 데이터.
		 */
		PipelineGraphicDataObjectPtr getLocalInputRegions() const;

		/**
		 * @brief Tool 내부에 직접 사용할 입력 ROI를 설정한다.
		 * @param regions 설정할 ROI graphics 데이터.
		 */
		void setLocalInputRegions(PipelineGraphicDataObjectPtr regions);

		/**
		 * @brief 연결된 입력 ROI 또는 로컬 ROI를 고려한 유효 입력 ROI를 반환한다.
		 * @return 실제 실행에 사용할 ROI graphics 데이터.
		 */
		PipelineGraphicDataObjectPtr getEffectiveInputRegions() const;

		/**
		 * @brief 입력 ROI가 입력 터미널 데이터에 바인딩되어 있는지 확인한다.
		 * @return 입력 터미널 데이터가 ROI source이면 true이다.
		 */
		bool isInputRegionBoundToInput() const;

		// Parameters
		/**
		 * @brief Tool 파라미터 그룹을 읽기 전용으로 반환한다.
		 * @return 파라미터 그룹.
		 */
		const ParameterGroup& getParameters() const;

		/**
		 * @brief Tool 파라미터 그룹을 반환한다.
		 * @return 수정 가능한 파라미터 그룹.
		 */
		ParameterGroup& getParameters();
		PipelineParameterVisibilityState getParameterVisibilityState() const;
		bool setParameterVisibilityState(const PipelineParameterVisibilityState& state);
		SigConnectionPtr connectParameterVisibilityChanged(std::function<void()> callback);
		bool isParameterDeployVisible(const String& parameterPath) const;
		bool setParameterDeployVisible(const String& parameterPath, bool visible);
		std::vector<String> getLeafParameterPaths() const;
		String getParameterPath(const std::vector<size_t>& indexPath) const;
		int getEffectiveParameterVisibility(const std::vector<size_t>& indexPath) const;
		virtual void onParameterEdited(const std::vector<size_t>& indexPath);

		/**
		 * @brief Tool의 영상 intensity 파라미터 해석 domain을 반환한다.
		 * @return intensity 파라미터 domain.
		 */
		PipelineImageIntensityParameterDomain getImageIntensityParameterDomain() const;

		/**
		 * @brief 영상 intensity 파라미터 해석 domain이 초기화되었는지 확인한다.
		 * @return domain이 초기화되었으면 true이다.
		 */
		bool isImageIntensityParameterDomainInitialized() const;

		/**
		 * @brief 지정한 파라미터가 영상 intensity 파라미터인지 확인한다.
		 * @param parameterPath 확인할 파라미터 경로.
		 * @return intensity 파라미터이면 true이다.
		 */
		bool isImageIntensityParameter(const String& parameterPath) const;

		/**
		 * @brief 지정한 intensity 파라미터의 역할을 조회한다.
		 * @param parameterPath 조회할 파라미터 경로.
		 * @param role 조회된 역할을 받을 변수.
		 * @return 역할을 찾으면 true이다.
		 */
		bool getImageIntensityParameterRole(const String& parameterPath, PipelineImageIntensityParameterRole& role) const;

		// Terminals and data access
		/**
		 * @brief 입력 터미널 목록을 반환한다.
		 * @return 입력 터미널 목록.
		 */
		std::vector<PipelineTerminalPtr> getInputTerminals() const;

		/**
		 * @brief 출력 터미널 목록을 반환한다.
		 * @return 출력 터미널 목록.
		 */
		std::vector<PipelineTerminalPtr> getOutputTerminals() const;

		/**
		 * @brief ID로 입력 터미널을 조회한다.
		 * @param terminalId 입력 터미널 ID.
		 * @return 입력 터미널. 없으면 nullptr이다.
		 */
		PipelineTerminalPtr getInputTerminal(const String& terminalId) const;

		/**
		 * @brief ID로 출력 터미널을 조회한다.
		 * @param terminalId 출력 터미널 ID.
		 * @return 출력 터미널. 없으면 nullptr이다.
		 */
		PipelineTerminalPtr getOutputTerminal(const String& terminalId) const;

		/**
		 * @brief 지정한 출력 터미널이 다른 Tool의 입력 터미널에 연결되어 있는지 확인한다.
		 * @param terminalId 출력 터미널 ID.
		 * @return 연결된 입력 터미널이 하나 이상 있으면 true이다.
		 */
		bool isOutputTerminalConnected(const String& terminalId) const;

		/**
		 * @brief 입력 터미널 데이터를 설정한다.
		 * @param terminalId 입력 터미널 ID.
		 * @param data 설정할 데이터 객체.
		 * @return 설정에 성공하면 true이다.
		 */
		bool setInputTerminalData(const String& terminalId, PipelineDataObjectPtr data);

		/**
		 * @brief 출력 터미널 데이터를 설정한다.
		 * @param terminalId 출력 터미널 ID.
		 * @param data 설정할 데이터 객체.
		 * @return 설정에 성공하면 true이다.
		 */
		bool setOutputTerminalData(const String& terminalId, PipelineDataObjectPtr data);

		/**
		 * @brief 입력 터미널 데이터를 반환한다.
		 * @param terminalId 입력 터미널 ID.
		 * @return 입력 데이터 객체. 없으면 nullptr이다.
		 */
		PipelineDataObjectPtr getInputTerminalData(const String& terminalId) const;

		/**
		 * @brief 출력 터미널 데이터를 반환한다.
		 * @param terminalId 출력 터미널 ID.
		 * @return 출력 데이터 객체. 없으면 nullptr이다.
		 */
		PipelineDataObjectPtr getOutputTerminalData(const String& terminalId) const;

		// Execution state and cache
		/**
		 * @brief 마지막 실행 결과를 반환한다.
		 * @return 마지막 실행 결과. 아직 없으면 nullptr이다.
		 */
		PipelineRunResultPtr getLastRunResult() const;

		/**
		 * @brief 현재 입력 데이터만 표시하기 위한 실행 결과를 생성한다.
		 * @return 입력 표시용 실행 결과.
		 */
		PipelineRunResultPtr createInputDisplayResult() const;

		/**
		 * @brief 실행 결과 하나에 대한 보고서 섹션을 만든다.
		 * @details 기본 구현은 Tool 이름/유형과 상태를 헤더로 두고, 파라미터와 ROI 를 Settings 역할
		 * 하위 섹션에, ReportContentProvider 를 구현한 출력 데이터의 내용을 Measurements 역할
		 * 하위 섹션에, 표시 항목을 Images 역할 하위 섹션에 담는다. 상태만 담긴 결과에서도 헤더는
		 * 만들어진다. 섹션은 Job/ToolGroup 실행 경로에서 결과에 부착되며, Tool::run() 직접 호출에는
		 * 부착되지 않는다.
		 * @param toolResult 보고서로 만들 실행 결과. nullptr 이면 헤더만 만든다.
		 * @return 보고서 섹션.
		 */
		virtual ReportSectionPtr buildReportSection(const PipelineRunResultPtr& toolResult) const;

		/**
		 * @brief 필수 입력 터미널 데이터가 모두 준비되었는지 확인한다.
		 * @return 필수 입력이 모두 있으면 true이다.
		 */
		bool hasRequiredInputData() const;

		/**
		 * @brief 마지막 snapshot 이후 입력 연결 또는 데이터가 변경되었는지 확인한다.
		 * @return 입력 snapshot이 변경되었으면 true이다.
		 */
		virtual bool hasInputSnapshotChanged() const;

		/**
		 * @brief 현재 입력 연결과 데이터 revision을 실행 캐시 snapshot으로 저장한다.
		 */
		virtual void updateInputSnapshot();

		// Bypass
		/**
		 * @brief 이 Tool이 bypass 실행을 지원하는지 확인한다.
		 * @return bypass 지원 Tool이면 true이다.
		 */
		bool supportsBypass() const;

		/**
		 * @brief bypass가 현재 활성화되어 있는지 확인한다.
		 * @return bypass 지원 및 활성 상태이면 true이다.
		 */
		bool isBypassEnabled() const;

		/**
		 * @brief Deploy(RuntimeTuning) 모드에서 이 Tool 의 bypass 를 편집할 수 있는지 반환한다.
		 * @details 파라미터 deploy 가시성과 같은 opt-in 이다. 명시 설정이 없으면 Tool 이 생성자에서
		 * 정한 기본값(기본 false)을 따른다. RuntimeTuning 정책은 전역적으로 bypass 편집을 막지만
		 * 이 값이 true 인 Tool 만 예외로 허용한다.
		 * @return Deploy 모드에서 bypass 편집이 허용되면 true 이다.
		 */
		bool isBypassDeployEditable() const;

		/**
		 * @brief Deploy 모드 bypass 편집 허용 여부를 명시적으로 설정한다.
		 * @details 호출 즉시 "명시 설정"으로 표시되어(Configured) 이후 Tool 기본값을 따르지 않는다.
		 * @param editable 허용 여부.
		 * @return 값이 실제로 바뀌었으면 true 이다.
		 */
		bool setBypassDeployEditable(bool editable);

		/// undo/재적용을 위한 상태 스왑용 접근자다(파라미터 가시성 상태와 같은 결).
		PipelineBypassDeployState getBypassDeployState() const;
		bool setBypassDeployState(const PipelineBypassDeployState& state);

		/**
		 * @brief bypass 활성 상태를 설정한다.
		 * @param enabled 활성화 여부.
		 * @return 설정에 성공하면 true이다.
		 */
		bool setBypassEnabled(bool enabled);

		/**
		 * @brief Tool 고유 run()을 건너뛰고 입력 영상을 출력으로 복사하는 bypass 실행을 수행한다.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return bypass 실행 결과.
		 */
		PipelineRunResultPtr runBypass(Win32Event& stopEvent);

		// In-place execution
		/**
		 * @brief 이 Tool이 입력 버퍼를 재사용하는 in-place 실행을 지원하는지 확인한다.
		 * @return in-place 실행을 선언한 Tool이면 true이다.
		 */
		bool supportsInPlace() const;

		/**
		 * @brief in-place 실행에서 재사용 대상이 되는 입력 터미널 ID를 반환한다.
		 * @return 입력 터미널 ID. 선언하지 않았으면 빈 문자열이다.
		 */
		const String& getInPlaceInputTerminalId() const;

		/**
		 * @brief in-place 실행에서 입력 버퍼를 그대로 쓰는 출력 터미널 ID를 반환한다.
		 * @return 출력 터미널 ID. 선언하지 않았으면 빈 문자열이다.
		 */
		const String& getInPlaceOutputTerminalId() const;

		/**
		 * @brief 이번 실행에 한해 in-place 실행 허가 여부를 설정한다.
		 * @details 실행 엔진(Job/ToolGroup) 전용 API이며, 매 실행 직전에 명시적으로 설정하고
		 * 실행이 끝나면(예외 경로 포함) 반드시 false로 되돌린다.
		 * @param granted 허가 여부.
		 */
		void setInPlaceGrantedForCurrentRun(bool granted);

		/**
		 * @brief 마지막 실행 결과와 입력/파라미터 snapshot 캐시를 무효화한다.
		 * @details in-place 소비가 보고된 상류 Tool을 강제로 다시 실행시키기 위해 엔진이 호출한다.
		 */
		void invalidateRunCacheSnapshot();

		// Computation devices (execution environment)
		/**
		 * @brief 이 Tool 이 계산에 사용할 디바이스 집합을 설정한다.
		 * @details setProgressCallback 과 같은 성격의 **실행 환경 값**이다. copy()/copyFrom() 으로
		 * 옮기지 않고, equals() 비교와 saveState()/loadState() 직렬화에도 참여하지 않으며,
		 * getConfigurationRevision() 을 올리지 않는다 — 디바이스 선택이 바뀌어도 실행 캐시는
		 * 여전히 유효하다.
		 * @note 주입된 객체는 **읽기 전용으로 다룬다.** shared_ptr 이므로 Job 복사본·Recipe·여러
		 * Tool 이 같은 객체를 별칭한다. 변형이 필요하면 copy() 한 사본을 고친다.
		 * @param devices 사용할 디바이스 집합. nullptr 은 "지정 없음"이며 폴백이 적용된다.
		 */
		void setComputationDevices(ComputationDevicesPtr devices);

		/**
		 * @brief 이번 실행에 한해 디바이스 집합을 교체하고 이전 값을 돌려준다.
		 * @details 실행 엔진(PipelineJob/PipelineToolGroup) 전용 API 다. 이전 값 반환과 새 값 설치가
		 * 한 뮤텍스 안에서 원자적으로 일어나므로, RAII 가드가 실행이 끝나면(예외 경로 포함) 원래
		 * 값을 그대로 되돌릴 수 있다.
		 * @note public 인 이유는 PipelineToolGroup 이 자식을 PipelineToolPtr(베이스 타입)로 잡기
		 * 때문이다. protected 로 두면 같은 클래스의 **다른 인스턴스**인 자식에 접근할 수 없다.
		 * @param next 이번 실행에 설치할 디바이스 집합.
		 * @return 교체 이전에 설치되어 있던 디바이스 집합.
		 */
		ComputationDevicesPtr exchangeComputationDevicesForCurrentRun(ComputationDevicesPtr next);

		// Display preference and progress
		/**
		 * @brief Tool 결과를 공유 표시 영역에 표시할지 여부를 반환한다.
		 * @return 공유 표시가 활성화되어 있으면 true이다.
		 */
		bool getSharedDisplayEnabled() const;

		/**
		 * @brief Tool 결과의 공유 표시 여부를 설정한다.
		 * @param enabled 공유 표시 활성 여부.
		 */
		void setSharedDisplayEnabled(bool enabled);

		/**
		 * @brief Tool 실행 진행률 콜백을 설정한다.
		 * @param callback normalized progress와 메시지를 받는 콜백.
		 */
		void setProgressCallback(std::function<void(float, const String&)> callback);
		String getProgressToolName() const;
		String getProgressToolPath() const;
		std::vector<PipelineProgressLevel> getProgressLevels() const;

		// Progress weight estimation (pre-pass)
		/**
		 * @brief 진행률 pre-pass에서 자기 출력 터미널의 추정 shape를 채운다.
		 * @details 실제 데이터를 디코드하지 않고 입력 터미널 shape(`inputShape`)와 파라미터만으로
		 * 출력 shape를 산출해 `setOutputShape`로 기록한다. 기본 구현은 단일 입력→단일 출력 pass-through이며,
		 * 그 외에는 false를 반환한다. false는 에러가 아니라 "추정 불가, downstream은 fallback"이라는 정상 신호이다.
		 * @return 출력 shape를 하나라도 채웠으면 true이다.
		 */
		virtual bool estimateOutputShape();

		/**
		 * @brief 진행률 pre-pass에서 이 Tool의 상대 처리 weight를 반환한다.
		 * @details 단위는 512x512 2D 1장 1-pass 처리 비용을 1.0으로 본 값이다. 기본 구현은 대표 known
		 * shape(출력 우선, 없으면 입력)의 `w*h*z / (512*512)`를 반환하고, known shape가 없으면 1.0을 반환한다.
		 * 알고리즘 heavy Tool은 이 값에 cost factor를 곱해 override한다.
		 * @return 상대 처리 weight. 유효 값이 없으면 fallback으로 1.0이다.
		 */
		virtual float estimateProgressWeight() const;
		bool hasProgressRepresentativeShape() const;

	protected:
		PipelineTool();

		// Tool metadata setup
		void setToolInfo(const String& id, const String& defaultName,
			const String& category, const String& description = String());
		void setToolKind(PipelineToolKind kind);
		void setBypassSupported(bool supported);

		/**
		 * @brief 이 Tool 이 요구하는 라이선스 Feature 를 선언한다(생성자 전용).
		 * @details 선언하면 기본 isAvailableUnderCurrentLicense()/getLicenseRequirementMessage()
		 * 가 이 값으로 판정한다. 대응하는 Factory 의 요구와 같은 값을 준다 — Factory 는 "Tool 목록에
		 * 무엇을 보일까", Tool 은 "이 인스턴스를 실행할 수 있을까"를 각각 답하지만 근거는 하나다.
		 *
		 * @note 값은 cpp 에만 둔다. 배포 헤더에 적으면 고객 SDK 헤더가 기능 지도를 그대로 노출하고,
		 * Feature 를 재배치할 때마다 배포 헤더가 바뀐다(RgToolFeatureMacro.h 와 같은 이유다).
		 * @note 다시 호출하면 덮어쓴다.
		 * @note **이 값은 복사(copyFrom)·직렬화(saveState/loadState) 대상이 아니다.** copy() 는
		 * Self::New() 로 생성자를 타므로 복사본에서도 값이 살아난다 — 굳이 옮길 필요가 없다.
		 * 직렬화하면 라이선스 요구가 Job 파일에 굳어, 다음 릴리스에서 Feature 를 재배치해도 옛 Job
		 * 이 옛 요구를 그대로 들고 다닌다.
		 * @param feature 요구하는 rg::RilFeatureConstants 값.
		 */
		void setRequiredLicenseFeature(RilFeatureConstants feature);

		/**
		 * @brief Deploy 모드 bypass 편집 허용의 기본값을 정한다(생성자 전용).
		 * @details 명시 설정(setBypassDeployEditable)이 없을 때만 유효하며, 저장된 명시 값이 있으면
		 * 그 값이 우선한다. 상태를 materialize 하지 않으므로 직렬화 결과에 영향을 주지 않는다.
		 * @param editable 기본 허용 여부.
		 */
		void setBypassDeployEditableDefault(bool editable);

		/**
		 * @brief 입력 버퍼를 재사용할 수 있는 입력/출력 터미널 쌍을 선언한다.
		 * @details 선언은 "허가되면 재사용할 수 있다"는 능력 표명이며, 실제 재사용 여부는
		 * 실행 시 isInPlaceGrantedForCurrentRun()으로 확인한다.
		 * @param inputTerminalId 재사용 대상 입력 터미널 ID.
		 * @param outputTerminalId 입력 버퍼를 그대로 쓰는 출력 터미널 ID.
		 */
		void setInPlaceSupported(const String& inputTerminalId, const String& outputTerminalId);

		/**
		 * @brief 이번 실행에서 in-place 실행이 허가되었는지 확인한다.
		 * @details 허가는 권한이지 의무가 아니다. dtype/크기가 맞지 않으면 out-of-place로 폴백하고,
		 * 실제로 입력 버퍼를 소비했을 때만 PipelineRunResult::setInputConsumed(true)로 보고한다.
		 * @return 허가되었으면 true이다.
		 */
		bool isInPlaceGrantedForCurrentRun() const;

		/**
		 * @brief 현재 설정된 계산 디바이스 집합을 그대로 반환한다.
		 * @details "지정이 있었는가"를 구분해야 하는 자리에서 쓴다. 폴백이 필요하면
		 * resolveComputationDevices() 를 쓴다.
		 * @return 설정된 디바이스 집합. 지정이 없으면 nullptr 이다.
		 */
		ComputationDevicesPtr getComputationDevices() const;

		/**
		 * @brief 실행에 사용할 계산 디바이스 집합을 결정한다.
		 * @details 주입값이 있으면 그것을, 없으면 ComputationDevices::New()(시스템의 모든 디바이스)를
		 * 돌려준다. 따라서 주입하지 않는 호출부의 동작은 기존과 같다.
		 * @note 반환값은 **읽기 전용으로 다룬다.** 주입값이면 다른 Tool 과 공유되는 객체다.
		 * @return 실행에 사용할 디바이스 집합.
		 */
		ComputationDevicesPtr resolveComputationDevices() const;

		void setRoiSupport(PipelineToolRoiSupport support);
		void setInputRegionCountPolicy(PipelineInputRegionCountPolicy policy);
		void setInputRegionEditPolicy(PipelineInputRegionEditPolicy policy);
		void setInputRegionSlots(const std::vector<PipelineInputRegionSlot>& slots);
		void setAllowedInputRegionGeometryTypes(const std::vector<PipelineRegionGeometryType>& types);

		// Parameter setup
		ParameterGroup& parameters();
		Parameter<String>& addStringParameter(const String& parameterPath, const String& defaultValue);
		Parameter<String>& addDirectoryParameter(const String& parameterPath, const String& defaultValue = String());
		Parameter<String>& addFileParameter(const String& parameterPath, const String& defaultValue = String(),
			const String& filterStr = String(), const String& defaultExt = String());
		Parameter<float>& addFloatParameter(const String& parameterPath, float defaultValue,
			float minValue = 0.0f, float maxValue = 0.0f, float stepSize = 0.0f);
		Parameter<int>& addIntParameter(const String& parameterPath, int defaultValue,
			int minValue = 0, int maxValue = 0, int stepSize = 0);
		Parameter<Enum>& addEnumParameter(const String& parameterPath, const Enum& defaultValue);
		Parameter<bool>& addBoolParameter(const String& parameterPath, bool defaultValue);
		Parameter<RgVec2f>& addVec2fParameter(const String& parameterPath, const RgVec2f& defaultValue,
			const RgVec2f& minValue = rgVec2f(0.0f, 0.0f), const RgVec2f& maxValue = rgVec2f(0.0f, 0.0f),
			float stepSize = 0.0f);
		Parameter<RgSize2u>& addSize2uParameter(const String& parameterPath, const RgSize2u& defaultValue,
			const RgSize2u& minValue = rgSize2u(0, 0), const RgSize2u& maxValue = rgSize2u(0, 0),
			int stepSize = 0);
		Parameter<float>& addFloatIntensityParameter(const String& parameterPath, float defaultValue,
			PipelineImageIntensityParameterRole role, float normalizedMin = 0.0f, float normalizedMax = 1.0f,
			float stepSize = 0.0f);
		Parameter<float>& addFloatIntensityParameter(const String& parameterPath, float defaultValue,
			float absoluteMin, float absoluteMax, PipelineImageIntensityParameterRole role,
			float normalizedMin = 0.0f, float normalizedMax = 1.0f,
			float stepSize = 0.0f);
		void registerImageIntensityParameter(const String& parameterPath, PipelineImageIntensityParameterRole role);
		void registerImageIntensityParameter(const String& parameterPath, PipelineImageIntensityParameterRole role,
			float normalizedMin, float normalizedMax);
		virtual bool initializeImageIntensityParameterDomain(PipelineImageIntensityParameterDomain domain);
		void beginStateRestore();
		void endStateRestore();
		bool isStateRestoreInProgress() const;

		/**
		 * @brief 저장된 파라미터를 이 Tool 의 현재 스키마로 복사하기 직전에 부른다.
		 * @details copyValueOf 는 현재 스키마에 없는 키를 조용히 버리므로, 옛 키를 이관해야 하는
		 * 파생 Tool 이 값을 읽어 둘 수 있는 유일한 자리다. state 경로(loadState)와 archive 경로(load)
		 * 양쪽에서 불린다.
		 * @note 이 안에서 PipelineTool 의 잠금을 잡는 공개 API(parameters()/setXxx 등)를 부르지 마라
		 * — 호출자가 이미 잠금을 쥐고 있을 수 있다. 파생 멤버에 값을 담기만 한다.
		 * 기본 구현은 아무것도 하지 않는다.
		 * @param loaded 저장돼 있던 파라미터 트리(현재 스키마와 다를 수 있다).
		 */
		virtual void onParametersRestoring(const ParameterGroup& loaded);

		// Terminal setup
		PipelineTerminalPtr addInputTerminal(const PipelineTerminalDescriptor& descriptor);
		PipelineTerminalPtr addOutputTerminal(const PipelineTerminalDescriptor& descriptor);
		bool removeInputTerminal(const String& terminalId);
		bool removeOutputTerminal(const String& terminalId);
		void clearInputTerminals();
		void clearOutputTerminals();

		// Image intensity metadata helpers
		bool setOutputImageIntensityMetadataBehavior(const String& terminalId, PipelineImageIntensityMetadataBehavior behavior);
		PipelineImageIntensityMetadataBehavior getOutputImageIntensityMetadataBehavior(const String& terminalId) const;
		void preserveImageIntensityMetadata(PipelineImage2DDataObjectPtr inputData, PipelineImage2DDataObjectPtr outputData) const;
		void preserveImageIntensityMetadata(PipelineImage3DDataObjectPtr inputData, PipelineImage3DDataObjectPtr outputData) const;
		void setKnownImageIntensityRange(PipelineImage2DDataObjectPtr outputData, float minValue, float maxValue) const;
		void setKnownImageIntensityRange(PipelineImage3DDataObjectPtr outputData, float minValue, float maxValue) const;
		float resolveImageIntensityValue(PipelineImage2DDataObjectPtr inputData, float parameterValue) const;
		float resolveImageIntensityValue(PipelineImage3DDataObjectPtr inputData, float parameterValue) const;
		float resolveImageIntensityValue(PipelineImage2DDataObjectPtr inputData, const String& parameterPath, float parameterValue) const;
		float resolveImageIntensityValue(PipelineImage3DDataObjectPtr inputData, const String& parameterPath, float parameterValue) const;
		float resolveImageIntensityDelta(PipelineImage2DDataObjectPtr inputData, float parameterValue) const;
		float resolveImageIntensityDelta(PipelineImage3DDataObjectPtr inputData, float parameterValue) const;
		float resolveImageIntensityDelta(PipelineImage2DDataObjectPtr inputData, const String& parameterPath, float parameterValue) const;
		float resolveImageIntensityDelta(PipelineImage3DDataObjectPtr inputData, const String& parameterPath, float parameterValue) const;
		void applyInputParameterOverrides();
		void setLastRunResult(PipelineRunResultPtr result);
		void reportProgress(float normalizedProgress, const String& message);
		void setProgressContext(const String& toolName, const String& toolPath);
		void setProgressContext(const String& toolName, const String& toolPath,
			const std::vector<PipelineProgressLevel>& levels);
		void clearProgressContext();

		// Progress shape helpers (for estimateOutputShape/estimateProgressWeight)
		/**
		 * @brief 입력 터미널의 진행률 shape를 해석한다.
		 * @details 연결된 입력은 upstream 출력의 추정 shape를, 아니면 직접 보관된 데이터 shape를 반환한다.
		 * @param terminalId 입력 터미널 ID.
		 * @return 해석된 shape. 없으면 Known=false이다.
		 */
		PipelineShapeDescriptor inputShape(const String& terminalId) const;

		/**
		 * @brief 출력 터미널에 현재 기록된 추정 shape를 반환한다.
		 * @param terminalId 출력 터미널 ID.
		 * @return 추정 shape. 없으면 Known=false이다.
		 */
		PipelineShapeDescriptor outputShape(const String& terminalId) const;

		/**
		 * @brief 출력 터미널의 추정 shape를 기록한다.
		 * @param terminalId 출력 터미널 ID.
		 * @param shape 기록할 추정 shape.
		 */
		void setOutputShape(const String& terminalId, const PipelineShapeDescriptor& shape);

	private:
		struct Impl;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

	private:
		std::unique_ptr<Impl> m_impl;

		friend class PipelineJob;
		friend class PipelineToolFactory;
		friend class PipelineToolGroup;
		friend class PipelineToolRegistry;
	};

	/**
	 * @brief Tool의 요약 정보를 wide stream에 출력한다.
	 * @param os 출력 대상 wide stream.
	 * @param tool 출력할 Tool.
	 * @return 출력 stream.
	 */
	RIGELPIPELINE_API std::wostream& operator<<(std::wostream& os, const PipelineTool& tool);

	/**
	 * @brief 현재 라이선스에서 이 Tool 을 **실행할 수 있는지** 판정한다.
	 *
	 * @details 술어가 둘인 이유는 두 질문이 다르기 때문이다.
	 * PipelineTool::isAvailableUnderCurrentLicense() 는 "이 Tool 이 자기 알고리즘을 온전히 돌 수
	 * 있는가"(완전 허가)를 답하고 UI 의 회색 표시·사유 문구가 그 값을 쓴다. 이 자유 함수는 "실행기가
	 * 이 Tool 을 그냥 실행해도 되는가"를 답한다 — bypass 를 지원하는 Tool 은 완전 허가가 없어도
	 * 우회 실행으로 Job 을 완주시키므로 여기서 제외된다. 즉 이 함수가 false 인 Tool 만 실행이
	 * 실제로 막힌다(PipelineRunStatus::Blocked).
	 *
	 * group 이면 자식을 재귀로 훑고, **bypass 를 지원하는 자식은 isBypassEnabled() 와 무관하게
	 * 무조건 제외한다** — 미가용이면 실행기가 강제로 우회시키므로 그 자식 때문에 group 실행을 막을
	 * 이유가 없다. leaf 면 isAvailableUnderCurrentLicense() 를 그대로 쓴다.
	 *
	 * bypass 를 지원하는 group 도 같은 규칙을 따른다. 내부 자식 중 하나라도 미가용이면 group 전체를
	 * 우회하고, 실행 결과에는 group 단위의 라이선스 강제 우회 사유를 남긴다.
	 *
	 * @param tool 판정할 Tool. nullptr 이면 true 를 돌려준다(실행기가 null 을 따로 처리한다).
	 * @return 실행기가 이 Tool 을 실행해도 되면 true 이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API bool rgCanExecutePipelineToolUnderLicense(const PipelineToolPtr& tool);

	/**
	 * @brief 라이선스 부재로 강제 우회된 실행 결과의 메시지를 만든다.
	 * @details 사용자가 직접 켠 bypass("Bypassed.")와 구분되는 문구여야 소비자가 결과 트리에서
	 * 강제 우회만 골라낼 수 있다. 결과 클래스에 필드를 늘리지 않는 대신 문구로 구분한다.
	 * @param tool 강제 우회된 Tool.
	 * @return 사용자 표시용 메시지.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API String rgMakeLicenseForcedBypassMessage(const PipelineToolPtr& tool);

	/**
	 * @brief 실행 결과 메시지가 라이선스 강제 우회를 뜻하는지 판정한다.
	 * @param message 판정할 실행 결과 메시지.
	 * @return 강제 우회 메시지면 true 이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API bool rgIsLicenseForcedBypassMessage(const String& message);

	/**
	 * @brief 실행 결과 트리를 훑어 라이선스 강제 우회 사유를 모은다.
	 * @details 하위 결과(numberOfToolResults()/getToolResult())를 재귀로 훑으므로 중첩 group 도
	 * 덮는다. 같은 Feature 를 요구하는 Tool 이 여럿이면 문구가 같으므로, 처음 나온 순서를 지키며
	 * 중복만 걸러 낸다.
	 * @note **현재 이 값을 사용자에게 보여 주는 경로는 없다.** 소비자는 계산해 두기만 하고
	 * (CommandResult::BlockedReason 저장, 로그) 실제 표시는 UI 단계에서 만든다. 표시가 붙기
	 * 전까지 강제 우회는 로그에만 남는다 — "알림이 이미 된다"고 읽지 말 것.
	 * @param result 훑을 실행 결과. nullptr 이면 빈 문자열이다.
	 * @return 줄바꿈으로 이어 붙인 사유 목록. 강제 우회가 없으면 빈 문자열이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API String rgCollectLicenseForcedBypassSummary(const PipelineRunResultPtr& result);
}

#define rgPipelineToolDefaultSerialization(class_name) \
private: \
	friend class cereal::access; \
	template <typename Archive> \
	void save(Archive& archive, const uint version) const \
	{ \
		UNREFERENCED_PARAMETER(version); \
		rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool); \
	} \
	template <typename Archive> \
	void load(Archive& archive, const uint version) \
	{ \
		UNREFERENCED_PARAMETER(version); \
		rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool); \
	} \
	template <typename Archive> \
	static void load_and_construct(Archive& archive, cereal::construct<class_name>& construct, const uint version) \
	{ \
		construct(); \
		construct->load(archive, version); \
	}
