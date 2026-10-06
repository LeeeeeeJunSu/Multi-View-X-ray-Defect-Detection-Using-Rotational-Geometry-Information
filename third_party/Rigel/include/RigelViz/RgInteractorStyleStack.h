#pragma once
#include "RgInteractorStyle.h"



namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(InteractorStyleStack);

		/// @ingroup VizClass
		/// @brief `InteractorStyleStack` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleStack : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleStack;
			rgNewMacro(InteractorStyleStack);
			rgClassNameMacro(InteractorStyleStack);

		public:
			/// @brief `InteractorStyleStack` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleStack();

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const InteractorStyle* rhs) const override;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyleStackPtr copy() const;


		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnLeftButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDblClk(const MouseEventArgs& arg) override;


			/// @brief `OnMiddleButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMiddleButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnMiddleButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMiddleButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnMiddleButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMiddleButtonDblClk(const MouseEventArgs& arg) override;


			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnRightButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnRightButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDblClk(const MouseEventArgs& arg) override;


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;


			/// @brief `OnChar` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnChar(const KeyboardEventArgs& arg) override;


			/// @brief `cancelInteraction` 조건의 만족 여부를 반환합니다.
			/// @param popCurrentInteractor `popCurrentInteractor` 인자를 전달합니다.
			void cancelInteraction(bool popCurrentInteractor = true) override;


		public:


			/// @brief `push` 작업을 수행합니다.
			/// @param style `style` 인자를 전달합니다.
			void push(InteractorStylePtr style);


			/// @brief `pop` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr pop();


			/// @brief `top` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr top() const;


			/// @brief `size` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t size() const;
			/// @brief `clear` 상태나 collection을 초기화합니다.
			void clear();


		private:
			InteractorStyleStack();

		private:
			std::deque<InteractorStylePtr> m_styles;
		};
	}
}
