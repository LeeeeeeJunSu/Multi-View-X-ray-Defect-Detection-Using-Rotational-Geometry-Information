#pragma once
#include "RgReportDocument.h"
#include <memory>

namespace rg
{
	/**
	 * @brief 텍스트를 UTF-8 BOM 파일로 기록한다.
	 * @details 한글 본문이 편집기와 뷰어에서 그대로 열리도록 BOM 을 함께 쓴다.
	 * @param filePath 기록할 파일 경로.
	 * @param text 기록할 텍스트.
	 * @return 기록에 성공하면 true 이다.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API bool rgWriteUtf8TextFileWithBom(const String& filePath, const String& text);

	/**
	 * @brief 보고서를 어떤 파일 형식으로 출력할지 나타낸다.
	 * @ingroup Pipeline
	 */
	enum class ReportOutputFormat
	{
		Markdown, ///< report.md 와 images 폴더로 출력한다.
		Html ///< report.html 한 파일로 출력한다.
	};

	/**
	 * @brief 보고서 문서를 특정 형식으로 출력하는 Writer 의 추상 기반 클래스이다.
	 *
	 * write() 가 내용 트리를 순회하며 노드 종류별 순수가상 함수를 호출한다. 새 출력 형식은
	 * 파생 클래스 하나를 추가하는 것으로 끝난다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API ReportWriter
	{
	public:
		/**
		 * @brief 보고서 Writer 를 소멸한다.
		 */
		virtual ~ReportWriter();

		/**
		 * @brief 보고서 문서를 지정한 폴더에 출력한다.
		 * @param document 출력할 보고서 문서.
		 * @param folder 출력 대상 폴더.
		 * @return 출력에 성공하면 true 이다.
		 */
		bool write(const ReportDocumentPtr& document, const String& folder);

		/**
		 * @brief 마지막으로 기록한 보고서 파일 경로를 반환한다.
		 * @details 호출부가 형식을 몰라도 결과 경로를 얻도록 기반에 둔다.
		 * @return 파일 경로. 아직 기록하지 않았으면 빈 문자열이다.
		 */
		virtual const String& getLastReportFilePath() const;

		/**
		 * @brief 마지막 출력에서 보고서에 실은 영상 개수를 반환한다.
		 * @return 실은 영상 개수.
		 */
		virtual size_t numberOfWrittenImages() const;

		/**
		 * @brief 마지막 출력에서 영상을 싣지 못하고 캡션만 남긴 개수를 반환한다.
		 * @details 표시할 영상 자체가 없어 처음부터 캡션만 나가는 노드는 세지 않는다.
		 * 0 은 "누락이 없었다" 는 뜻이며 형식과 무관하게 같은 의미이다.
		 * @return 싣지 못한 영상 개수.
		 */
		virtual size_t numberOfSkippedImages() const;

	protected:
		ReportWriter();

		/**
		 * @brief 문서 출력을 시작한다.
		 * @param document 출력할 보고서 문서.
		 * @param folder 출력 대상 폴더.
		 * @return 시작에 성공하면 true 이다.
		 */
		virtual bool beginDocument(const ReportDocumentPtr& document, const String& folder) = 0;

		/**
		 * @brief 문서 출력을 끝낸다.
		 * @return 마무리에 성공하면 true 이다.
		 */
		virtual bool endDocument() = 0;

		/**
		 * @brief 섹션 출력을 시작한다.
		 * @param section 출력할 섹션.
		 * @param depth 루트를 1로 하는 섹션 깊이.
		 */
		virtual void beginSection(const ReportSectionPtr& section, int depth) = 0;

		/**
		 * @brief 섹션 출력을 끝낸다.
		 * @param section 출력한 섹션.
		 * @param depth 루트를 1로 하는 섹션 깊이.
		 */
		virtual void endSection(const ReportSectionPtr& section, int depth) = 0;

		/**
		 * @brief 값 노드를 출력한다.
		 * @param value 출력할 값 노드.
		 */
		virtual void writeValue(const ReportValuePtr& value) = 0;

		/**
		 * @brief 표 노드를 출력한다.
		 * @param table 출력할 표 노드.
		 */
		virtual void writeTable(const ReportTablePtr& table) = 0;

		/**
		 * @brief matrix 노드를 출력한다.
		 * @param matrix 출력할 matrix 노드.
		 */
		virtual void writeMatrix(const ReportMatrixPtr& matrix) = 0;

		/**
		 * @brief 영상 노드를 출력한다.
		 * @param image 출력할 영상 노드.
		 */
		virtual void writeImage(const ReportImagePtr& image) = 0;

		/**
		 * @brief 차트 노드를 출력한다.
		 * @param chart 출력할 차트 노드.
		 */
		virtual void writeChart(const ReportChartPtr& chart) = 0;

