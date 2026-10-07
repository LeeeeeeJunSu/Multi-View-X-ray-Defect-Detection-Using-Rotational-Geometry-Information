#pragma once
#include "RgToolUiService.h"
#include "RigelPipeline/RgReportLayoutManager.h"
#include "RigelPipeline/RgReportWriter.h"
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DStringResolver.h"
#include <memory>
#include <vector>

/**
 * @file RgJobReportPanel.h
 * @brief Job 실행 결과를 보고서로 편집·내보내는 panel을 정의한다.
 */

namespace rg
{
	rgPointerDeclaration(PipelineRunResult);

	namespace pipelineui
	{
		rgPointerDeclaration(D2DButton);
		rgPointerDeclaration(D2DComboBox);
		rgPointerDeclaration(D2DGridControl);
		rgPointerDeclaration(D2DLabel);
		rgPointerDeclaration(D2DNumericEdit);
		rgPointerDeclaration(JobReportPanel);

		/**
		 * @brief Job 실행 결과 보고서를 편집하고 Markdown 으로 내보내는 panel 이다.
		 *
		 * panel 은 Job 하나의 `PipelineRunResult` 를 받아 보고서 내용 트리를 만들고, 섹션 목록을
		 * 표로 보여 준다. 사용자는 섹션 포함/제외, 형제 순서, 영상 표시 폭, 영상 배치 정책을
		 * 조정하고 그 조합을 레이아웃 템플릿으로 저장했다가 다시 불러올 수 있다.
		 *
		 * panel 은 HWND 를 소유하지 않으며 platform 대화상자도 직접 만들지 않는다. 폴더/파일
		 * 선택은 주입된 ToolUiService 를 통한다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API JobReportPanel : public D2DGridPanel
		{
		public:
			using Self = JobReportPanel;
			using Pointer = JobReportPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(JobReportPanel);

		public:
			/**
			 * @brief 보고서 panel 을 소멸한다.
			 */
			~JobReportPanel() override;

			/**
			 * @brief 대화상자에 사용할 host UI service 를 설정한다.
			 * @param service host 가 제공하는 UI service.
			 */
			void setToolUiService(ToolUiServicePtr service);

			/**
			 * @brief 현재 host UI service 를 반환한다.
			 * @return UI service. 설정하지 않았으면 nullptr 이다.
			 */
			ToolUiServicePtr getToolUiService() const;
			void setStringResolver(D2DStringResolver resolver);

			/**
			 * @brief 보고서를 만들 Job 실행 결과를 설정한다.
			 * @details 결과가 바뀌면 섹션 목록을 다시 만든다. 레이아웃 지시는 유지한다.
			 * @param result Job 실행 결과. nullptr 이면 목록을 비운다.
			 */
			void setRunResult(PipelineRunResultPtr result);

			/**
			 * @brief 현재 Job 실행 결과를 반환한다.
			 * @return Job 실행 결과. 없으면 nullptr 이다.
			 */
			PipelineRunResultPtr getRunResult() const;

			/**
			 * @brief 현재 레이아웃 지시를 반환한다.
			 * @return 레이아웃. 항상 유효하다.
			 */
			ReportLayoutPtr getLayout() const;

			/**
			 * @brief 레이아웃 지시를 교체한다.
			 * @param layout 새 레이아웃. nullptr 이면 기본 레이아웃으로 되돌린다.
			 */
			void setLayout(ReportLayoutPtr layout);

			/**
			 * @brief 표에 표시되는 섹션 행 개수를 반환한다.
			 * @return 행 개수.
			 */
			size_t numberOfRows() const;

			/**
			 * @brief 인덱스로 섹션 행 정보를 반환한다.
			 * @param index 행 인덱스.
			 * @return 행 정보. 범위를 벗어나면 빈 항목이다.
			 */
			const ReportLayoutNodeEntry& getRow(size_t index) const;

