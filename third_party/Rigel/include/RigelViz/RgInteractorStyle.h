#pragma once
#include "RgMouseEventArgs.h"
#include "RgKeyboardEventArgs.h"
#include "RigelCore/RgSignal.hpp"



namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(InteractorStyle);
		/// @ingroup VizClass
		/// @brief `Interactor` 클래스의 전방 선언입니다.
		class Interactor;
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;

		/// @ingroup VizClass
		/// @brief `InteractorStyle` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyle : public Object
		{
		public:
			/// @brief `InteractorStyle` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyle() = default;


			rgClassNameMacro(InteractorStyle);

		public:


			/// @brief `setInteractor` 값을 설정합니다.
			/// @param interactor `interactor` 인자를 전달합니다.
			virtual void setInteractor(Interactor* interactor);


			/// @brief `getInteractor` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			Interactor* getInteractor() const;


			/// @brief `getImageDisplay` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageDisplay *getImageDisplay() const;


			/// @brief `activated` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool activated() const;


			/// @brief `activate` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void activate(bool val);


			/// @brief `claimsActivation` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool claimsActivation() const { return true; }

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool equals(const InteractorStyle* val) const;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual InteractorStylePtr copyBase() const = 0;

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnLeftButtonDown(const MouseEventArgs& arg) { return false; }


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnLeftButtonUp(const MouseEventArgs& arg) { return false; }


			/// @brief `OnLeftButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnLeftButtonDblClk(const MouseEventArgs& arg) { return false; }


			/// @brief `OnMiddleButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMiddleButtonDown(const MouseEventArgs& arg) { return false; }


			/// @brief `OnMiddleButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMiddleButtonUp(const MouseEventArgs& arg) { return false; }


			/// @brief `OnMiddleButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMiddleButtonDblClk(const MouseEventArgs& arg) { return false; }


			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnRightButtonDown(const MouseEventArgs& arg) { return false; }


			/// @brief `OnRightButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnRightButtonUp(const MouseEventArgs& arg) { return false; }


			/// @brief `OnRightButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnRightButtonDblClk(const MouseEventArgs& arg) { return false; }


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMouseMove(const MouseEventArgs& arg) { return false; }


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnMouseWheel(const MouseEventArgs& arg) { return false; }


			/// @brief `OnChar` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnChar(const KeyboardEventArgs& arg) { return false; }


			/// @brief `OnKeyDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnKeyDown(const KeyboardEventArgs& arg) { return false; }


			/// @brief `OnKeyUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnKeyUp(const KeyboardEventArgs& arg) { return false; }

			/// @brief `OnFocusLost` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnFocusLost() { return false; }

			/// @brief `OnImeComposition` 작업을 수행합니다.
			/// @param composition `composition` 좌표 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnImeComposition(const String& composition) { return false; }

			/// @brief `OnImeResult` 작업을 수행합니다.
			/// @param result `result` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnImeResult(const String& result) { return false; }

			/// @brief `OnImeEndComposition` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool OnImeEndComposition() { return false; }


			/// @brief `cancelInteraction` 조건의 만족 여부를 반환합니다.
			/// @param popCurrentInteractor `popCurrentInteractor` 인자를 전달합니다.
			virtual void cancelInteraction(bool popCurrentInteractor = true) {};


		protected:
			virtual void OnActivated() { }
			virtual void OnDeactivated() { }

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		protected:
			InteractorStyle();

		private:
			Interactor* m_interactor;
			bool m_activated;
		};
	}
}



rgRegisterSerializableClass(rg::viz::InteractorStyle, rg::Object, 0);
