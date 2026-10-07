#pragma once
#include "RgReportDocument.h"

namespace rg
{
	/**
	 * @brief 레이아웃 편집 UI 가 쓰는 내용 트리 한 줄이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API ReportLayoutNodeEntry
	{
		String Key; ///< 노드의 인덱스 경로 키.
		String Title; ///< 표시 제목.
		int Depth = 0; ///< 루트를 0 으로 하는 깊이.
		ReportNodeKind Kind = ReportNodeKind::Section; ///< 노드 종류.
		ReportSectionRole Role = ReportSectionRole::Generic; ///< 섹션이면 그 역할이다.
	};

	/**
	 * @brief 내용 트리와 레이아웃 지시를 합쳐 출력할 문서를 만든다.
	 *
	 * 재배치는 이 계층에서만 일어난다. 내용 트리(ReportSection 이하)는 자신이 어떻게 배치될지
	 * 모르며, applyLayout() 은 원본 트리를 수정하지 않고 새 트리를 만들어 돌려준다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportLayoutManager
	{
	public:
		/**
		 * @brief 레이아웃 매니저를 만든다.
		 */
		ReportLayoutManager();

		/**
		 * @brief 레이아웃 매니저를 소멸한다.
		 */
		virtual ~ReportLayoutManager();

		/**
		 * @brief 내용 트리에 대한 기본 레이아웃을 만든다.
		 * @details 모든 노드를 포함하고 원래 순서를 유지하며 영상은 Inline 으로 둔다.
		 * @param contentRoot 내용 트리 루트.
		 * @return 기본 레이아웃.
		 */
		ReportLayoutPtr createDefaultLayout(const ReportSectionPtr& contentRoot) const;

		/**
		 * @brief 내용 트리를 UI 편집용 평면 목록으로 펼친다.
		 * @param contentRoot 내용 트리 루트.
		 * @return 깊이 우선 순회 순서의 노드 목록. 루트를 포함한다.
		 */
		std::vector<ReportLayoutNodeEntry> flatten(const ReportSectionPtr& contentRoot) const;

		/**
		 * @brief 문서의 내용 트리에 레이아웃 지시를 적용한 새 문서를 만든다.
		 * @details 제외된 노드를 걷어 내고 형제 순서를 조정하며, 영상 배치가 GroupedAtEnd 이면
		 * Role=Images 노드를 문서 끝 갤러리로 옮기고 원 자리에는 그림 번호 참조를 남긴다.
		 * 원본 문서와 내용 트리는 수정하지 않는다.
		 * @param document 내용 트리와 레이아웃을 담은 문서.
		 * @return 배치가 끝난 새 문서. document 가 nullptr 이면 nullptr 이다.
		 */
		ReportDocumentPtr applyLayout(const ReportDocumentPtr& document) const;
	};
}
