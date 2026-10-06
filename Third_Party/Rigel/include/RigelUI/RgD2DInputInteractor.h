#pragma once

#include "RigelUI/RgD2DRootView.h"


/**
 * @file RgD2DInputInteractor.h
 * @brief Win32 입력 message를 D2DRootView 입력 호출로 변환하는 interactor를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DInputInteractor);

		/**
		 * @brief Win32 message 처리 결과이다.
		 */
		enum class D2DMessageResult
		{
			/// 처리하지 않았다.
			Ignored,
			/// 처리했으며 caller가 더 이상 전달하지 않아도 된다.
			Handled,
			/// 처리했지만 기본 message 흐름에도 전달할 수 있다.
			HandledAndPassThrough
		};

		/**
		 * @brief HWND 입력 message를 root view의 mouse/key/char 입력으로 변환한다.
		 *
		 * D2DInputInteractor는 mouse capture 보유 상태와 cursor 갱신을 관리하고,
		 * D2DRootView는 실제 control tree routing을 담당한다.
		 */
		class RIGELUI_API D2DInputInteractor : public Object
		{
		public:
			using Self = D2DInputInteractor;
			using Pointer = D2DInputInteractorPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DInputInteractor);

			/**
			 * @brief Win32 message를 D2DRootView 입력으로 변환해 처리한다.
			 * @param rootView 입력을 전달할 root view.
			 * @param hwnd message를 받은 HWND.
			 * @param message Win32 message id.
			 * @param wParam message wParam.
			 * @param lParam message lParam.
			 * @param result 처리 결과를 받을 값.
			 * @return message 처리 상태.
			 */
			D2DMessageResult processMessage(D2DRootView& rootView, HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

			/**
			 * @brief 지정 HWND에 mouse capture를 요청한다.
			 * @param hwnd capture를 받을 HWND.
			 * @return capture 획득에 성공하면 true.
			 */
			bool requestMouseCapture(HWND hwnd);

			/**
			 * @brief mouse capture 보유 여부를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool hasMouseCapture() const;

			/**
			 * @brief 지정 HWND의 mouse capture를 해제한다.
			 * @param hwnd capture를 해제할 HWND.
			 */
			void releaseMouseCapture(HWND hwnd);

		protected:
			D2DInputInteractor();

		private:
			friend class D2DHwndHost;

			struct alignas(bool) D2DInputInteractorPMStorage
			{
				unsigned char Bytes[2u * sizeof(bool)];
			};

			D2DMessageResult processMessageAtScale(
				D2DRootView& rootView,
				HWND hwnd,
				UINT message,
				WPARAM wParam,
				LPARAM lParam,
				LRESULT& result,
				float dpiScaleX,
				float dpiScaleY);
			D2DControlCursor cursorAtClientPoint(const D2DRootView& rootView, HWND hwnd, float dpiScaleX, float dpiScaleY) const;
			void setCursor(D2DControlCursor cursor) const;

		private:
			D2DInputInteractorPMStorage m_pmStorage;
		};
	}
}
