#pragma once

#include "RigelUI/RgD2DControl.h"

/**
 * @file RgD2DRootView.h
 * @brief D2DControl tree의 root layout, draw, input routing 객체를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DRootView);

		/**
		 * @brief 하나의 D2DControl tree를 host bounds 안에서 배치하고 입력을 라우팅하는 root view이다.
		 *
		 * D2DRootView는 root control invalidation을 수신해 layout dirty를 관리하고,
		 * mouse capture와 root-level input dispatch를 담당한다.
		 */
		class RIGELUI_API D2DRootView : public Object
		{
		public:
			using Self = D2DRootView;
			using Pointer = D2DRootViewPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DRootView);

			/**
			 * @brief root control invalidation 연결을 해제한다.
			 */
			~D2DRootView() override;

			/**
			 * @brief root control을 설정한다.
			 * @param control root로 사용할 control.
			 */
			void setRootControl(D2DControlPtr control);

			/**
			 * @brief 현재 root control을 반환한다.
			 * @return root control. 없으면 nullptr.
			 */
			D2DControlPtr getRootControl() const;

			/**
			 * @brief root view bounds를 설정한다.
			 * @param bounds host 좌표계 bounds.
			 */
			void setBounds(const RgBox2f& bounds);

			/**
			 * @brief root view bounds를 반환한다.
			 * @return host 좌표계 bounds.
			 */
			RgBox2f getBounds() const;

			/**
			 * @brief root control tree를 measure/arrange한다.
			 * @param context 렌더링/측정 context.
			 */
			void layout(const D2DRenderContext& context);

			/**
			 * @brief root control tree를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const;

			/**
			 * @brief root control tree의 animation을 지정 시간으로 진행한다.
			 * @param nowMs 현재 시간 millisecond.
			 * @return animation 진행으로 상태가 바뀌었으면 true.
			 */
			bool advanceAnimations(uint64_t nowMs);

			/**
			 * @brief root control tree에 진행 중인 animation이 있는지 반환한다.
			 * @return 진행 중인 animation이 있으면 true.
			 */
			bool hasActiveAnimation() const;

			/**
			 * @brief 지정 좌표의 cursor를 root control tree에서 찾는다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const;

			/**
			 * @brief 지정 좌표의 tooltip text를 root control tree에서 찾는다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return tooltip text. 없으면 빈 문자열.
			 */
			String getTooltipText(float x, float y) const;

			/**
			 * @brief 지정 좌표의 tooltip text와 theme을 찾는다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @param context 현재 render context.
			 * @param text tooltip text를 받을 출력 값.
			 * @param theme tooltip control에 적용할 theme을 받을 출력 값.
			 * @return tooltip이 있으면 true.
			 */
			bool getTooltip(float x, float y, const D2DRenderContext& context, String& text, D2DTheme& theme) const;

			/**
			 * @brief root tree 내 mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool hasMouseCapture() const;

			/**
			 * @brief mouse down 입력을 root control tree에 라우팅한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y);
			bool handleRightMouseDown(float x, float y);
			bool handleMiddleMouseDown(float x, float y);

			/**
			 * @brief mouse double click 입력을 root control tree에 라우팅한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y);

			/**
			 * @brief mouse move 입력을 root control tree에 라우팅한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y);

			/**
			 * @brief mouse up 입력을 root control tree에 라우팅한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y);
			bool handleRightMouseUp(float x, float y);
			bool handleMiddleMouseUp(float x, float y);

			/**
			 * @brief context menu request를 root control tree에 라우팅한다.
			 * @param x root 좌표계의 X 좌표이다.
			 * @param y root 좌표계의 Y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleContextMenu(float x, float y);

			/**
			 * @brief mouse leave 상태를 root control tree에 전달한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool handleMouseLeave();

			/**
			 * @brief root tree mouse capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelMouseCapture();

			/**
			 * @brief wheel 입력을 root control tree에 라우팅한다.
			 * @param wheelDelta wheel delta.
			 * @param horizontal 수평 wheel이면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal);
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal);

			/**
			 * @brief key down 입력을 root control tree에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key);

			/**
			 * @brief shift 상태를 포함한 key down 입력을 root control tree에 라우팅한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed);

			/**
			 * @brief 문자 입력을 root control tree에 라우팅한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch);

			/**
			 * @brief 지정 좌표의 context menu command를 root control tree에서 구성한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @param commands command를 받을 목록.
			 * @return command가 있으면 true.
			 */
			bool buildContextMenu(float x, float y, D2DCommandList& commands) const;

			/**
			 * @brief root view invalidation을 발생시킨다.
			 */
			void invalidate();

			/**
			 * @brief 다음 layout()에서 measure/arrange를 다시 수행하도록 표시한다.
			 * @param forceInvalidate 이미 layout이 예약되어 있어도 invalidation을 다시 알리려면 true.
			 * @details control이 measure invalidation을 내지 않는 변경에도 배치를 다시
			 * 돌려야 할 때 host가 사용한다. 표시만 하며 layout을 즉시 수행하지 않는다.
			 */
			void invalidateLayout(bool forceInvalidate = false);

			/// root view redraw가 필요할 때 발생하는 signal이다.
			RgFastSignal<void()> InvalidatedEvent;

		protected:
			D2DRootView();

		private:
			void disconnectRootInvalidation();
			void connectRootInvalidation();

		private:
			struct alignas(void*) D2DRootViewInputPMStorage
			{
				unsigned char Bytes[2u * sizeof(void*)];
			};

			struct alignas(float) D2DRootViewLayoutPMStorage
			{
				unsigned char Bytes[((4u * sizeof(float) + sizeof(bool) + alignof(float) - 1u) / alignof(float)) * alignof(float)];
			};

			D2DControlPtr m_rootControl;
			SigConnectionPtr m_rootVisualInvalidatedConnection;
			SigConnectionPtr m_rootMeasureInvalidatedConnection;
			SigConnectionPtr m_rootArrangeInvalidatedConnection;
			D2DRootViewInputPMStorage m_inputPMStorage;
			D2DRootViewLayoutPMStorage m_layoutPMStorage;
		};
	}
}
