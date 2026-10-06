#pragma once

#include "RgD2DCommand.h"
#include "RgD2DControl.h"

/**
 * @file RgD2DPopupService.h
 * @brief RigelUI popup, combo dropdown, context menu, tooltip 표시 서비스를 정의한다.
 */





namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DPopupHost);
		rgPointerDeclaration(D2DComboDropDownList);
		rgPointerDeclaration(D2DComboBox);

		/**
		 * @brief owner 영역 기준 popup 배치 방향이다.
		 */
		enum class D2DPopupPlacement
		{
			/// owner 아래쪽 왼쪽에 배치한다.
			BelowLeft,
			/// owner 위쪽 왼쪽에 배치한다.
			AboveLeft,
			/// owner 영역 또는 screen point의 중앙에 preferred size로 배치한다.
			Center
		};

		/**
		 * @brief popup content 종류이다.
		 */
		enum class D2DPopupKind
		{
			/// custom popup이다.
			Custom,
			/// combo dropdown popup이다.
			ComboDropDown,
			/// context menu popup이다.
			ContextMenu,
			/// tooltip popup이다.
			Tooltip
		};

		/**
		 * @brief popup anchor 좌표 종류이다.
		 */
		enum class D2DPopupAnchorKind
		{
			/// owner client rect를 anchor로 사용한다.
			OwnerClientRect,
			/// 화면 좌표 point를 anchor로 사용한다.
			ScreenPoint
		};

		/**
		 * @brief popup 종료 원인을 나타낸다.
		 */
		enum class D2DPopupCloseReason
		{
			/// 일반적인 popup 종료 요청이다.
			Normal,
			/// owner HWND가 파괴되는 중 발생한 종료이다.
			OwnerDestroy
		};

		/**
		 * @brief popup HWND 파괴 전 종료 문맥이다.
		 */
		struct D2DPopupClosingContext
		{
			D2DPopupCloseReason Reason = D2DPopupCloseReason::Normal;
		};

		/**
		 * @brief popup 표시 요청을 설명하는 descriptor이다.
		 */
		struct RIGELUI_API D2DPopupDescriptor
		{
			/// popup 종류이다.
			D2DPopupKind Kind = D2DPopupKind::Custom;
			/// anchor 좌표 종류이다.
			D2DPopupAnchorKind AnchorKind = D2DPopupAnchorKind::OwnerClientRect;
			/// popup owner control이다.
			D2DControlPtr OwnerControl;
			/// owner client 좌표계의 anchor rect이다.
			RgBox2f OwnerClientRect = rgBox2f(0.0f, 0.0f, 0.0f, 0.0f);
			/// 화면 좌표 anchor point이다.
			POINT ScreenPoint = { 0, 0 };
			/// popup에 표시할 content control이다.
			D2DControlPtr Content;
			/// owner rect 기준 배치 방향이다.
			D2DPopupPlacement Placement = D2DPopupPlacement::BelowLeft;
			/// popup target 식별자이다.
			UINT_PTR TargetId = 0;
			/// BaseTheme 값이 유효하면 true이다.
			bool HasBaseTheme = false;
			/// popup에 적용할 base theme이다.
			D2DTheme BaseTheme;
		};

		/**
		 * @brief popup host를 소유하고 owner HWND message에 맞춰 popup lifecycle을 관리한다.
		 *
		 * D2DPopupService는 dropdown/context menu/tooltip을 parent render target에 직접 그리지 않고
		 * 별도 D2DPopupHost HWND로 표시한다. owner 이동/resize, keyboard, focus message에 따라
		 * popup 위치 갱신과 닫기를 처리한다.
		 */
		class RIGELUI_API D2DPopupService
		{
		public:
			/**
			 * @brief popup service를 생성한다.
			 */
			D2DPopupService();

			/**
			 * @brief 열린 popup과 내부 상태를 해제한다.
			 */
			~D2DPopupService();

			/**
			 * @brief popup owner HWND를 설정한다.
			 * @param ownerHwnd popup owner HWND.
			 */
			void setOwnerHwnd(HWND ownerHwnd);

			/**
			 * @brief descriptor에 따라 popup을 표시한다.
			 * @param descriptor popup 표시 요청 descriptor.
			 * @return 표시 성공 시 true.
			 */
			bool showPopup(const D2DPopupDescriptor& descriptor);

			/**
			 * @brief owner client rect 기준 custom popup을 표시한다.
			 * @param ownerControl popup owner control.
			 * @param ownerClientRect owner client 좌표계 anchor rect.
			 * @param content 표시할 popup content.
			 * @param placement 배치 방향.
			 * @return 표시 성공 시 true.
			 */
			bool showPopup(D2DControlPtr ownerControl, const RgBox2f& ownerClientRect, D2DControlPtr content, D2DPopupPlacement placement = D2DPopupPlacement::BelowLeft);

			/**
			 * @brief base theme을 적용해 custom popup을 표시한다.
			 * @param ownerControl popup owner control.
			 * @param ownerClientRect owner client 좌표계 anchor rect.
			 * @param content 표시할 popup content.
			 * @param baseTheme popup base theme.
			 * @param placement 배치 방향.
			 * @return 표시 성공 시 true.
			 */
			bool showPopup(D2DControlPtr ownerControl, const RgBox2f& ownerClientRect, D2DControlPtr content, const D2DTheme& baseTheme, D2DPopupPlacement placement = D2DPopupPlacement::BelowLeft);

			/**
			 * @brief combo box dropdown popup을 표시한다.
			 * @param comboBox dropdown owner combo box.
			 * @return 표시 성공 시 true.
			 */
			bool showComboDropDown(D2DComboBoxPtr comboBox);

			/**
			 * @brief fallback base theme을 적용해 combo box dropdown popup을 표시한다.
			 * @param comboBox dropdown owner combo box.
			 * @param fallbackBaseTheme owner theme을 얻지 못할 때 사용할 theme.
			 * @return 표시 성공 시 true.
			 */
			bool showComboDropDown(D2DComboBoxPtr comboBox, const D2DTheme& fallbackBaseTheme);

			/**
			 * @brief context menu popup을 표시한다.
			 * @param ownerControl popup owner control.
			 * @param screenPosition menu를 표시할 화면 좌표.
			 * @param commands menu command 목록.
			 * @param invoked command 선택 시 호출할 callback.
			 * @return 표시 성공 시 true.
			 */
			bool showContextMenu(D2DControlPtr ownerControl, POINT screenPosition, const D2DCommandList& commands, std::function<void(UINT_PTR)> invoked);

			/**
			 * @brief base theme을 적용해 context menu popup을 표시한다.
			 * @param ownerControl popup owner control.
			 * @param screenPosition menu를 표시할 화면 좌표.
			 * @param commands menu command 목록.
			 * @param baseTheme popup base theme.
			 * @param invoked command 선택 시 호출할 callback.
			 * @return 표시 성공 시 true.
			 */
			bool showContextMenu(D2DControlPtr ownerControl, POINT screenPosition, const D2DCommandList& commands, const D2DTheme& baseTheme, std::function<void(UINT_PTR)> invoked);

			/**
			 * @brief 현재 열린 popup을 닫는다.
			 */
			void closePopup();

			/**
			 * @brief 지정한 사유로 현재 열린 popup을 닫는다.
			 * @param reason popup 닫기 사유.
			 */
			void closePopup(D2DPopupCloseReason reason);

			/**
			 * @brief 현재 popup 메시지 처리가 끝난 뒤 popup을 닫도록 요청한다.
			 */
			void requestCloseAfterMessage();

			/**
			 * @brief popup 표시 여부를 반환한다.
			 * @return 열려 있으면 true.
			 */
			bool isPopupOpen() const;

			/**
			 * @brief popup이 지정 owner control에 대해 열려 있는지 반환한다.
			 * @param ownerControl 확인할 owner control.
			 * @return 해당 owner popup이면 true.
			 */
			bool isPopupOpenFor(D2DControlPtr ownerControl) const;

			/**
			 * @brief popup이 지정 종류로 열려 있는지 반환한다.
			 * @param kind 확인할 popup kind.
			 * @return 해당 kind popup이면 true.
			 */
			bool isPopupOpenForKind(D2DPopupKind kind) const;

			/**
			 * @brief popup HWND를 반환한다.
			 * @return popup HWND. 열려 있지 않으면 nullptr.
			 */
			HWND getPopupHwnd() const;

			/**
			 * @brief 화면 좌표가 popup HWND 안에 있는지 검사한다.
			 * @param screenPoint 화면 좌표.
			 * @return popup 안이면 true.
			 */
			bool isPointInsidePopup(POINT screenPoint) const;

			/**
			 * @brief owner HWND message를 popup lifecycle 처리에 반영한다.
			 * @param hwnd owner HWND.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @return message를 popup service가 처리했으면 true.
			 */
			bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);

			/**
			 * @brief popup HWND를 파괴하기 직전 알림에 연결한다.
			 * @param handler popup 파괴 전 호출할 처리기.
			 * @return 알림 연결 객체.
			 */
			SigConnectionPtr connectPopupClosing(std::function<void()> handler);

			/**
			 * @brief popup HWND 파괴 직전 종료 문맥 알림에 연결한다.
			 * @param handler 종료 문맥을 받을 처리기.
			 * @return 알림 연결 객체.
			 */
			SigConnectionPtr connectPopupClosing(std::function<void(D2DPopupClosingContext)> handler);

			/**
			 * @brief popup이 닫힌 직후 발생한다.
			 */
			RgFastSignal<void()> PopupClosedEvent;

		private:
			bool isPopupOpenForDescriptor(const D2DPopupDescriptor& descriptor) const;
			RECT computePopupRect(const D2DPopupDescriptor& descriptor) const;
			void updatePopupPlacement();
			bool handleComboKeyDown(WPARAM key);
			bool showComboDropDownCore(D2DComboBoxPtr comboBox, const D2DTheme& fallbackBaseTheme, bool hasFallbackBaseTheme);
			bool showContextMenuCore(D2DControlPtr ownerControl, POINT screenPosition, const D2DCommandList& commands, const D2DTheme& baseTheme, bool hasBaseTheme, std::function<void(UINT_PTR)> invoked);
			void queueComboSelection(D2DComboBoxPtr comboBox, size_t index);
			bool applyPendingComboSelection(WPARAM comboPtr, LPARAM index);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