			/**
			 * @brief 행이 실제로 보고서에 실리는지 확인한다.
			 * @details 조상 중 하나라도 제외되어 있으면 이 행도 실리지 않으므로 false 이다.
			 * 노드 자신에게 지정된 값만 보려면 isRowIncludedBySelf() 를 쓴다.
			 * @param index 행 인덱스.
			 * @return 실제로 실리면 true 이다.
			 */
			bool isRowIncluded(size_t index) const;

			/**
			 * @brief 행 자신에게 지정된 포함 여부를 확인한다.
			 * @param index 행 인덱스.
			 * @return 자신이 포함으로 지정되어 있으면 true 이다.
			 */
			bool isRowIncludedBySelf(size_t index) const;

			/**
			 * @brief 행이 영상 폭을 가질 수 있는 종류인지 확인한다.
			 * @param index 행 인덱스.
			 * @return 영상 노드이면 true 이다.
			 */
			bool isRowImageWidthApplicable(size_t index) const;

			/**
			 * @brief 행의 포함 여부를 설정한다.
			 * @param index 행 인덱스.
			 * @param included 포함 여부.
			 * @return 값이 실제로 바뀌었으면 true 이다.
			 */
			bool setRowIncluded(size_t index, bool included);

			/**
			 * @brief 행의 영상 표시 폭을 반환한다.
			 * @param index 행 인덱스.
			 * @return 표시 폭(px). 지정이 없으면 0 이다.
			 */
			int getRowImageWidth(size_t index) const;

			/**
			 * @brief 행의 영상 표시 폭을 설정한다.
			 * @details 영상 노드가 아닌 행은 폭 개념이 없으므로 거부한다.
			 * @param index 행 인덱스.
			 * @param width 표시 폭(px). 0 이면 문서 기본값을 따른다.
			 * @return 값이 실제로 바뀌었으면 true 이다.
			 */
			bool setRowImageWidth(size_t index, int width);

			/**
			 * @brief 표에서 행을 선택한다.
			 * @param index 선택할 행 인덱스.
			 * @return 선택에 성공하면 true 이다.
			 */
			bool selectRow(size_t index);

			/**
			 * @brief 현재 선택된 행 인덱스를 반환한다.
			 * @return 선택된 행 인덱스. 선택이 없으면 numberOfRows() 를 반환한다.
			 */
			size_t getSelectedRowIndex() const;

			/**
			 * @brief 선택된 행을 형제 사이에서 이동한다.
			 * @details 이동 후에도 같은 행이 선택된 채로 남으므로 연속으로 눌러 여러 칸 옮길 수 있다.
			 * '위로'/'아래로' 버튼이 쓰는 경로다.
			 * @param offset 이동량. -1 이면 위로, 1 이면 아래로 한 칸이다.
			 * @return 이동했으면 true 이다.
			 */
			bool moveSelectedRow(int offset);

			/**
			 * @brief 형제 사이에서 행을 이동한다.
			 * @details 이동은 같은 부모 아래에서만 일어난다. 이동 후 형제 전체에 명시 순서를 부여한다.
			 * @param index 행 인덱스.
			 * @param offset 이동량. -1 이면 위로, 1 이면 아래로 한 칸이다.
			 * @return 이동했으면 true 이다.
			 */
			bool moveRow(size_t index, int offset);

			/**
			 * @brief 영상 배치 정책을 반환한다.
			 * @return 영상 배치 정책.
			 */
			ReportImagePlacement getImagePlacement() const;

			/**
			 * @brief 영상 배치 정책을 설정한다.
			 * @param placement 새 영상 배치 정책.
			 */
			void setImagePlacement(ReportImagePlacement placement);

			/**
			 * @brief 문서 기본 영상 표시 폭을 반환한다.
			 * @return 표시 폭(px). 0 이면 원본 크기이다.
			 */
			int getDefaultImageWidth() const;

			/**
			 * @brief 문서 기본 영상 표시 폭을 설정한다.
			 * @param width 표시 폭(px). 0 이면 원본 크기이다.
			 */
			void setDefaultImageWidth(int width);

			/**
			 * @brief 내보내기 형식을 반환한다.
			 * @return 출력 형식. 기본값은 Html 이다.
			 */
			ReportOutputFormat getOutputFormat() const;

