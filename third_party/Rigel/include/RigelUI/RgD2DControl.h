#pragma once
#include "RigelUI/RgD2DRenderContext.h"


#include <d2d1.h>
#include <cstddef>
#include <cstdint>
#include <memory>

/**
 * @file RgD2DControl.h
 * @brief RigelUI control tree의 공통 base control과 기본 layout/input 상태를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		class D2DCommandList;
		rgPointerDeclaration(D2DControl);
		namespace detail { class D2DControlInternals; }

		/**
		 * @brief control의 기본 시각 상태이다.
		 */
		enum class D2DControlVisualState
		{
			/// 일반 상태이다.
			Normal,
			/// pointer hover 상태이다.
			Hovered,
			/// pointer 또는 keyboard press 상태이다.
			Pressed,
			/// disabled 상태이다.
			Disabled
		};

		/**
		 * @brief control hit 영역에서 요청할 cursor 종류이다.
		 */
		enum class D2DControlCursor
		{
			/// 기본 화살표 cursor이다.
			Arrow,
			/// text 입력 cursor이다.
			IBeam,
			/// 좌우 resize cursor이다.
			SizeWE,
			/// 상하 resize cursor이다.
			SizeNS,
			/// 모든 방향 이동 cursor이다.
			SizeAll,
			/// clickable hand cursor이다.
			Hand,
			/// crosshair cursor이다.
			Cross
		};

		/**
		 * @brief margin/padding처럼 네 방향 두께를 표현하는 값 객체이다.
		 */
		struct RIGELUI_API D2DThickness
		{
			/// 왼쪽 두께이다.
			float Left = 0.0f;
			/// 위쪽 두께이다.
			float Top = 0.0f;
			/// 오른쪽 두께이다.
			float Right = 0.0f;
			/// 아래쪽 두께이다.
			float Bottom = 0.0f;
		};

		/**
		 * @brief 부모 layout 영역 안에서 control의 가로 정렬 방식이다.
		 */
		enum class D2DHorizontalAlignment
		{
			/// 사용 가능한 너비를 채운다.
			Stretch,
			/// 왼쪽에 배치한다.
			Left,
			/// 가운데에 배치한다.
			Center,
			/// 오른쪽에 배치한다.
			Right
		};

		/**
		 * @brief 부모 layout 영역 안에서 control의 세로 정렬 방식이다.
		 */
		enum class D2DVerticalAlignment
		{
			/// 사용 가능한 높이를 채운다.
			Stretch,
			/// 위쪽에 배치한다.
			Top,
			/// 가운데에 배치한다.
			Center,
			/// 아래쪽에 배치한다.
			Bottom
		};

		/**
		 * @brief RigelUI visual tree의 모든 element가 상속하는 기본 control이다.
		 *
		 * D2DControl은 HWND를 직접 소유하지 않고 bounds, visibility, enabled/focus,
		 * layout invalidation, theme override, measure/arrange/draw, input handler 계약만
		 * 제공한다. 실제 Win32 message와 D2D resource 관리는 D2DHwndHost가 담당한다.
		 */
		class RIGELUI_API D2DControl : public Object
		{
		public:
			using Self = D2DControl;
			using Pointer = D2DControlPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DControl);
			virtual ~D2DControl();

			/**
			 * @brief arrange된 control bounds를 설정한다.
			 * @param bounds 부모 좌표계의 bounds.
			 */
			void setBounds(const RgBox2f& bounds);

			/**
			 * @brief 현재 control bounds를 반환한다.
			 * @return 부모 좌표계 bounds.
			 */
			RgBox2f getBounds() const;

			/**
			 * @brief control의 preferred size를 설정한다.
			 * @param width preferred width.
			 * @param height preferred height.
			 */
			void setPreferredSize(float width, float height);

			/**
			 * @brief preferred size를 반환한다.
			 * @return preferred size.
			 */
			RgSize2f getPreferredSize() const;

			/**
			 * @brief control의 최소 크기를 설정한다.
			 * @param width 최소 width.
			 * @param height 최소 height.
			 */
			void setMinSize(float width, float height);

			/**
			 * @brief 최소 크기를 반환한다.
			 * @return min size.
			 */
			RgSize2f getMinSize() const;

			/**
			 * @brief control의 최대 크기를 설정한다.
			 * @param width 최대 width.
			 * @param height 최대 height.
			 */
			void setMaxSize(float width, float height);

			/**
			 * @brief 최대 크기를 반환한다.
			 * @return max size.
			 */
			RgSize2f getMaxSize() const;

			/**
			 * @brief 부모 layout에서 사용할 margin을 설정한다.
			 * @param margin 네 방향 margin.
			 */
			void setMargin(const D2DThickness& margin);

			/**
			 * @brief 현재 margin을 반환한다.
			 * @return margin 참조.
			 */
			const D2DThickness& getMargin() const;

			/**
			 * @brief 가로 정렬 방식을 설정한다.
			 * @param alignment 새 가로 정렬 방식.
			 */
			void setHorizontalAlignment(D2DHorizontalAlignment alignment);

			/**
			 * @brief 가로 정렬 방식을 반환한다.
			 * @return 현재 가로 정렬 방식.
			 */
			D2DHorizontalAlignment getHorizontalAlignment() const;

			/**
			 * @brief 세로 정렬 방식을 설정한다.
			 * @param alignment 새 세로 정렬 방식.
			 */
			void setVerticalAlignment(D2DVerticalAlignment alignment);

			/**
			 * @brief 세로 정렬 방식을 반환한다.
			 * @return 현재 세로 정렬 방식.
			 */
			D2DVerticalAlignment getVerticalAlignment() const;

			/**
			 * @brief control 표시 여부를 설정한다.
			 * @param visible 표시 상태이면 true.
			 */
			void setVisible(bool visible);

			/**
			 * @brief control 표시 여부를 반환한다.
			 * @return 표시 상태이면 true.
			 */
			bool isVisible() const;

			/**
			 * @brief control 활성화 여부를 설정한다.
			 * @param enabled 활성 상태이면 true.
			 */
			void setEnabled(bool enabled);

			/**
			 * @brief control 활성화 여부를 반환한다.
			 * @return 활성 상태이면 true.
			 */
			bool isEnabled() const;

			/**
			 * @brief 지정 좌표가 control bounds 안에 있는지 검사한다.
			 * @param x 부모 좌표계 X.
			 * @param y 부모 좌표계 Y.
			 * @return bounds 안이면 true.
			 */
			bool hitTest(float x, float y) const;

			/**
			 * @brief keyboard tab focus 대상 여부를 설정한다.
			 * @param tabStop tab focus 대상이면 true.
			 */
			void setTabStop(bool tabStop);

			/**
			 * @brief keyboard tab focus 대상 여부를 반환한다.
			 * @return tab focus 대상이면 true.
			 */
			bool isTabStop() const;

			/**
			 * @brief focus 상태를 설정한다.
			 * @param focused focus 상태이면 true.
			 */
			virtual void setFocused(bool focused);

			/**
			 * @brief focus 상태를 반환한다.
			 * @return focus 상태이면 true.
			 */
			bool isFocused() const;

			/**
			 * @brief control visual state를 설정한다.
			 * @param state 새 visual state.
			 */
			void setVisualState(D2DControlVisualState state);

			/**
			 * @brief control visual state를 반환한다.
			 * @return 현재 visual state.
			 */
			D2DControlVisualState getVisualState() const;

			/**
			 * @brief visual redraw 필요 상태를 알린다.
			 */
			void invalidateVisual();

			/**
			 * @brief measure 재계산 필요 상태를 알린다.
			 */
			void invalidateMeasure();

			/**
			 * @brief arrange 재계산 필요 상태를 알린다.
			 */
			void invalidateArrange();

			/**
			 * @brief animation 상태를 지정 시간으로 진행한다.
			 * @param nowMs 현재 시간 millisecond.
			 * @return animation 진행으로 layout 또는 visual 상태가 바뀌었으면 true.
			 */
			virtual bool advanceAnimation(uint64_t) { return false; }

			/**
			 * @brief 진행 중인 animation 존재 여부를 반환한다.
			 * @return animation 진행 중이면 true.
			 */
			virtual bool hasActiveAnimation() const { return false; }

			/**
			 * @brief measure dirty 상태를 반환한다.
			 * @return measure가 dirty이면 true.
			 */
			bool isMeasureDirty() const;

			/**
			 * @brief arrange dirty 상태를 반환한다.
			 * @return arrange가 dirty이면 true.
			 */
			bool isArrangeDirty() const;

			/**
			 * @brief 자신과 하위 visual child의 layout invalidation 상태를 해제한다.
			 */
			void clearLayoutInvalidationRecursive();

			/**
			 * @brief pointer press 상태를 시작한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool beginPointerPress();

			/**
			 * @brief pointer press 상태를 종료한다.
			 * @param hovered 종료 시 hover 상태이면 true.
			 * @return 상태가 변경되었으면 true.
			 */
			bool endPointerPress(bool hovered);

			/**
			 * @brief pointer press 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerPress();

			/**
			 * @brief pointer hover 상태를 설정한다.
			 * @param hovered hover 상태이면 true.
			 * @return 상태가 변경되었으면 true.
			 */
			bool setPointerHovered(bool hovered);

			/**
			 * @brief pointer press 상태를 반환한다.
			 * @return press 상태이면 true.
			 */
			bool isPointerPressed() const;

			/**
			 * @brief layout measure를 수행하고 desired size cache를 갱신한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 부모가 제공한 사용 가능 크기.
			 * @return constraint와 margin을 반영한 desired size.
			 */
			RgSize2f measureLayout(const D2DRenderContext& context, const RgSize2f& availableSize) const;

			/**
			 * @brief 마지막 measured desired size를 반환한다.
			 * @return desired size.
			 */
			RgSize2f getDesiredSize() const;

			/**
			 * @brief desired size cache가 존재하는지 반환한다.
			 * @return cache가 있으면 true.
			 */
			bool hasDesiredSizeCache() const;

			/**
			 * @brief desired size cache가 지정 available size에 유효한지 반환한다.
			 * @param availableSize 비교할 available size.
			 * @return cache가 유효하면 true.
			 */
			bool isDesiredSizeCacheValidFor(const RgSize2f& availableSize) const;

			/**
			 * @brief control subtree에 적용할 theme override를 설정한다.
			 * @param theme override theme.
			 */
			void setThemeOverride(const D2DTheme& theme);

			/**
			 * @brief theme override를 제거한다.
			 */
			void clearThemeOverride();

			/**
			 * @brief theme override 존재 여부를 반환한다.
			 * @return override가 있으면 true.
			 */
			bool hasThemeOverride() const;

			/**
			 * @brief theme override 값을 반환한다.
			 * @return override theme.
			 */
			D2DTheme getThemeOverride() const;

			/**
			 * @brief parent theme과 override를 합쳐 이 control의 theme을 계산한다.
			 * @param parentTheme 부모에서 전달된 theme.
			 * @return 이 control에 적용할 theme.
			 */
			D2DTheme resolveTheme(const D2DTheme& parentTheme) const;

			/**
			 * @brief parent render context에서 이 control용 render context를 계산한다.
			 * @param parentContext 부모 render context.
			 * @return theme override가 반영된 render context.
			 */
			D2DRenderContext resolveRenderContext(const D2DRenderContext& parentContext) const;

			/**
			 * @brief 마지막 resolved theme cache 존재 여부를 반환한다.
			 * @return cache가 있으면 true.
			 */
			bool hasLastResolvedTheme() const;

			/**
			 * @brief 마지막 resolved theme을 반환한다.
			 * @return 마지막 resolved theme.
			 */
			D2DTheme getLastResolvedTheme() const;

			/**
			 * @brief 자신과 하위 visual child의 resolved theme cache를 무효화한다.
			 */
			void invalidateResolvedThemeCacheRecursive() const;

			/**
			 * @brief control content의 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 content 크기.
			 * @return desired size.
			 */
			virtual D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const;

			/**
			 * @brief control content를 지정 bounds에 배치한다.
			 * @param bounds 부모 좌표계의 arrange bounds.
			 */
			virtual void arrange(const D2D1_RECT_F& bounds);

			/**
			 * @brief control을 렌더링한다.
			 * @param context 렌더링 context.
			 */
			virtual void draw(const D2DRenderContext& context) const;

			/**
			 * @brief visual child 개수를 반환한다.
			 * @return visual child 개수.
			 */
			virtual size_t getVisualChildCount() const;

			/**
			 * @brief 지정 index의 visual child를 반환한다.
			 * @param index visual child index.
			 * @return child control. 범위를 벗어나면 nullptr.
			 */
			virtual D2DControlPtr getVisualChild(size_t index) const;

			/**
			 * @brief 지정 좌표의 cursor 종류를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 요청할 cursor 종류.
			 */
			virtual D2DControlCursor getCursor(float x, float y) const;

			/**
			 * @brief mouse capture 상태인지 반환한다.
			 * @return capture 중이면 true.
			 */
			virtual bool isMouseCaptureActive() const;

			/**
			 * @brief 지정 좌표에서 표시할 tooltip text를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return tooltip text. 없으면 빈 문자열.
			 */
			virtual String getTooltipText(float x, float y) const;

			/**
			 * @brief context menu request input을 처리한다.
			 * @param x routed RigelUI input의 root/client X 좌표이다.
			 * @param y routed RigelUI input의 root/client Y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			virtual bool handleContextMenu(float x, float y);

			/**
			 * @brief mouse down 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleMouseDown(float x, float y);
			virtual bool handleRightMouseDown(float x, float y);
			virtual bool handleMiddleMouseDown(float x, float y);

			/**
			 * @brief mouse double click 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleMouseDoubleClick(float x, float y);

			/**
			 * @brief mouse move 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleMouseMove(float x, float y);

			/**
			 * @brief mouse up 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleMouseUp(float x, float y);
			virtual bool handleRightMouseUp(float x, float y);
			virtual bool handleMiddleMouseUp(float x, float y);

			/**
			 * @brief mouse wheel 입력을 처리한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleMouseWheel(int wheelDelta, bool horizontal);
			virtual bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal);

			/**
			 * @brief pointer/capture/pressed 관련 임시 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			virtual bool cancelPointerState();

			/**
			 * @brief key down 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleKeyDown(WPARAM key);

			/**
			 * @brief shift 상태를 포함한 key down 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleKeyDown(WPARAM key, bool shiftPressed);

			/**
			 * @brief 문자 입력을 처리한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			virtual bool handleChar(wchar_t ch);
			virtual bool buildContextMenu(float x, float y, D2DCommandList& commands) const;

			/// focus 획득 시 발생하는 signal이다.
			RgFastSignal<void(D2DControl*)> FocusGainedEvent;
			/// focus 상실 시 발생하는 signal이다.
			RgFastSignal<void(D2DControl*)> FocusLostEvent;
			/// visual invalidation 발생 시 발생하는 signal이다.
			RgFastSignal<void(D2DControl*)> VisualInvalidatedEvent;
			/// measure invalidation 발생 시 발생하는 signal이다.
			RgFastSignal<void(D2DControl*)> MeasureInvalidatedEvent;
			/// arrange invalidation 발생 시 발생하는 signal이다.
			RgFastSignal<void(D2DControl*)> ArrangeInvalidatedEvent;

		protected:
			D2DControl();
			D2D1_SIZE_F applyLayoutConstraints(D2D1_SIZE_F contentSize) const;

			/**
			 * @brief hide/disable 취소 및 focus 정리 전환이 진행 중인지 반환한다.
			 * @return 비활성화 전환 callback 안이면 true.
			 */
			bool isDeactivationTransitionActive() const;

		private:
			class Impl;
			friend class detail::D2DControlInternals;
			D2D1_SIZE_F measureLayoutD2D(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const;
			bool isDesiredSizeCacheValidForD2D(D2D1_SIZE_F availableSize) const;
			D2D1_SIZE_F constrainContentSize(D2D1_SIZE_F contentSize) const;
			D2D1_RECT_F arrangeContentBounds(const D2D1_RECT_F& bounds) const;

		private:
			std::unique_ptr<Impl> m_impl;
		};
	}
}
