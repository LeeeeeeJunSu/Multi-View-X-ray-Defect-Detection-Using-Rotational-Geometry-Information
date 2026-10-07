#pragma once
#include "RgImageProcessingJobEditorPanel.h"
#include "RigelUI/RgD2DWindow.h"
#include <memory>

/**
 * @file RgImageProcessingJobEditorWindow.h
 * @brief ImageProcessingJobEditorPanel을 단독 HWND로 표시하는 window wrapper public API를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(ImageProcessingJobEditorWindow);
		struct ImageProcessingJobEditorWindowState;

		/**
		 * @brief ImageProcessingJobEditorPanel을 root control로 보유하고 native child와 ToolList popup을 관리하는 D2DWindow wrapper이다.
		 *
		 * 새 UI에서는 `ImageProcessingJobEditorPanel`을 직접 host에 배치하는 방식을 우선한다. 이 wrapper는 기존
		 * ImageProcessingJob 편집 흐름과 standalone HWND 사용처를 위한 호환 계층이다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ImageProcessingJobEditorWindow : public D2DWindow
		{
		public:
			using Self = ImageProcessingJobEditorWindow;
			using Pointer = ImageProcessingJobEditorWindowPtr;

			rgNewMacro(Self);
			rgClassNameMacro(ImageProcessingJobEditorWindow);

			/// 내부 panel의 선택 Tool 변경을 전달한다.
			RgFastSignal<void(PipelineToolPtr)> ToolSelectedEvent;
			/// 내부 panel의 job 실행 시작을 전달한다.
			RgFastSignal<void()> JobRunStartedEvent;
			/// 내부 panel의 job 실행 완료 결과를 전달한다.
			RgFastSignal<void(PipelineRunResultPtr)> JobRunFinishedEvent;
			/// 내부 panel의 status message 변경을 전달한다.
			RgFastSignal<void(const String&)> StatusMessageChangedEvent;

			RIGELPIPELINEUI_DEPRECATED("Host ImageProcessingJobEditorPanel directly instead.")
			/**
			 * @brief child HWND를 생성하고 native input range host를 초기화한다.
			 */
			bool create(HWND parent, RgBox2i bounds);

			/**
			 * @brief window가 소유한 ImageProcessingJobEditorPanel을 반환한다.
			 */
			ImageProcessingJobEditorPanelPtr getPanel() const;

			/**
			 * @brief 내부 panel에 ImageProcessing Tool registry를 설정한다.
			 */
			void setToolRegistry(PipelineToolRegistryPtr imageProcessingRegistry);
			/**
			 * @brief 내부 panel의 ImageProcessing Tool registry를 반환한다.
			 */
			PipelineToolRegistryPtr getToolRegistry() const;

			/**
			 * @brief 내부 panel의 편집 대상 ImageProcessingJob을 설정한다.
			 */
			void setJob(ImageProcessingJobPtr job);
			/**
			 * @brief 내부 panel의 편집 대상 ImageProcessingJob을 반환한다.
			 */
			ImageProcessingJobPtr getJob() const;
			/**
			 * @brief 내부 panel의 현재 input range 값을 반환한다.
			 *
			 * 편집 대상 job이나 입력 이미지가 없으면 `false`를 반환하고 `minVal`, `maxVal`은 0.0f로 초기화한다.
			 */
			bool getInputRange(float& minVal, float& maxVal) const;

			/**
			 * @brief 내부 panel에서 입력 Tool 편집 영역을 선택한다.
			 */
			bool selectInputTool();
			/**
			 * @brief 내부 panel에서 지정 index의 processing Tool을 선택한다.
			 */
			bool selectTool(size_t index);
			/**
			 * @brief 내부 panel의 현재 선택 Tool index를 반환한다.
			 */
			size_t getSelectedToolIndex() const;
			/**
			 * @brief 내부 panel의 현재 선택 Tool을 반환한다.
			 */
			PipelineToolPtr getSelectedTool() const;

			/**
			 * @brief 내부 panel의 ToolListPanel을 반환한다.
			 */
			ToolListPanelPtr getToolListPanel() const;
			/**
			 * @brief 내부 panel의 status message를 반환한다.
			 */
			String getStatusMessage() const;
			void setStringResolver(D2DStringResolver resolver);

		protected:
			ImageProcessingJobEditorWindow();
			bool onClose(LRESULT& result) override;
			bool onDestroy(LRESULT& result) override;

		private:
			bool showToolList();
			bool ensureNativeChildren();
			void closeNativeChildren();
			void layoutNativeChildren();
			void initializeInputRangeEditor();

		private:
			ImageProcessingJobEditorPanelPtr m_panel;
			std::shared_ptr<ImageProcessingJobEditorWindowState> m_state;
			D2DStringResolver m_strings;
		};
	}
}
