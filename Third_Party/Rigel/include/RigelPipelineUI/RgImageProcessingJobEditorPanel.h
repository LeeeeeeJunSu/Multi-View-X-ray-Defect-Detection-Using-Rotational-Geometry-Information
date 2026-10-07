#pragma once
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DStringResolver.h"
#include <functional>
#include <memory>

/**
 * @file RgImageProcessingJobEditorPanel.h
 * @brief ImageProcessingJob 편집용 RigelUI panel public API를 정의한다.
 */

namespace rg
{
	rgPointerDeclaration(PipelineRunResult);
	rgPointerDeclaration(PipelineTool);
	rgPointerDeclaration(PipelineToolRegistry);

	namespace imageprocessing
	{
		enum class ImageProcessingInputMode;
		rgPointerDeclaration(ImageProcessingJob);
	}

	namespace pipelineui
	{
		using ImageProcessingInputMode = imageprocessing::ImageProcessingInputMode;
		using ImageProcessingJob = imageprocessing::ImageProcessingJob;
		using ImageProcessingJobPtr = imageprocessing::ImageProcessingJobPtr;

		rgPointerDeclaration(D2DNativeWindowSlot);
		rgPointerDeclaration(ImageProcessingJobEditorPanel);
		rgPointerDeclaration(ToolListPanel);

		/**
		 * @brief ImageProcessingJob의 입력 범위, Tool 목록, Tool 설정, 실행 상태를 표시하고 편집하는 D2D panel이다.
		 *
		 * @note This is a maintenance-only specialized editor for ImageProcessingJob. New pipeline
		 * editor work should prefer ToolWorkspace with JobEditorPolicy. Keep changes here narrow
		 * unless they are required for existing ImageProcessingJob workflows.
		 *
		 * 이 control은 HWND 생성이나 native child 수명을 직접 소유하지 않는다. native child layout 갱신은
		 * `NativeLayoutRequestedEvent`를 통해 host/window 계층에 위임한다.
		 *
		 * @code
		 * auto panel = rg::pipelineui::ImageProcessingJobEditorPanel::New();
		 * panel->setToolRegistry(imageProcessingRegistry);
		 * panel->setJob(imageProcessingJob);
		 *
		 * panel->ViewInvalidatedEvent.connect([hostWindow]() {
		 *     hostWindow->invalidate();
		 * });
		 * panel->ToolListRequestedEvent.connect([panel]() {
		 *     showToolListPopup(panel->getToolListPanel());
		 * });
		 *
		 * rootLayout->place(panel, 0, 0);
		 *
		 * float inputMin = 0.0f;
		 * float inputMax = 0.0f;
		 * if (panel->getInputRange(inputMin, inputMax))
		 *     updateInputRangeStatus(inputMin, inputMax);
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ImageProcessingJobEditorPanel : public D2DGridPanel
		{
		public:
			using Self = ImageProcessingJobEditorPanel;
			using Pointer = ImageProcessingJobEditorPanelPtr;
			using ToolListRequestCallback = std::function<bool()>;

			rgNewMacro(Self);
			rgClassNameMacro(ImageProcessingJobEditorPanel);

			/// 선택 Tool이 바뀔 때 선택된 Tool을 전달한다.
			RgFastSignal<void(PipelineToolPtr)> ToolSelectedEvent;
			/// 편집 대상 job 실행이 시작될 때 발생한다.
			RgFastSignal<void()> JobRunStartedEvent;
			/// 편집 대상 job 실행이 끝날 때 run result를 전달한다.
			RgFastSignal<void(PipelineRunResultPtr)> JobRunFinishedEvent;
			/// status message가 바뀔 때 새 message를 전달한다.
			RgFastSignal<void(const String&)> StatusMessageChangedEvent;
			/// panel redraw가 필요할 때 발생한다.
			RgFastSignal<void()> ViewInvalidatedEvent;
			/// Tool list 표시가 필요할 때 발생한다.
			RgFastSignal<void()> ToolListRequestedEvent;
			/// native child layout 갱신이 필요할 때 발생한다.
			RgFastSignal<void()> NativeLayoutRequestedEvent;

			/**
			 * @brief panel 내부 상태와 signal 연결을 해제한다.
			 */
			~ImageProcessingJobEditorPanel() override;

			/**
			 * @brief Tool list 표시 요청을 host가 처리할 callback으로 설정한다.
			 */
			void setToolListRequestCallback(ToolListRequestCallback callback);
			/**
			 * @brief ImageProcessing Tool registry를 설정한다.
			 */
			void setToolRegistry(PipelineToolRegistryPtr imageProcessingRegistry);
			/**
			 * @brief 현재 panel에 설정된 ImageProcessing Tool registry를 반환한다.
			 */
			PipelineToolRegistryPtr getToolRegistry() const;

			/**
			 * @brief 편집 대상 ImageProcessingJob을 설정한다.
			 */
			void setJob(ImageProcessingJobPtr job);
			/**
			 * @brief 현재 편집 대상 ImageProcessingJob을 반환한다.
			 */
			ImageProcessingJobPtr getJob() const;
			/**
			 * @brief 현재 job의 input range 값을 반환한다.
			 *
			 * 편집 대상 job이나 입력 이미지가 없으면 `false`를 반환하고 `minVal`, `maxVal`은 0.0f로 초기화한다.
			 */
			bool getInputRange(float& minVal, float& maxVal) const;

			/**
			 * @brief Job 입력 Tool 편집 영역을 선택한다.
			 */
			bool selectInputTool();
			/**
			 * @brief 지정 index의 processing Tool을 선택한다.
			 */
			bool selectTool(size_t index);
			/**
			 * @brief 현재 선택된 processing Tool index를 반환한다.
			 */
			size_t getSelectedToolIndex() const;
			/**
			 * @brief 현재 선택된 processing Tool을 반환한다.
			 */
			PipelineToolPtr getSelectedTool() const;

			/**
			 * @brief panel 내부 ToolListPanel을 반환한다.
			 */
			ToolListPanelPtr getToolListPanel() const;
			/**
			 * @brief 현재 status message를 반환한다.
			 */
			String getStatusMessage() const;
			void setStringResolver(D2DStringResolver resolver);

			/**
			 * @brief panel 표시 상태를 다시 계산하고 redraw를 요청한다.
			 */
			void refresh();
			/**
			 * @brief native child slot layout 갱신을 요청한다.
			 */
			void refreshNativeLayout();

			/**
			 * @brief panel 내용을 렌더링한다.
			 */
			void draw(const D2DRenderContext& context) const override;
			/**
			 * @brief mouse down 입력을 처리한다.
			 */
			bool handleMouseDown(float x, float y) override;
			/**
			 * @brief mouse double click 입력을 처리한다.
			 */
			bool handleMouseDoubleClick(float x, float y) override;
			/**
			 * @brief mouse move 입력을 처리한다.
			 */
			bool handleMouseMove(float x, float y) override;
			/**
			 * @brief mouse up 입력을 처리한다.
			 */
			bool handleMouseUp(float x, float y) override;
			/**
			 * @brief mouse wheel 입력을 처리한다.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			/**
			 * @brief key down 입력을 처리한다.
			 */
			bool handleKeyDown(WPARAM key) override;

		protected:
			ImageProcessingJobEditorPanel();

		private:
			friend struct ImageProcessingJobEditorPanelAccess;
			struct State;

			D2DNativeWindowSlotPtr getInputRangeSlot() const;

		private:
			std::unique_ptr<State> m_state;
		};
	}
}
