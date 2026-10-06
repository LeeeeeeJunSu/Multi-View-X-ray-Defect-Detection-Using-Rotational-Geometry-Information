#pragma once

#include "RigelUI/RgD2DControl.h"

#include <cstdint>
#include <map>
#include <memory>
#include <utility>
#include <vector>

/**
 * @file RgD2DLayout.h
 * @brief RigelUI panel, decorator, border, grid, dock, scroll layout control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DPanel);
		rgPointerDeclaration(D2DDecorator);
		rgPointerDeclaration(D2DBorder);
		rgPointerDeclaration(D2DExpander);
		rgPointerDeclaration(D2DCollapsiblePane);
		rgPointerDeclaration(D2DCollapsiblePaneHost);
		rgPointerDeclaration(D2DAbsolutePanel);
		rgPointerDeclaration(D2DStackPanel);
		rgPointerDeclaration(D2DGridPanel);
		rgPointerDeclaration(D2DDockPanel);
		rgPointerDeclaration(D2DScrollViewer);
		class D2DExpanderPM;
		class D2DAbsolutePanelPM;
		class D2DGridPanelPM;
		class D2DDockPanelPM;
		class D2DStackPanelPM;
		class D2DCollapsiblePanePM;
		class D2DCollapsiblePaneHostPM;
		class D2DPanelPointerRoutingPM;
		class D2DPointerStatePM;
		struct D2DExpanderPMResult;
		struct D2DCollapsiblePanePMResult;
		struct D2DCollapsiblePaneHostPMResult;

		/**
		 * @brief D2DStackPanel의 child 배치 방향이다.
		 */
		enum class D2DStackOrientation
		{
			/// child를 왼쪽에서 오른쪽으로 배치한다.
			Horizontal,
			/// child를 위에서 아래로 배치한다.
			Vertical
		};

		/**
		 * @brief 여러 child control을 소유하고 hit-test/input routing을 수행하는 panel base이다.
		 *
		 * D2DPanel은 child invalidation을 부모로 전파하고, topmost child부터 입력을 라우팅한다.
		 * capture 중인 child가 있으면 bounds 밖 move/up도 해당 child로 전달한다.
		 */
		class RIGELUI_API D2DPanel : public D2DControl
		{
		public:
			using Self = D2DPanel;
			using Pointer = D2DPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DPanel);

			/**
			 * @brief 모든 child와 invalidation 연결을 해제한다.
			 */
			~D2DPanel() override;

			/**
			 * @brief 모든 child control을 제거한다.
			 */
			virtual void clearChildren();

			/**
			 * @brief child control을 panel 끝에 추가한다.
			 * @param child 추가할 child control.
			 */
			void addChild(D2DControlPtr child);

			/**
			 * @brief 지정 child control을 제거한다.
			 * @param child 제거할 child control.
			 * @return 제거되었으면 true.
			 */
			virtual bool removeChild(D2DControlPtr child);

			/**
			 * @brief child control 개수를 반환한다.
			 * @return child 개수.
			 */
			size_t numberOfChildren() const;

			/**
			 * @brief 지정 index의 child control을 반환한다.
			 * @param index child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getChild(size_t index) const;

			/**
			 * @brief child measure 결과를 기준으로 panel desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief child를 panel bounds 안에 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief visible child를 순서대로 그린다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief visual child 개수를 반환한다.
			 * @return visible traversal 대상 child 개수.
			 */
			size_t getVisualChildCount() const override;

			/**
			 * @brief 지정 visual child를 반환한다.
			 * @param index visual child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getVisualChild(size_t index) const override;

			/**
			 * @brief 지정 좌표의 topmost child cursor를 반환한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief capture 중인 child가 있는지 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief 지정 좌표의 tooltip text를 반환한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return tooltip text. 없으면 빈 문자열.
			 */
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief mouse down을 topmost hit child에 라우팅한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;
			bool handleRightMouseDown(float x, float y) override;
			bool handleMiddleMouseDown(float x, float y) override;

			/**
			 * @brief mouse double click을 topmost hit child에 라우팅한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief mouse move를 hover/capture child에 라우팅한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return child가 처리했거나 hover 상태가 바뀌었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up을 pressed/capture child에 라우팅한다.
			 * @param x panel 좌표계 X.
			 * @param y panel 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;
			bool handleRightMouseUp(float x, float y) override;
			bool handleMiddleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;

			/**
			 * @brief wheel 입력을 hit child에 라우팅한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;

			/**
			 * @brief child pointer/capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief key down을 focused child에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @return child가 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key down을 focused child에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return child가 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 focused child에 라우팅한다.
			 * @param ch 입력 문자.
			 * @return child가 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const override;

		protected:
			D2DPanel();
			const std::vector<D2DControlPtr>& children() const;

		private:
			struct ChildInvalidationConnections
			{
				SigConnectionPtr Visual;
				SigConnectionPtr Measure;
				SigConnectionPtr Arrange;
			};

			ChildInvalidationConnections connectChildInvalidation(D2DControlPtr child);
			uint64_t ownerToken(const D2DControlPtr& child) const;
			D2DControlPtr childForOwner(uint64_t owner) const;
			bool updateHoveredChild(D2DControlPtr child);
			void updateCapturedChild(D2DControlPtr child);

		private:
			std::vector<D2DControlPtr> m_children;
			std::vector<ChildInvalidationConnections> m_childInvalidationConnections;
			std::map<const D2DControl*, uint64_t> m_childOwnerTokens;
			std::unique_ptr<D2DPanelPointerRoutingPM> m_pointerRoutingPM;
		};

		/**
		 * @brief 하나의 child control을 감싸는 decorator base이다.
		 *
		 * border, scroll viewer처럼 단일 content에 layout/drawing/input 부가 동작을 더하는
		 * control들이 상속한다.
		 */
		class RIGELUI_API D2DDecorator : public D2DControl
		{
		public:
			using Self = D2DDecorator;
			using Pointer = D2DDecoratorPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DDecorator);

			/**
			 * @brief child와 invalidation 연결을 해제한다.
			 */
			~D2DDecorator() override;

			/**
			 * @brief decorator가 감쌀 child를 설정한다.
			 * @param child 새 child control.
			 */
			void setChild(D2DControlPtr child);

			/**
			 * @brief 현재 child control을 반환한다.
			 * @return child control. 없으면 nullptr.
			 */
			D2DControlPtr getChild() const;

			/**
			 * @brief child measure 결과를 기준으로 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief child를 decorator content bounds 안에 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief child를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief visual child 개수를 반환한다.
			 * @return child가 있으면 1, 없으면 0.
			 */
			size_t getVisualChildCount() const override;

			/**
			 * @brief visual child를 반환한다.
			 * @param index visual child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getVisualChild(size_t index) const override;

			/**
			 * @brief 지정 좌표의 child cursor를 반환한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief child mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief 지정 좌표의 child tooltip text를 반환한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return tooltip text. 없으면 빈 문자열.
			 */
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief mouse down을 child에 라우팅한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;
			bool handleRightMouseDown(float x, float y) override;
			bool handleMiddleMouseDown(float x, float y) override;

			/**
			 * @brief mouse double click을 child에 라우팅한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief mouse move를 child에 라우팅한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return child가 처리했거나 hover 상태가 바뀌었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up을 child에 라우팅한다.
			 * @param x decorator 좌표계 X.
			 * @param y decorator 좌표계 Y.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;
			bool handleRightMouseUp(float x, float y) override;
			bool handleMiddleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;

			/**
			 * @brief wheel 입력을 child에 라우팅한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return child가 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;

			/**
			 * @brief child pointer/capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief key down을 child에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @return child가 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key down을 child에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return child가 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 child에 라우팅한다.
			 * @param ch 입력 문자.
			 * @return child가 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const override;

		protected:
			D2DDecorator();

		private:
			void connectChildInvalidation(D2DControlPtr child);
			uint64_t ownerToken(const D2DControlPtr& child) const;
			D2DControlPtr childForOwner(uint64_t owner) const;
			bool updateHoveredChild(D2DControlPtr child);
			void updateCapturedChild(D2DControlPtr child);

		private:
			D2DControlPtr m_child;
			SigConnectionPtr m_childVisualInvalidatedConnection;
			SigConnectionPtr m_childMeasureInvalidatedConnection;
			SigConnectionPtr m_childArrangeInvalidatedConnection;
			uint64_t m_childOwnerToken = 0;
			std::unique_ptr<D2DPointerStatePM> m_pointerStatePM;
		};

		/**
		 * @brief child를 가로 또는 세로 방향으로 순차 배치하는 panel이다.
		 */
		class RIGELUI_API D2DStackPanel : public D2DPanel
		{
		public:
			using Self = D2DStackPanel;
			using Pointer = D2DStackPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DStackPanel);
			~D2DStackPanel() override;

			/**
			 * @brief child 배치 방향을 설정한다.
			 * @param orientation 새 배치 방향.
			 */
			void setOrientation(D2DStackOrientation orientation);

			/**
			 * @brief child 배치 방향을 반환한다.
			 * @return 현재 배치 방향.
			 */
			D2DStackOrientation getOrientation() const;

			/**
			 * @brief child 사이 간격을 설정한다.
			 * @param spacing 간격 값.
			 */
			void setSpacing(float spacing);

			/**
			 * @brief child 사이 간격을 반환한다.
			 * @return 간격 값.
			 */
			float getSpacing() const;

			/**
			 * @brief panel padding을 설정한다.
			 * @param padding 네 방향 padding.
			 */
			void setPadding(const D2DThickness& padding);

			/**
			 * @brief panel padding을 반환한다.
			 * @return padding 참조.
			 */
			const D2DThickness& getPadding() const;

			/**
			 * @brief stack 방향과 spacing/padding을 반영해 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief child를 stack 방향으로 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DStackPanel();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};

		/**
		 * @brief child별 명시 bounds를 사용해 절대 위치에 배치하는 panel이다.
		 */
		class RIGELUI_API D2DAbsolutePanel : public D2DPanel
		{
		public:
			using Self = D2DAbsolutePanel;
			using Pointer = D2DAbsolutePanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DAbsolutePanel);
			~D2DAbsolutePanel() override;

			/**
			 * @brief 지정 child에 저장할 absolute rect를 설정한다.
			 * @param child 대상 child control.
			 * @param bounds panel origin을 더하는 좌표 변환 없이 저장되며 child->arrange에 그대로 전달되는 rect.
			 */
			void setChildBounds(D2DControlPtr child, const RgBox2f& bounds);

			/**
			 * @brief 지정 child에 저장된 absolute rect를 반환한다.
			 * @param child 대상 child control.
			 * @param bounds 좌표 변환 없이 저장된 rect를 받을 출력 값.
			 * @return 저장된 rect가 있으면 true.
			 */
			bool getChildBounds(D2DControlPtr child, RgBox2f& bounds) const;

			/**
			 * @brief 저장된 child bounds에 따라 child를 배치한다.
			 * @param bounds panel arrange bounds.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DAbsolutePanel();
			void setChildBoundsD2D(D2DControlPtr child, const D2D1_RECT_F& bounds);
			bool getChildBoundsD2D(D2DControlPtr child, D2D1_RECT_F& bounds) const;

		private:
			struct ChildBounds
			{
				D2DControlPtr Child;
				D2D1_RECT_F Bounds;
			};

			struct Impl;
			std::unique_ptr<Impl> m_impl;
			std::vector<ChildBounds> m_childBounds;
		};

		/**
		 * @brief child 주변에 padding, 배경, border, corner radius를 적용하는 decorator이다.
		 */
		class RIGELUI_API D2DBorder : public D2DDecorator
		{
		public:
			using Self = D2DBorder;
			using Pointer = D2DBorderPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DBorder);

			~D2DBorder();

			/**
			 * @brief child content padding을 설정한다.
			 * @param padding 네 방향 padding.
			 */
			void setPadding(const D2DThickness& padding);

			/**
			 * @brief child content padding을 반환한다.
			 * @return padding 참조.
			 */
			const D2DThickness& getPadding() const;

			/**
			 * @brief border corner radius를 설정한다.
			 * @param radius corner radius.
			 */
			void setCornerRadius(float radius);

			/**
			 * @brief border corner radius를 반환한다.
			 * @return corner radius.
			 */
			float getCornerRadius() const;

			/**
			 * @brief 배경 그리기 여부를 설정한다.
			 * @param enabled 배경을 그리면 true.
			 */
			void setDrawBackground(bool enabled);

			/**
			 * @brief 배경 그리기 여부를 반환한다.
			 * @return 배경을 그리면 true.
			 */
			bool getDrawBackground() const;

			/**
			 * @brief border 그리기 여부를 설정한다.
			 * @param enabled border를 그리면 true.
			 */
			void setDrawBorder(bool enabled);

			/**
			 * @brief border 그리기 여부를 반환한다.
			 * @return border를 그리면 true.
			 */
			bool getDrawBorder() const;

			/**
			 * @brief padding을 반영한 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief padding을 반영해 child를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief 배경, border, child를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

		protected:
			D2DBorder();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};

		/**
		 * @brief header와 접기/펼치기 상태를 가진 단일 child decorator이다.
		 */
		class RIGELUI_API D2DExpander : public D2DDecorator
		{
		public:
			using Self = D2DExpander;
			using Pointer = D2DExpanderPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DExpander);

			/**
			 * @brief header text를 설정한다.
			 * @param text 새 header text.
			 */
			void setHeaderText(const String& text);

			/**
			 * @brief header text를 반환한다.
			 * @return header text.
			 */
			const String& getHeaderText() const;

			/**
			 * @brief 목표 expanded 상태를 설정한다.
			 * @param expanded 펼쳐진 상태이면 true.
			 * @param animated animation을 사용하면 true.
			 */
			void setExpanded(bool expanded, bool animated = true);

			/**
			 * @brief 목표 expanded 상태를 반환한다.
			 * @return 목표 상태가 expanded이면 true.
			 */
			bool isExpanded() const;

			/**
			 * @brief header 높이를 설정한다.
			 * @param height header 높이.
			 */
			void setHeaderHeight(float height);

			/**
			 * @brief header 높이를 반환한다.
			 * @return header 높이.
			 */
			float getHeaderHeight() const;

			/**
			 * @brief expand/collapse animation 시간을 설정한다.
			 * @param durationMs animation 시간 millisecond.
			 */
			void setAnimationDurationMs(uint32_t durationMs);

			/**
			 * @brief expand/collapse animation 시간을 반환한다.
			 * @return animation 시간 millisecond.
			 */
			uint32_t getAnimationDurationMs() const;

			bool advanceAnimation(uint64_t nowMs) override;
			bool hasActiveAnimation() const override;
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;
			void draw(const D2DRenderContext& context) const override;
			size_t getVisualChildCount() const override;
			D2DControlPtr getVisualChild(size_t index) const override;
			D2DControlCursor getCursor(float x, float y) const override;
			bool isMouseCaptureActive() const override;
			String getTooltipText(float x, float y) const override;
			bool handleMouseDown(float x, float y) override;
			bool handleMouseDoubleClick(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;
			bool cancelPointerState() override;
			bool handleKeyDown(WPARAM key) override;
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;
			bool handleChar(wchar_t ch) override;

			/// 목표 expanded 상태 변경 시 즉시 발생하는 signal이다.
			~D2DExpander() override;

			RgFastSignal<void(D2DExpander*, bool)> ExpandedChangedEvent;

		protected:
			D2DExpander();

		private:
			bool isContentTraversable() const;
			bool isHeaderHit(float x, float y) const;
			bool isContentHit(float x, float y) const;
			float contentProgress() const;
			void clearCollapsedChildState();
			bool applyPMResult(const D2DExpanderPMResult& result);

		private:
			D2DExpanderPM* m_pm;
		};

		/**
		 * @brief D2DCollapsiblePane이 접히는 기준 가장자리이다.
		 */
		enum class D2DCollapsiblePaneSide
		{
			/// 왼쪽 pane이다. 펼침 시 content가 왼쪽, toggle strip이 오른쪽에 배치된다.
			Left,
			/// 위쪽 pane이다. 펼침 시 content가 위쪽, toggle strip이 아래쪽에 배치된다.
			Top,
			/// 오른쪽 pane이다. 펼침 시 toggle strip이 왼쪽, content가 오른쪽에 배치된다.
			Right,
			/// 아래쪽 pane이다. 펼침 시 toggle strip이 위쪽, content가 아래쪽에 배치된다.
			Bottom
		};

		/**
		 * @brief 상하좌우 dock 영역에서 제자리 접기/펴기를 제공하는 단일 child decorator이다.
		 *
		 * expanded size는 toggle strip을 포함한 전체 두께이다. collapsed size는 접힌 상태에서도
		 * 남아 있는 toggle strip 두께이다.
		 */
		class RIGELUI_API D2DCollapsiblePane : public D2DDecorator
		{
		public:
			using Self = D2DCollapsiblePane;
			using Pointer = D2DCollapsiblePanePtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DCollapsiblePane);
			~D2DCollapsiblePane() override;

			void setSide(D2DCollapsiblePaneSide side);
			D2DCollapsiblePaneSide getSide() const;

			void setTitle(const String& title);
			const String& getTitle() const;

			void setHeaderHeight(float height);
			float getHeaderHeight() const;

			void setExpanded(bool expanded, bool animated = true);
			bool isExpanded() const;

			void setExpandedSize(float size);
			float getExpandedSize() const;

			void setCollapsedSize(float size);
			float getCollapsedSize() const;

			void setAnimationDurationMs(uint32_t durationMs);
			uint32_t getAnimationDurationMs() const;

			bool advanceAnimation(uint64_t nowMs) override;
			bool hasActiveAnimation() const override;
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;
			void draw(const D2DRenderContext& context) const override;
			size_t getVisualChildCount() const override;
			D2DControlPtr getVisualChild(size_t index) const override;
			D2DControlCursor getCursor(float x, float y) const override;
			bool isMouseCaptureActive() const override;
			String getTooltipText(float x, float y) const override;
			bool handleMouseDown(float x, float y) override;
			bool handleRightMouseDown(float x, float y) override;
			bool handleMiddleMouseDown(float x, float y) override;
			bool handleMouseDoubleClick(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleRightMouseUp(float x, float y) override;
			bool handleMiddleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;
			bool cancelPointerState() override;
			bool handleKeyDown(WPARAM key) override;
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;
			bool handleChar(wchar_t ch) override;
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const override;

			/// 목표 expanded 상태 변경 시 즉시 발생하는 signal이다.
			RgFastSignal<void(D2DCollapsiblePane*, bool)> ExpandedChangedEvent;

		protected:
			D2DCollapsiblePane();

		private:
			bool isHorizontalSide() const;
			bool isContentTraversable() const;
			bool isHeaderButtonHit(float x, float y) const;
			bool isContentHit(float x, float y) const;
			float effectiveExpandedSize() const;
			float contentProgress() const;
			float currentThickness() const;
			D2D1_RECT_F headerRectD2D() const;
			D2D1_RECT_F headerButtonRectD2D() const;
			D2D1_RECT_F visibleContentRectD2D() const;
			D2D1_RECT_F expandedContentRectD2D() const;
			D2D1_RECT_F childContentRectD2D() const;
			void clearCollapsedChildState();
			void applyPMResult(const D2DCollapsiblePanePMResult& result);

		private:
			D2DCollapsiblePanePM* m_pm;
		};

		class RIGELUI_API D2DCollapsiblePaneHost : public D2DPanel
		{
		public:
			using Self = D2DCollapsiblePaneHost;
			using Pointer = D2DCollapsiblePaneHostPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DCollapsiblePaneHost);
			~D2DCollapsiblePaneHost() override;

			void setSide(D2DCollapsiblePaneSide side);
			D2DCollapsiblePaneSide getSide() const;

			void setExpandedSize(float size);
			float getExpandedSize() const;

			void setTabStripSize(float size);
			float getTabStripSize() const;

			void setHeaderHeight(float height);
			float getHeaderHeight() const;

			void addPane(D2DCollapsiblePanePtr pane);
			bool removePane(D2DCollapsiblePanePtr pane);
			void clearPanes();
			bool removeChild(D2DControlPtr child) override;
			void clearChildren() override;
			size_t getPaneCount() const;
			D2DCollapsiblePanePtr getPane(size_t index) const;

			void setActivePane(D2DCollapsiblePanePtr pane);
			D2DCollapsiblePanePtr getActivePane() const;

			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;
			void arrange(const D2D1_RECT_F& bounds) override;
			void draw(const D2DRenderContext& context) const override;
			size_t getVisualChildCount() const override;
			D2DControlPtr getVisualChild(size_t index) const override;
			D2DControlCursor getCursor(float x, float y) const override;
			bool isMouseCaptureActive() const override;
			String getTooltipText(float x, float y) const override;
			bool handleMouseDown(float x, float y) override;
			bool handleMouseMove(float x, float y) override;
			bool handleMouseUp(float x, float y) override;
			bool handleRightMouseDown(float x, float y) override;
			bool handleMiddleMouseDown(float x, float y) override;
			bool handleMouseDoubleClick(float x, float y) override;
			bool handleRightMouseUp(float x, float y) override;
			bool handleMiddleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;
			bool cancelPointerState() override;
			bool handleKeyDown(WPARAM key) override;
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;
			bool handleChar(wchar_t ch) override;
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const override;

			RgFastSignal<void(D2DCollapsiblePaneHost*, D2DCollapsiblePanePtr)> ActivePaneChangedEvent;

		protected:
			D2DCollapsiblePaneHost();

		private:
			using D2DPanel::addChild;

			bool isHorizontalSide() const;
			bool isActivePaneVisible() const;
			bool isActivePaneVisibleEnabled() const;
			bool isPaneTabVisible(const D2DCollapsiblePanePtr& pane) const;
			bool isPaneTabVisibleEnabled(const D2DCollapsiblePanePtr& pane) const;
			bool usesHeaderTabs() const;
			size_t tabPaneCount() const;
			bool isHostContentHit(float x, float y) const;
			D2D1_RECT_F activePaneRectD2D() const;
			D2D1_RECT_F tabStripRectD2D() const;
			D2D1_RECT_F tabRectD2D(size_t inactiveIndex) const;
			D2DCollapsiblePanePtr paneFromTabHit(float x, float y) const;
			size_t paneIndex(D2DCollapsiblePanePtr pane) const;
			D2DCollapsiblePanePtr paneAtPMIndex(size_t index) const;
			void clearPaneState(D2DCollapsiblePanePtr pane);
			void applyPaneState();
			void applyPMResult(const D2DCollapsiblePaneHostPMResult& result);

		private:
			D2DCollapsiblePaneHostPM* m_pm;
			std::vector<D2DCollapsiblePanePtr> m_panes;
		};

		/**
		 * @brief grid row/column 크기 해석 방식이다.
		 */
		enum class D2DGridLengthType
		{
			/// 고정 pixel 크기이다.
			Pixel,
			/// Pixel과 같은 고정 크기 alias이다.
			Fixed = Pixel,
			/// child desired size에 맞춘다.
			Auto,
			/// 남은 공간을 weight 비율로 나눈다.
			Star
		};

		/**
		 * @brief D2DGridPanel row/column 길이를 표현하는 값 객체이다.
		 */
		struct RIGELUI_API D2DGridLength
		{
			/**
			 * @brief 고정 pixel 길이를 만든다.
			 * @param pixels pixel 길이.
			 * @return fixed grid length.
			 */
			static D2DGridLength Fixed(float pixels);

			/**
			 * @brief 고정 pixel 길이를 만든다.
			 * @param pixels pixel 길이.
			 * @return pixel grid length.
			 */
			static D2DGridLength Pixel(float pixels);

			/**
			 * @brief auto 길이를 만든다.
			 * @return auto grid length.
			 */
			static D2DGridLength Auto();

			/**
			 * @brief star 길이를 만든다.
			 * @param weight star weight.
			 * @return star grid length.
			 */
			static D2DGridLength Star(float weight = 1.0f);

			/// 길이 해석 방식이다.
			D2DGridLengthType Type = D2DGridLengthType::Star;
			/// pixel 값 또는 star weight이다.
			float Value = 1.0f;
		};

		/**
		 * @brief row/column 정의와 child cell 정보를 사용해 child를 배치하는 grid panel이다.
		 */
		class RIGELUI_API D2DGridPanel : public D2DPanel
		{
		public:
			using Self = D2DGridPanel;
			using Pointer = D2DGridPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DGridPanel);
			~D2DGridPanel() override;

			/**
			 * @brief grid row 정의를 설정한다.
			 * @param rows row 길이 목록.
			 */
			void setRows(const std::vector<D2DGridLength>& rows);

			/**
			 * @brief grid column 정의를 설정한다.
			 * @param columns column 길이 목록.
			 */
			void setColumns(const std::vector<D2DGridLength>& columns);

			/**
			 * @brief child와 cell mapping을 모두 제거한다.
			 */
			void clearChildren() override;

			/**
			 * @brief child와 해당 cell mapping을 제거한다.
			 * @param child 제거할 child control.
			 * @return 제거되었으면 true.
			 */
			bool removeChild(D2DControlPtr child) override;

			/**
			 * @brief child의 grid cell 위치와 span을 설정한다.
			 * @param child 대상 child control.
			 * @param row row index.
			 * @param column column index.
			 * @param rowSpan 차지할 row 수.
			 * @param columnSpan 차지할 column 수.
			 */
			void setChildCell(D2DControlPtr child, size_t row, size_t column, size_t rowSpan = 1, size_t columnSpan = 1);

			/**
			 * @brief child를 추가하고 cell 위치를 설정한다.
			 * @param child 추가할 child control.
			 * @param row row index.
			 * @param column column index.
			 * @param rowSpan 차지할 row 수.
			 * @param columnSpan 차지할 column 수.
			 * @return 추가한 child control.
			 */
			D2DControlPtr place(D2DControlPtr child, size_t row, size_t column, size_t rowSpan = 1, size_t columnSpan = 1);

			/**
			 * @brief row/column 정의와 child desired size를 반영해 grid desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief row/column 정의에 따라 child를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DGridPanel();

		private:
			struct ChildCell
			{
				D2DControlPtr Child;
				size_t Row = 0;
				size_t Column = 0;
				size_t RowSpan = 1;
				size_t ColumnSpan = 1;
			};

			std::vector<float> resolveLengths(float available, bool rows, const D2DRenderContext& context) const;
			const ChildCell* findCell(D2DControlPtr child) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			std::vector<ChildCell> m_childCells;
		};

		/**
		 * @brief D2DDockPanel에서 child를 붙일 방향이다.
		 */
		enum class D2DDock
		{
			/// 왼쪽에 붙인다.
			Left,
			/// 위쪽에 붙인다.
			Top,
			/// 오른쪽에 붙인다.
			Right,
			/// 아래쪽에 붙인다.
			Bottom,
			/// 남은 영역을 채운다.
			Fill
		};

		/**
		 * @brief child를 dock 방향 순서대로 배치하는 panel이다.
		 */
		class RIGELUI_API D2DDockPanel : public D2DPanel
		{
		public:
			using Self = D2DDockPanel;
			using Pointer = D2DDockPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DDockPanel);
			~D2DDockPanel() override;

			/**
			 * @brief child의 dock 방향을 설정한다.
			 * @param child 대상 child control.
			 * @param dock dock 방향.
			 */
			void setChildDock(D2DControlPtr child, D2DDock dock);

			/**
			 * @brief child를 추가하고 dock 방향을 설정한다.
			 * @param child 추가할 child control.
			 * @param dock dock 방향.
			 * @return 추가한 child control.
			 */
			D2DControlPtr dock(D2DControlPtr child, D2DDock dock);

			/**
			 * @brief child의 dock 방향을 반환한다.
			 * @param child 대상 child control.
			 * @return 저장된 dock 방향. 없으면 Fill.
			 */
			D2DDock getChildDock(D2DControlPtr child) const;
			void clearChildren() override;
			bool removeChild(D2DControlPtr child) override;

			/**
			 * @brief dock 방향과 child desired size를 반영해 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief dock 방향 순서대로 child를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

		protected:
			D2DDockPanel();

		private:
			struct ChildDock
			{
				std::weak_ptr<D2DControl> Child;
				D2DDock Dock = D2DDock::Fill;
			};

			const ChildDock* findDock(D2DControlPtr child) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
			std::vector<ChildDock> m_childDocks;
		};

		class D2DScrollState;
		class D2DItemList;
		class D2DScrollViewerPM;

		/**
		 * @brief 단일 child를 scroll 가능한 viewport 안에 배치하는 decorator이다.
		 *
		 * child desired size가 viewport보다 클 때 자체 scroll offset과 scrollbar interaction을
		 * 관리한다.
		 */
		class RIGELUI_API D2DScrollViewer : public D2DDecorator
		{
		public:
			using Self = D2DScrollViewer;
			using Pointer = D2DScrollViewerPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DScrollViewer);

			/**
			 * @brief scroll 상태 리소스를 해제한다.
			 */
			~D2DScrollViewer() override;

			/**
			 * @brief scroll offset을 설정한다.
			 * @param x 가로 scroll offset.
			 * @param y 세로 scroll offset.
			 */
			void setScrollOffset(float x, float y);

			/**
			 * @brief 가로 scroll offset을 반환한다.
			 * @return 가로 scroll offset.
			 */
			float getScrollX() const;

			/**
			 * @brief 세로 scroll offset을 반환한다.
			 * @return 세로 scroll offset.
			 */
			float getScrollY() const;

			/**
			 * @brief viewport와 child desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief viewport와 child bounds를 배치한다.
			 * @param bounds arrange bounds.
			 */
			void arrange(const D2D1_RECT_F& bounds) override;

			/**
			 * @brief child와 scrollbar를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief scrollbar drag 또는 child mouse down을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief scrollbar drag 또는 child mouse move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief scrollbar drag 종료 또는 child mouse up을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;
			bool handleContextMenu(float x, float y) override;

			/**
			 * @brief wheel로 scroll offset을 조정한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;

			/**
			 * @brief scrollbar drag와 child pointer 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief key down을 child에 전달하거나 scroll key를 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key down을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief 문자 입력을 child에 전달한다.
			 * @param ch 입력 문자.
			 * @return child가 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief scrollbar 또는 child capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief scrollbar hover 위치에 맞는 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

		protected:
			D2DScrollViewer();

		private:
			bool hasVerticalScrollBar() const;
			bool hasHorizontalScrollBar() const;
			D2D1_RECT_F verticalTrackRect() const;
			D2D1_RECT_F horizontalTrackRect() const;
			D2D1_RECT_F verticalThumbRect() const;
			D2D1_RECT_F horizontalThumbRect() const;
			bool hitTestRect(const D2D1_RECT_F& rect, float x, float y) const;

		private:
			D2DScrollViewerPM* m_pm;
		};

	}
}
