#pragma once



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `KeyboardEventArgs` 클래스는 RigelViz 이벤트 처리에 필요한 입력 정보를 전달하는 클래스입니다.
		/// @details
		/// 마우스 또는 키보드 상태와 좌표 정보를 이벤트 핸들러에 전달하여 상호작용 처리를 단순화합니다.
		class RIGELVIZ_API KeyboardEventArgs
		{
		public:
			/// @brief `KeyboardEventArgs` 객체를 생성합니다.
			KeyboardEventArgs();

			/// @brief `KeyboardEventArgs` 객체를 생성합니다.
			/// @param nChar `nChar` 인자를 전달합니다.
			KeyboardEventArgs(uint nChar);

			/// @brief `KeyboardEventArgs` 객체를 생성합니다.
			/// @param hWnd `hWnd` 인자를 전달합니다.
			/// @param iWndMsg `iWndMsg` 인자를 전달합니다.
			/// @param wp `wp` 인자를 전달합니다.
			/// @param lp `lp` 인자를 전달합니다.
			KeyboardEventArgs(HWND hWnd, int iWndMsg, WPARAM wp, LPARAM lp);

			/// @brief `KeyboardEventArgs` 객체가 보유한 리소스를 정리합니다.
			~KeyboardEventArgs();

		public:
			/// @brief `X` 값을 저장합니다.
			float X;
			/// @brief `Y` 값을 저장합니다.
			float Y;
			/// @brief `nChar` 값을 저장합니다.
			uint nChar;
			/// @brief `CtrlKeyPressed` 값을 저장합니다.
			BOOL CtrlKeyPressed;
			/// @brief `ShiftKeyPressed` 값을 저장합니다.
			BOOL ShiftKeyPressed;
		};
	}
}
