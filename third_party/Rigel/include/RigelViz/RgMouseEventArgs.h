#pragma once

namespace rg
{
	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `MouseButtons` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class MouseButtons {
			None = 0, ///< None 옵션을 의미합니다.
			Left = 1048576, ///< Left 옵션을 의미합니다.
			Right = 2097152, ///< Right 옵션을 의미합니다.
			Middle = 4194304, ///< Middle 옵션을 의미합니다.
		};


		/// @ingroup VizClass
		/// @brief `MouseEventArgs` 클래스는 RigelViz 이벤트 처리에 필요한 입력 정보를 전달하는 클래스입니다.
		/// @details
		/// 마우스 또는 키보드 상태와 좌표 정보를 이벤트 핸들러에 전달하여 상호작용 처리를 단순화합니다.
		class RIGELVIZ_API MouseEventArgs
		{
		public:
			/// @brief `MouseEventArgs` 객체를 생성합니다.
			MouseEventArgs();

			/// @brief `MouseEventArgs` 객체를 생성합니다.
			/// @param xx `xx` 인자를 전달합니다.
			/// @param yy `yy` 인자를 전달합니다.
			/// @param delta `delta` 인자를 전달합니다.
			/// @param ctrlKey `ctrlKey` 인자를 전달합니다.
			/// @param shiftKey `shiftKey` 인자를 전달합니다.
			MouseEventArgs(int xx, int yy, int delta, bool ctrlKey = false, bool shiftKey = false);

			/// @brief `MouseEventArgs` 객체를 생성합니다.
			/// @param xx `xx` 인자를 전달합니다.
			/// @param yy `yy` 인자를 전달합니다.
			/// @param delta `delta` 인자를 전달합니다.
			/// @param ctrlKey `ctrlKey` 인자를 전달합니다.
			/// @param shiftKey `shiftKey` 인자를 전달합니다.
			MouseEventArgs(float xx, float yy, float delta, bool ctrlKey = false, bool shiftKey = false);

			/// @brief `MouseEventArgs` 객체를 생성합니다.
			/// @param hWnd `hWnd` 인자를 전달합니다.
			/// @param iWndMsg `iWndMsg` 인자를 전달합니다.
			/// @param wp `wp` 인자를 전달합니다.
			/// @param lp `lp` 인자를 전달합니다.
			MouseEventArgs(HWND hWnd, int iWndMsg, WPARAM wp, LPARAM lp);

			/// @brief `MouseEventArgs` 객체가 보유한 리소스를 정리합니다.
			~MouseEventArgs();

		public:
			/// @brief `X` 값을 저장합니다.
			float X;
			/// @brief `Y` 값을 저장합니다.
			float Y;
			/// @brief `Delta` 값을 저장합니다.
			float Delta;
			/// @brief `CtrlKeyPressed` 값을 저장합니다.
			BOOL CtrlKeyPressed;
			/// @brief `ShiftKeyPressed` 값을 저장합니다.
			BOOL ShiftKeyPressed;
		};


	}
}
