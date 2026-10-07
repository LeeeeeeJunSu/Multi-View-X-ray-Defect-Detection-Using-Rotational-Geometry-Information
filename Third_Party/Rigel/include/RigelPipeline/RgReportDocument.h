#pragma once
#include "RgReportLayout.h"
#include "RgReportNode.h"

namespace rg
{
	rgPointerDeclaration(ReportDocument);

	/**
	 * @brief 출력할 보고서 한 편을 나타내는 문서 객체이다.
	 *
	 * ReportDocument 는 내용 트리(루트 섹션)와 문서 전역 옵션을 함께 보관한다. Writer 는 이
	 * 문서 하나만 받아 출력하므로, 레이아웃 지시가 추가되어도 Writer 시그니처는 바뀌지 않는다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportDocument : public Object
	{
	public:
		using Self = ReportDocument;
		using Pointer = ReportDocumentPtr;

		rgNewMacro(Self);
		rgClassNameMacro(ReportDocument);

	public:
		/**
		 * @brief 보고서 문서를 소멸한다.
		 */
		~ReportDocument() override;

		/**
		 * @brief 문서 제목을 반환한다.
		 * @return 문서 제목.
		 */
		const String& getTitle() const;

		/**
		 * @brief 문서 제목을 설정한다.
		 * @param title 새 문서 제목.
		 */
		void setTitle(const String& title);

		/**
		 * @brief 문서 생성 일시 표시 문자열을 반환한다.
		 * @return 생성 일시 문자열.
		 */
		const String& getGeneratedTime() const;

		/**
		 * @brief 문서 생성 일시 표시 문자열을 설정한다.
		 * @param generatedTime 새 생성 일시 문자열.
		 */
		void setGeneratedTime(const String& generatedTime);

		/**
		 * @brief 내용 트리 루트 섹션을 반환한다.
		 * @return 루트 섹션. 없으면 nullptr이다.
		 */
		ReportSectionPtr getRoot() const;

		/**
		 * @brief 내용 트리 루트 섹션을 설정한다.
		 * @param root 새 루트 섹션.
		 */
		void setRoot(ReportSectionPtr root);

		/**
		 * @brief bitmap 영상을 출력할지 여부를 반환한다.
		 * @details 차트는 측정 데이터이므로 이 값과 무관하게 출력한다.
		 * @return bitmap 영상을 출력하면 true이다. 기본값은 true이다.
		 */
		bool getIncludeImages() const;

		/**
		 * @brief bitmap 영상 출력 여부를 설정한다.
		 * @details 차트와 차트 원본 수치표에는 영향을 주지 않는다.
		 * @param includeImages bitmap 영상 출력 여부.
		 */
		void setIncludeImages(bool includeImages);

		/**
		 * @brief 레이아웃 지시를 반환한다.
		 * @details 내용 트리는 이 지시를 모른다. 재배치는 ReportLayoutManager 가 수행한다.
		 * @return 레이아웃. 지정하지 않았으면 nullptr 이다.
		 */
		ReportLayoutPtr getLayout() const;

		/**
		 * @brief 레이아웃 지시를 설정한다.
		 * @param layout 새 레이아웃.
		 */
		void setLayout(ReportLayoutPtr layout);

	protected:
		ReportDocument();

	private:
		String m_title;
		String m_generatedTime;
		ReportSectionPtr m_root;
		bool m_includeImages;
		ReportLayoutPtr m_layout;
	};
}
