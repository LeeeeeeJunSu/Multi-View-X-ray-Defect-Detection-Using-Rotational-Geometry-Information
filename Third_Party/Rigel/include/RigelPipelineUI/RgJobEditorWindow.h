#pragma once
#include "RgJobEditorPanel.h"
#include "RigelUI/RgD2DWindow.h"

/**
 * @file RgJobEditorWindow.h
 * @brief JobEditorPanel을 D2DWindow로 제공하는 window wrapper를 정의한다.
 */

namespace rg
{
	class JobEditorPolicy;

	namespace pipelineui
	{
		rgPointerDeclaration(JobEditorWindow);

		/**
		 * @brief 기본 JobEditor 흐름을 제공하는 편의 D2DWindow wrapper이다.
		 *
		 * JobEditorWindow는 JobEditorPanel을 root control로 배치하고 기본 ToolList popup만 소유한다.
		 * Tool 더블클릭 편집 요청은 JobEditorPanel의 ToolEditRequestedEvent/callback으로만 전달되며,
		 * ToolEditor popup 또는 layout 구성은 클라이언트가 직접 결정한다.
		 *
		 * @code
		 * auto window = JobEditorWindow::New();
		 * window->create(parentHwnd, rgBox2i(0, 0, 1200, 800));
		 * window->setPipelineJob(job, policy);
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API JobEditorWindow : public D2DWindow
		{
		public:
			using Self = JobEditorWindow;
			using Pointer = JobEditorWindowPtr;

			rgNewMacro(Self);
			rgClassNameMacro(JobEditorWindow);

			/**
			 * @brief JobEditorWindow HWND를 생성한다.
			 * @param owner owner HWND.
			 * @param bounds 생성할 window bounds.
			 * @return 생성에 성공하면 true.
			 */
			bool create(HWND owner, const RgBox2i& bounds);

			/**
			 * @brief window가 소유한 JobEditorPanel을 반환한다.
			 * @return 내부 JobEditorPanel.
			 */
			JobEditorPanelPtr getPanel() const;

			/**
			 * @brief 내부 JobEditorPanel에 job과 edit policy를 설정한다.
			 */
			void setPipelineJob(PipelineJobPtr job, const JobEditorPolicy& policy);

			/**
			 * @brief 내부 JobEditorPanel의 edit policy를 갱신한다.
			 */
			void setJobEditorPolicy(const JobEditorPolicy& policy);

			/**
			 * @brief edit policy를 제거하고 내부 JobEditorPanel을 unrestricted editing 상태로 되돌린다.
			 */
			void clearJobEditorPolicy();
			const JobEditorPolicy* getJobEditorPolicy() const;
			void setStringResolver(D2DStringResolver resolver);

		protected:
			JobEditorWindow();
			bool onClose(LRESULT& result) override;
			bool onDestroy(LRESULT& result) override;

		private:
			bool showToolList();
			void closeOwnedToolWindows();
			bool handleContextMenu(HWND hwnd, LPARAM lParam, LRESULT& result);

		private:
			JobEditorPanelPtr m_panel;
			D2DWindowPtr m_toolListWindow;
			D2DStringResolver m_strings;
		};
	}
}
