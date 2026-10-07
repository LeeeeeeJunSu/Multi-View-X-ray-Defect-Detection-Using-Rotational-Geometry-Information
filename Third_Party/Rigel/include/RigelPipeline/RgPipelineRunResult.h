#pragma once
#include "RgPipelineDataObject.h"
#include "RgReportNode.h"
#include "RgToolDisplayItem.h"
#include <exception>
#include <map>
#include <memory>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineRunResult);

	/**
	 * @brief PipelineTool 또는 PipelineJob 실행 결과 상태를 나타낸다.
	 */
	enum class PipelineRunStatus
	{
		NotRun, ///< 아직 실행되지 않았다.
		Skipped, ///< 실행이 의도적으로 건너뛰어졌다.
		Cached, ///< 이전 실행 결과 캐시가 재사용되었다.
		Blocked, ///< 필수 입력 누락 등으로 실행할 수 없다.
		Succeeded, ///< 실행이 성공했다.
		Failed, ///< 실행 중 오류가 발생했다.
		Canceled ///< 중지 요청으로 실행이 취소되었다.
	};

	/**
	 * @brief Tool 실행 결과에서 UI에 표시할 단일 payload 항목을 표현한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API ToolDisplayItem
	{
		String Id; ///< 표시 항목 식별자.
		String DisplayName; ///< UI에 표시할 이름.
		ToolDisplayPayloadKind PayloadKind; ///< 표시 payload 종류.
		ToolDisplayPayloadPtr Payload; ///< 실제 표시 payload.
		bool IsDefault; ///< 기본 표시 항목이면 true이다.

		/**
		 * @brief true면 표시 스냅샷에 포함되지 않는다.
		 * @details 표시 항목 선택 콤보, 기본 선택, 렌더러 후보에서 모두 빠진다.
		 * 결과 객체에는 그대로 남으므로 프로그램과 리포트 경로에서는 계속 읽을 수 있다.
		 * @warning 한 Tool의 표시 항목을 전부 감추면 표시할 것이 없어진다.
		 */
		bool HiddenFromSelector = false;

		/**
		 * @brief 빈 표시 항목을 생성한다.
		 */
		ToolDisplayItem();

		/**
		 * @brief 표시 항목을 생성한다.
		 * @param id 표시 항목 식별자.
		 * @param displayName UI 표시 이름.
		 * @param kind 표시 payload 종류.
		 * @param data 표시 payload 객체.
		 * @param isDefault 기본 표시 항목 여부.
		 */
		ToolDisplayItem(const String& id, const String& displayName,
			ToolDisplayPayloadKind kind, ToolDisplayPayloadPtr data, bool isDefault = false);
	};

	/**
	 * @brief PipelineRunResult 트리 안의 표시 항목 위치를 나타낸다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API ToolDisplayItemPath
	{
		std::vector<size_t> ToolResultIndexes; ///< 루트 결과에서 하위 ToolResult로 내려가는 인덱스 경로.
		String DisplayItemId; ///< 경로 끝 결과에서 선택할 표시 항목 ID.

		/**
		 * @brief 빈 표시 항목 경로를 생성한다.
		 */
		ToolDisplayItemPath();

		/**
		 * @brief 표시 항목 경로를 생성한다.
		 * @param toolResultIndexes 하위 ToolResult 인덱스 경로.
		 * @param displayItemId 경로 끝 결과의 표시 항목 ID.
		 */
		ToolDisplayItemPath(const std::vector<size_t>& toolResultIndexes, const String& displayItemId);
	};

	/**
	 * @brief PipelineTool 또는 PipelineJob 실행의 상태, 출력 데이터, 하위 결과, 표시 항목을 보관한다.
	 *
	 * PipelineRunResult는 단일 Tool의 실행 결과뿐 아니라 Job 전체 실행 결과 트리도 표현한다.
	 * outputs는 이름 기반 데이터 조회를 제공하고, toolResults는 Job 실행 순서의 하위 결과를 담는다.
	 * displayItems는 UI가 결과를 영상, 차트, 테이블 등으로 보여주기 위한 payload 목록이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineRunResult : public Object, public std::enable_shared_from_this<PipelineRunResult>
	{
	public:
		using Self = PipelineRunResult;
		using Pointer = PipelineRunResultPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineRunResult);

	public:
		/**
		 * @brief 파이프라인 실행 결과를 소멸한다.
		 */
		~PipelineRunResult() override;

		/**
		 * @brief 실행 상태를 반환한다.
		 * @return 현재 실행 상태.
		 */
		PipelineRunStatus getStatus() const;

		/**
		 * @brief 실행 상태를 설정한다.
		 * @param status 새 실행 상태.
		 */
		void setStatus(PipelineRunStatus status);

		/**
		 * @brief 실행 메시지를 반환한다.
		 * @return 상태 설명 또는 오류 메시지.
		 */
		const String& getMessage() const;

		/**
		 * @brief 실행 메시지를 설정한다.
		 * @param message 상태 설명 또는 오류 메시지.
		 */
		void setMessage(const String& message);

		/**
		 * @brief 실행 중 발생한 exception 정보를 설정한다.
		 * @param exception 저장할 exception pointer.
		 */
		void setException(std::exception_ptr exception);

		/**
		 * @brief 실행 중 발생한 exception 정보를 반환한다.
		 * @return exception pointer. 없으면 nullptr이다.
		 */
		std::exception_ptr getException() const;

		/**
		 * @brief 실행 중 발생한 exception 정보가 있는지 확인한다.
		 * @return exception 정보가 있으면 true이다.
		 */
		bool hasException() const;

		/**
		 * @brief 실행 중 발생한 exception 정보를 제거한다.
		 */
		void clearException();

		/**
		 * @brief 이름이 있는 출력 데이터를 설정한다.
		 * @param name 출력 데이터 이름.
		 * @param data 저장할 출력 데이터.
		 */
		void setOutput(const String& name, PipelineDataObjectPtr data);

		/**
		 * @brief 이름으로 출력 데이터를 조회한다.
		 * @param name 출력 데이터 이름.
		 * @return 출력 데이터. 없으면 nullptr이다.
		 */
		PipelineDataObjectPtr getOutput(const String& name) const;

		/**
		 * @brief 이름이 있는 출력 데이터가 존재하는지 확인한다.
		 * @param name 출력 데이터 이름.
		 * @return 존재하면 true이다.
		 */
		bool hasOutput(const String& name) const;

		/**
		 * @brief 저장된 출력 데이터 이름 목록을 반환한다.
		 * @return 출력 데이터 이름 목록.
		 */
		std::vector<String> getOutputNames() const;

		/**
		 * @brief 출력 데이터 개수를 반환한다.
		 * @return 저장된 출력 개수.
		 */
		size_t numberOfOutputs() const;

		/**
		 * @brief 모든 출력 데이터를 제거한다.
		 */
		void clearOutputs();

		/**
		 * @brief 이번 실행에서 in-place 허가를 받아 입력 버퍼를 실제로 소비했는지 보고한다.
		 * @details 허가는 권한일 뿐이므로, 실제 재사용 여부는 Tool이 이 값으로 알린다.
		 * @param consumed 입력 버퍼를 소비했으면 true.
		 */
		void setInputConsumed(bool consumed);

		/**
		 * @brief 입력 버퍼가 소비되었는지 확인한다.
		 * @return 입력 버퍼를 소비했으면 true이다.
		 */
		bool isInputConsumed() const;

		/**
		 * @brief 하위 Tool 실행 결과를 추가한다.
		 * @param result 추가할 하위 실행 결과.
		 */
		void addToolResult(PipelineRunResultPtr result);

		/**
		 * @brief 인덱스로 하위 Tool 실행 결과를 반환한다.
		 * @param index 하위 결과 인덱스.
		 * @return 하위 실행 결과. 범위를 벗어나면 nullptr이다.
		 */
		PipelineRunResultPtr getToolResult(size_t index) const;

		/**
		 * @brief 모든 하위 Tool 실행 결과 목록을 반환한다.
		 * @return 하위 실행 결과 목록.
		 */
		const std::vector<PipelineRunResultPtr>& getToolResults() const;

		/**
		 * @brief 하위 Tool 실행 결과 개수를 반환한다.
		 * @return 하위 결과 개수.
		 */
		size_t numberOfToolResults() const;

		/**
		 * @brief 모든 하위 Tool 실행 결과를 제거한다.
		 */
		void clearToolResults();

		/**
		 * @brief 경로 문자열로 결과 트리 안의 데이터를 조회한다.
		 * @param path 결과 출력 또는 하위 결과를 가리키는 경로.
		 * @return 조회된 데이터 객체. 없으면 nullptr이다.
		 */
		PipelineDataObjectPtr getData(const String& path) const;

		/**
		 * @brief UI 표시 항목을 추가한다.
		 * @param output 추가할 표시 항목.
		 * @return 추가에 성공하면 true이다.
		 */
		bool addDisplayItem(const ToolDisplayItem& output);

		/**
		 * @brief 표시 항목 개수를 반환한다.
		 * @return 표시 항목 개수.
		 */
		size_t numberOfDisplayItems() const;

		/**
		 * @brief 인덱스로 표시 항목을 반환한다.
		 * @param index 표시 항목 인덱스.
		 * @return 표시 항목 포인터. 범위를 벗어나면 nullptr이다.
		 */
		const ToolDisplayItem* getDisplayItem(size_t index) const;

		/**
		 * @brief ID로 표시 항목을 반환한다.
		 * @param id 표시 항목 ID.
		 * @return 표시 항목 포인터. 없으면 nullptr이다.
		 */
		const ToolDisplayItem* getDisplayItem(const String& id) const;

		/**
		 * @brief 기본 표시 항목을 반환한다.
		 * @return 기본 표시 항목 포인터. 지정된 기본값이 없으면 nullptr이다.
		 */
		const ToolDisplayItem* getDefaultDisplayItem() const;

		/**
		 * @brief 표시 항목이 하나 이상 있는지 확인한다.
		 * @return 표시 항목이 있으면 true이다.
		 */
		bool hasDisplayItems() const;

		/**
		 * @brief 모든 표시 항목을 제거한다.
		 */
		void clearDisplayItems();

		/**
		 * @brief 결과 트리 전체에서 표시 항목 경로 목록을 수집한다.
		 * @return 루트와 하위 결과를 포함한 표시 항목 경로 목록.
		 */
		std::vector<ToolDisplayItemPath> collectDisplayItemPaths() const;

		/**
		 * @brief 하위 결과 인덱스 경로로 실행 결과를 조회한다.
		 * @param indexes 루트에서 하위 ToolResult로 내려가는 인덱스 목록.
		 * @return 경로에 해당하는 실행 결과. 없으면 nullptr이다.
		 */
		PipelineRunResultPtr getToolResultAtPath(const std::vector<size_t>& indexes) const;

		/**
		 * @brief 표시 항목 경로로 표시 항목을 조회한다.
		 * @param path 표시 항목 위치 경로.
		 * @return 표시 항목 포인터. 없으면 nullptr이다.
		 */
		const ToolDisplayItem* getDisplayItemAtPath(const ToolDisplayItemPath& path) const;

		/**
		 * @brief 이 결과 자신의 보고서 섹션을 설정한다.
		 * @details 섹션은 생성 후 불변으로 취급하며, 캐시 재사용 결과는 같은 섹션을 공유할 수 있다.
		 * 보고서 내용은 직렬화하지 않는다.
		 * @param section 보고서 섹션. nullptr이면 섹션을 제거한다.
		 */
		void setReportSection(ReportSectionPtr section);

		/**
		 * @brief 이 결과 자신의 보고서 섹션을 반환한다.
		 * @return 보고서 섹션. 없으면 nullptr이다.
		 */
		ReportSectionPtr getReportSection() const;

		/**
		 * @brief 자신의 섹션과 하위 결과 섹션을 재귀로 조립한 보고서 트리를 만든다.
		 * @details null 하위 결과와 섹션이 없는 하위 결과는 건너뛴다. 조립 결과는 새 섹션이고
		 * 원본 섹션은 수정하지 않는다.
		 * @return 조립된 보고서 섹션. 자신과 하위 모두 섹션이 없으면 nullptr이다.
		 */
		ReportSectionPtr collectReport() const;

	protected:
		PipelineRunResult();

	private:
		PipelineDataObjectPtr getDataAt(const String& path, size_t position) const;
		void collectDisplayItemPathsAt(const std::vector<size_t>& indexes,
			std::vector<ToolDisplayItemPath>& paths) const;

	private:
		PipelineRunStatus m_status;
		String m_message;
		bool m_inputConsumed;
		std::exception_ptr m_exception;
		std::map<String, PipelineDataObjectPtr> m_outputs;
		std::vector<PipelineRunResultPtr> m_toolResults;
		std::vector<ToolDisplayItem> m_displayItems;
		ReportSectionPtr m_reportSection;
	};
}
