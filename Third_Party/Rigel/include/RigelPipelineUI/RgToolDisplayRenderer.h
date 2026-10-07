#pragma once
#include "RigelUI/RgD2DStringResolver.h"
#include "RigelPipeline/RgPipelineGraph.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DToolBar.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

/**
 * @file RgToolDisplayRenderer.h
 * @brief Tool 입력/출력 표시 snapshot과 renderer public API를 정의한다.
 */

namespace rg
{

	namespace pipelineui
	{
		class D2DPopupService;

		rgPointerDeclaration(ToolDisplayRenderer);

		using ToolDisplayRendererFactory = std::function<ToolDisplayRendererPtr()>;

		enum class ToolDisplayItemOrigin
		{
			Unknown,
			Output,
			Input
		};

		/**
		 * @brief display item을 다시 표시할 때 복원할 지속 view 상태이다.
		 *
		 * renderer는 pan/zoom, window level 같은 UI 상태를 이 값으로 복원한다. 의도적으로 view parameter만
		 * 포함하며 image/data payload 소유권은 포함하지 않는다.
		 * @ingroup Pipeline
		 */
		struct RIGELPIPELINEUI_API ToolDisplayState
		{
			/// Pan/zoom 값이 유효하면 true이다.
			bool HasTransform = false;
			/// 이미지 표시 pan 오프셋이다.
			RgPoint2f Pan = rgPoint2f(0.0f, 0.0f);
			/// 이미지 표시 zoom 배율이다.
			RgSize2f Zoom = rgSize2f(1.0f, 1.0f);
			/// window level 범위가 유효하면 true이다.
			bool HasWindow = false;
			/// 표시 window 최소값이다.
			float WindowMin = 0.0f;
			/// 표시 window 최대값이다.
			float WindowMax = 255.0f;
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	프레임 크기가 바뀔 때 pan/zoom 을 **보고 있던 상대 영역이 유지되도록** 환산한다.
		///
		///			Pan 은 이미지 픽셀 좌표(window origin)이고 Zoom 은 이미지 1픽셀당 device 픽셀 수라
		///			둘 다 **절대값**이다. 크기가 다른 프레임에 그대로 옮기면 같은 값이 다른 영역을
		///			가리킨다(가로가 4배가 되면 좌상단 1/16 만 보인다). 그래서 크기 비로 환산한다 —
		///			pan 은 비례해 늘리고 zoom 은 반비례해 줄이면 화면에 담기는 **비율**이 보존된다.
		///
		///			HasTransform 이 false 이거나 어느 한쪽 크기가 0 이면 아무것도 하지 않는다.
		///			크기가 같으면 배율이 1 이라 값이 그대로 유지된다.
		///
		/// @param [in,out]	state   	환산할 표시 상태.
		/// @param 		   	fromSize	이 상태를 만든 프레임의 크기.
		/// @param 		   	toSize  	새로 표시할 프레임의 크기.
		RIGELPIPELINEUI_API void rescaleToolDisplayTransform(
			ToolDisplayState& state, const RgSize2u& fromSize, const RgSize2u& toSize);

		/**
		 * @brief ToolWorkspace가 ToolDisplayRenderer 갱신에 전달하는 불변 입력이다.
		 *
		 * snapshot은 live tool, 최신 run result, 표시 가능한 display item, 선택 item id, 초기 view state를
		 * 포함한다. renderer 구현체는 이를 한 번의 갱신 호출에 대한 현재 표시 상태로 다루어야 한다.
		 * 필요한 데이터를 복사하지 않는 한 DisplayItems에 대한 참조를 호출 이후까지 보관하지 않는다.
		 * @ingroup Pipeline
		 */
		struct RIGELPIPELINEUI_API ToolDisplaySnapshot
		{
			/// Display items available for rendering.
			std::vector<ToolDisplayItem> DisplayItems;
			/// 선택된 display item id이다.
			String SelectedDisplayItemId;
			/// 선택된 display item의 최초 병합 출처이다.
			ToolDisplayItemOrigin SelectedDisplayItemOrigin = ToolDisplayItemOrigin::Unknown;
			/// RVS Image2D provider 집합의 generation이다. 0이면 공유 Window 기능을 사용하지 않는다.
			std::uint64_t Image2DProviderGeneration = 0;
			/// Preview frame index for sequence payloads.
			size_t PreviewImageIndex = 0;
			/// renderer에 전달할 초기 표시 상태이다.
			ToolDisplayState InitialDisplayState;
			bool ShowAnalysisSubGraphics = true;
			bool ShowResultOverlay = true;
			int ResultOverlayOpacity = 180;
			bool ShowResultGraphics = true;
			/// snapshot을 생성한 Tool이다.
			PipelineToolPtr Tool;
			/// PipelineJob 안에서 Tool을 식별하는 안정적인 node id이다. 없으면 InvalidPipelineToolNodeId이다.
			PipelineToolNodeId ToolNodeId = InvalidPipelineToolNodeId;
			/// 실행 후 출력 payload를 담은 run result이다.
			PipelineRunResultPtr RunResult;

