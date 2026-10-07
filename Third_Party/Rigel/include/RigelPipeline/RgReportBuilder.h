#pragma once
#include "RgReportDocument.h"
#include "RgPipelineRunResult.h"

namespace rg
{
	/**
	 * @brief PipelineRunResult 로부터 보고서 문서를 만든다.
	 *
	 * ReportBuilder 는 실행 결과에 부착된 보고서 섹션만 사용한다. Tool 인스턴스나 Job 객체를
	 * 다시 조회하지 않으므로, 실행이 끝난 뒤 RunResult 만 들고 있어도 보고서를 만들 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportBuilder
	{
	public:
		/**
		 * @brief 보고서 빌더를 생성한다.
		 */
		ReportBuilder();

		/**
		 * @brief 보고서 빌더를 소멸한다.
		 */
		virtual ~ReportBuilder();

		/**
		 * @brief 단일 실행 결과로 보고서 문서를 만든다.
		 * @param runResult 보고서로 만들 실행 결과.
		 * @return 보고서 문서. runResult 가 nullptr 이면 nullptr 이다.
		 */
		ReportDocumentPtr build(const PipelineRunResultPtr& runResult) const;

		/**
		 * @brief 같은 레시피를 같은 설정으로 반복 실행한 결과들을 하나의 문서로 만든다.
		 * @details 설정은 첫 결과에서 한 번만 싣고, 측정값과 영상은 결과마다 대상 라벨을 달아
		 * 나열한다. 설정이 서로 다른 결과를 섞어 넘기는 것은 미정의 동작이다.
		 * @param runResults 실행 결과 목록.
		 * @return 보고서 문서. 유효한 결과가 하나도 없으면 빈 문서를 돌려준다.
		 */
		ReportDocumentPtr buildBatch(const std::vector<PipelineRunResultPtr>& runResults) const;
	};
}