			/**
			 * @brief 내보내기 형식을 설정한다.
			 * @param format 새 출력 형식.
			 */
			void setOutputFormat(ReportOutputFormat format);

			/**
			 * @brief 현재 결과와 레이아웃으로 출력용 문서를 만든다.
			 * @return 배치가 끝난 문서. 결과가 없으면 nullptr 이다.
			 */
			ReportDocumentPtr buildDocument() const;

			/**
			 * @brief 지정한 폴더에 지정한 형식으로 보고서를 내보낸다.
			 * @param folder 출력 폴더.
			 * @param format 출력 형식.
			 * @return 내보내기에 성공하면 true 이다.
			 */
			bool exportReport(const String& folder, ReportOutputFormat format);

			/**
			 * @brief 지정한 폴더에 Markdown 보고서를 내보낸다.
			 * @details exportReport(folder, ReportOutputFormat::Markdown) 과 같다. 기존 호출부 호환을
			 * 위해 남긴다.
			 * @param folder 출력 폴더.
			 * @return 내보내기에 성공하면 true 이다.
			 */
			bool exportMarkdown(const String& folder);

			/**
			 * @brief 레이아웃 템플릿을 파일로 저장한다.
			 * @warning 같은 경로에 이미 파일이 있으면 **묻지 않고 덮어쓴다.**
			 * @param filePath 저장할 파일 경로.
			 * @return 저장에 성공하면 true 이다.
			 */
			bool saveLayoutTemplate(const String& filePath) const;

			/**
			 * @brief 레이아웃 템플릿을 파일에서 불러온다.
			 * @param filePath 읽을 파일 경로.
			 * @return 불러오기에 성공하면 true 이다.
			 */
			bool loadLayoutTemplate(const String& filePath);

			/**
			 * @brief 폴더 선택 대화상자를 띄우고 현재 선택된 형식으로 내보낸다.
			 * @details 내보내기 버튼이 쓰는 경로다.
			 * @return 내보내기에 성공하면 true 이다.
			 */
			bool requestExportReport();

			/**
			 * @brief 폴더 선택 대화상자를 띄우고 Markdown 을 내보낸다.
			 * @details 형식과 무관하게 Markdown 으로 내보낸다. 기존 호출부 호환을 위해 남긴다.
			 * @return 내보내기에 성공하면 true 이다.
			 */
			bool requestExportMarkdown();

			/**
			 * @brief 폴더 선택 대화상자를 띄우고 레이아웃 템플릿을 저장한다.
			 * @details 파일 이름은 DefaultLayoutTemplateFileName() 을 쓴다. ToolUiService 에는 저장
			 * 대화상자가 없어 폴더만 고르므로, **같은 폴더에 다시 저장하면 기존 템플릿을 묻지 않고
			 * 덮어쓴다.**
			 * @return 저장에 성공하면 true 이다.
			 */
			bool requestSaveLayoutTemplate();

			/**
			 * @brief 파일 선택 대화상자를 띄우고 레이아웃 템플릿을 불러온다.
			 * @return 불러오기에 성공하면 true 이다.
			 */
			bool requestLoadLayoutTemplate();

			/**
			 * @brief 마지막으로 내보낸 보고서 파일 경로를 반환한다.
			 * @return 파일 경로. 아직 내보내지 않았으면 빈 문자열이다.
			 */
			const String& getLastExportedReportPath() const;

			/**
			 * @brief 레이아웃 템플릿의 기본 파일 이름을 반환한다.
			 * @return 기본 파일 이름.
			 */
			static const String& DefaultLayoutTemplateFileName();

			/// 레이아웃 지시가 바뀌면 발생한다.
			RgFastSignal<void()> LayoutChangedEvent;

			/// 보고서 내보내기가 끝나면 출력 파일 경로와 함께 발생한다.
			RgFastSignal<void(const String&)> ReportExportedEvent;

		protected:
			JobReportPanel();

		private:
			void applyLocalizedText();
			void refreshRows();
			void refreshControls();

		private:
			struct Impl;

		private:
			std::unique_ptr<Impl> m_impl;
		};
	}
}