			/**
			 * @brief Finds the selected display item index in DisplayItems.
			 * @return size_t(-1) when no selected item exists.
			 */
			size_t findSelectedDisplayItemIndex() const;

			/**
			 * @brief Returns the selected display item, or nullptr when unavailable.
			 */
			const ToolDisplayItem* getSelectedDisplayItem() const;
		};

		/**
		 * @brief ToolWorkspace display host 안에서 하나의 ToolDisplaySnapshot을 렌더링하는 기반 클래스이다.
		 *
		 * renderer는 D2D root control을 제공하고, 필요하면 소유자 window에 native child HWND를 연결할 수 있다.
		 * ToolWorkspace는 renderer instance를 소유하며 선택 Tool, 선택 display item, run result가 바뀔 때마다
		 * refreshDisplay()를 호출한다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolDisplayRenderer
		{
		public:
			using Self = ToolDisplayRenderer;
			using Pointer = ToolDisplayRendererPtr;

			/**
			 * @brief renderer 리소스를 해제한다.
			 */
			virtual ~ToolDisplayRenderer();

			/**
			 * @brief host에 배치할 root control을 반환한다.
			 * @return renderer가 소유하거나 재사용하는 RigelUI control.
			 */
			virtual D2DControlPtr getControl() const = 0;

			/**
			 * @brief native child가 필요한 renderer를 지정 HWND 아래에 연결한다.
			 * @param hwnd native child parent가 될 HWND.
			 * @param popupService combo/menu/tooltip 등 popup 표시 서비스.
			 * @return 연결에 성공하면 true.
			 */
			virtual bool attachToParent(HWND hwnd, D2DPopupService* popupService = nullptr) = 0;

			/**
			 * @brief native child와 parent 연결을 해제한다.
			 */
			virtual void detachFromParent() = 0;

			/**
			 * @brief renderer에 최신 Tool display snapshot을 반영한다.
			 * @param snapshot 표시 항목, 선택 item, 실행 결과, 초기 view state를 담은 snapshot.
			 *
			 * ToolWorkspace가 renderer를 캐시해 재사용할 수 있으므로 구현체는 이 호출을
			 * 권위 있는 상태 갱신으로 보고 Tool/display-item별 내부 데이터를 교체해야 한다.
			 */
			virtual void refreshDisplay(const ToolDisplaySnapshot& snapshot) = 0;

			/**
			 * @brief Appends renderer-specific toolbar items to the shared ToolDisplayPane command strip.
			 */
			virtual void appendToolBarItems(std::vector<D2DToolBarItem>& items) const;

			/**
			 * @brief Handles a renderer-specific toolbar item invocation.
			 * @return true when the item id was handled by this renderer.
			 */
			virtual bool handleToolBarItem(const String& itemId);

			/**
			 * @brief Updates renderer-specific enabled/active state on the shared toolbar.
			 */
			virtual void updateToolBarState(D2DToolBar& toolBar) const;
			void setStringResolver(D2DStringResolver resolver);

		protected:
			const D2DStringResolver& getStringResolver() const;
			virtual void onStringResolverChanged();

		private:
			D2DStringResolver m_strings;
		};

		/** @brief 독립된 Image2D snapshot 표시용 기본 renderer를 생성한다. */
		RIGELPIPELINEUI_API ToolDisplayRendererPtr CreateImage2DDisplayRenderer();

		/**
		 * @brief ToolWorkspace display renderer factory를 등록하는 전역 registry이다.
		 *
		 * application 또는 module이 특정 ToolDisplayPayloadKind를 사용자 정의 renderer로 표시하려면 factory를
		 * 등록한다. Tool-specific 등록은 payload-kind 기본 등록보다 우선한다. registry는 renderer instance가
		 * 아니라 factory를 저장하며, ToolWorkspace가 내부에서 renderer instance를 소유하고 cache한다.
		 *
		 * @code
		 * ToolDisplayRendererRegistry::registerRendererFactory(
		 *     L"MyTool", ToolDisplayPayloadKind::Image2D,
		 *     [] { return MyImageRenderer::New(); });
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolDisplayRendererRegistry
		{
		public:
			using Factory = ToolDisplayRendererFactory;

			/**
			 * @brief 특정 tool type과 payload kind에 대한 renderer factory를 등록한다.
			 */
			static void registerRendererFactory(
				const String& toolTypeId,
				ToolDisplayPayloadKind payloadKind,
				Factory factory);

			/**
			 * @brief 특정 tool type의 모든 result payload에 사용할 renderer factory를 등록한다.
			 */
			static void registerResultDisplayFactory(const String& toolTypeId, Factory factory);

			/**
			 * @brief payload kind에 대한 대체 renderer factory를 등록한다.
			 */
			static void registerDefaultRendererFactory(ToolDisplayPayloadKind payloadKind, Factory factory);
		};

	}
}