	private:
		void writeNode(const ReportNodePtr& node, int depth);
	};

	/**
	 * @brief 보고서 문서를 Markdown 파일과 영상 폴더로 출력하는 Writer 이다.
	 *
	 * 출력 폴더에 report.md 를 UTF-8 BOM 으로 쓰고, 영상은 images 하위 폴더에 PNG 로 저장한 뒤
	 * 상대 경로로 참조한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API MarkdownReportWriter : public ReportWriter
	{
	public:
		/**
		 * @brief Markdown Writer 를 생성한다.
		 */
		MarkdownReportWriter();

		/**
		 * @brief Markdown Writer 를 소멸한다.
		 */
		~MarkdownReportWriter() override;

		/**
		 * @brief 마지막으로 기록한 Markdown 파일 경로를 반환한다.
		 * @return 파일 경로. 아직 기록하지 않았으면 빈 문자열이다.
		 */
		const String& getLastReportFilePath() const override;

		/**
		 * @brief 마지막 출력에서 저장한 영상 파일 개수를 반환한다.
		 * @return 저장한 영상 파일 개수.
		 */
		size_t numberOfWrittenImages() const override;

		/**
		 * @brief 마지막 출력에서 PNG 로 저장하지 못하고 캡션만 남긴 영상 개수를 반환한다.
		 * @details 인코딩 실패와 images 폴더 생성 실패를 함께 센다. 표시할 영상 자체가 없어
		 * 처음부터 캡션만 나가는 노드는 세지 않는다.
		 * @return 저장하지 못한 영상 개수.
		 */
		size_t numberOfSkippedImages() const override;

	protected:
		bool beginDocument(const ReportDocumentPtr& document, const String& folder) override;
		bool endDocument() override;
		void beginSection(const ReportSectionPtr& section, int depth) override;
		void endSection(const ReportSectionPtr& section, int depth) override;
		void writeValue(const ReportValuePtr& value) override;
		void writeTable(const ReportTablePtr& table) override;
		void writeMatrix(const ReportMatrixPtr& matrix) override;
		void writeImage(const ReportImagePtr& image) override;
		void writeChart(const ReportChartPtr& chart) override;

	private:
		struct Impl;

	private:
		std::unique_ptr<Impl> m_impl;
	};

	/**
	 * @brief 보고서 문서를 단일 HTML 파일로 출력하는 Writer 이다.
	 *
	 * 출력 폴더에 report.html 하나만 쓴다. 영상은 base64 로 문서 안에 담고 차트는 인라인 SVG 로
	 * 그리므로 곁들인 파일 없이 그대로 주고받을 수 있다. 인쇄용 CSS 를 포함해 브라우저 인쇄로
	 * 지면 출력을 얻는다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API HtmlReportWriter : public ReportWriter
	{
	public:
		/**
		 * @brief HTML Writer 를 생성한다.
		 */
		HtmlReportWriter();

		/**
		 * @brief HTML Writer 를 소멸한다.
		 */
		~HtmlReportWriter() override;

		/**
		 * @brief 마지막으로 기록한 HTML 파일 경로를 반환한다.
		 * @return 파일 경로. 아직 기록하지 않았으면 빈 문자열이다.
		 */
		const String& getLastReportFilePath() const override;

		/**
		 * @brief 마지막 출력에서 문서에 담은 영상 개수를 반환한다.
		 * @return 담은 영상 개수. 캡션만 남긴 영상은 세지 않는다.
		 */
		size_t numberOfWrittenImages() const override;

		/**
		 * @brief 마지막 출력에서 캡션만 남기고 담지 못한 영상 개수를 반환한다.
		 * @details 인코딩 실패와 임베드 총량 상한 초과를 함께 센다. 표시할 영상 자체가 없어
		 * 처음부터 캡션만 나가는 노드는 세지 않는다.
		 * @return 담지 못한 영상 개수.
		 */
		size_t numberOfSkippedImages() const override;

	protected:
		bool beginDocument(const ReportDocumentPtr& document, const String& folder) override;
		bool endDocument() override;
		void beginSection(const ReportSectionPtr& section, int depth) override;
		void endSection(const ReportSectionPtr& section, int depth) override;
		void writeValue(const ReportValuePtr& value) override;
		void writeTable(const ReportTablePtr& table) override;
		void writeMatrix(const ReportMatrixPtr& matrix) override;
		void writeImage(const ReportImagePtr& image) override;
		void writeChart(const ReportChartPtr& chart) override;

	private:
		struct Impl;

	private:
		std::unique_ptr<Impl> m_impl;
	};

	/**
	 * @brief 출력 형식에 맞는 보고서 Writer 를 만든다.
	 * @details 형식 분기를 호출부마다 늘어놓지 않기 위한 팩토리이다. 알 수 없는 형식은
	 * Markdown Writer 로 돌려준다.
	 * @param format 출력 형식.
	 * @return 생성한 Writer.
	 * @ingroup Pipeline
	 */
	RIGELPIPELINE_API std::unique_ptr<ReportWriter> rgCreateReportWriter(ReportOutputFormat format);
}
