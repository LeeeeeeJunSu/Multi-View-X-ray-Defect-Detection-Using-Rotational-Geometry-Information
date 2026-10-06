#pragma once

/**
 * @file RgD2DForm.h
 * @brief 여러 D2D 컨트롤의 포커스와 기본 입력 전달을 묶어 관리하는 폼 객체를 정의한다.
 */

#include "RigelUI/RgD2DFocusManager.h"

#include <vector>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DForm);

		/**
		 * @brief 독립적인 컨트롤 묶음의 포커스 이동과 입력 전달을 관리하는 폼 객체이다.
		 *
		 * D2DForm은 렌더링 컨트롤은 아니지만 하나의 입력 영역 안에 포함된 컨트롤 목록과
		 * D2DFocusManager를 함께 보관한다. 키보드 Tab 이동, Shift-Tab 역방향 이동,
		 * 마우스 클릭에 따른 포커스 갱신처럼 윈도우나 루트 뷰가 공통으로 사용할 수 있는
		 * 폼 단위 입력 처리를 제공한다.
		 */
		class RIGELUI_API D2DForm : public Object
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DForm;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DFormPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DForm);

			/**
			 * @brief 등록된 모든 컨트롤을 제거한다.
			 */
			void clearControls();
			/**
			 * @brief 폼이 관리할 컨트롤을 추가한다.
			 * @param control 추가할 컨트롤이다.
			 */
			void addControl(D2DControlPtr control);
			/**
			 * @brief 등록된 컨트롤 수를 반환한다.
			 * @return 컨트롤 수이다.
			 */
			size_t numberOfControls() const;
			/**
			 * @brief 지정한 인덱스의 컨트롤을 반환한다.
			 * @param index 조회할 컨트롤 인덱스이다.
			 * @return 컨트롤 포인터이다.
			 */
			D2DControlPtr getControl(size_t index) const;

			/**
			 * @brief 폼의 포커스 매니저를 반환한다.
			 * @return 포커스 매니저 포인터이다.
			 */
			D2DFocusManagerPtr getFocusManager() const;
			/**
			 * @brief 키 누름 입력을 폼 단위로 처리한다.
			 * @param key 가상 키 코드이다.
			 * @param shiftPressed Shift 키가 눌린 상태이면 true이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed);
			/**
			 * @brief 마우스 누름 입력을 폼 단위로 처리한다.
			 * @param x 폼 좌표계의 x 좌표이다.
			 * @param y 폼 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDown(float x, float y);

		protected:
			D2DForm();

		private:
			std::vector<D2DControlPtr> m_controls;
			D2DFocusManagerPtr m_focusManager;
		};
	}
}
