#pragma once
#include "RgReportNode.h"

namespace rg
{
	/**
	 * @brief 결과 DataObject 가 스스로 보고서 내용을 만들어 주는 인터페이스이다.
	 *
	 * 결과 DataObject 가 이 인터페이스를 함께 상속하면, PipelineTool 의 기본 보고서 생성이
	 * 출력 데이터를 훑다가 이 인터페이스로 성공적으로 캐스팅되는 항목의 내용을 편입한다.
	 * DLL 경계를 넘는 dynamic_cast 대상이므로 export 하고 가상 소멸자를 둔다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportContentProvider
	{
	public:
		/**
		 * @brief 보고서 내용 제공자를 소멸한다.
		 */
		virtual ~ReportContentProvider();

		/**
		 * @brief 이 데이터가 기여할 보고서 노드를 만든다.
		 * @return 보고서 노드. 기여할 내용이 없으면 nullptr 이다.
		 */
		virtual ReportNodePtr buildReportNodes() const = 0;
	};
}
