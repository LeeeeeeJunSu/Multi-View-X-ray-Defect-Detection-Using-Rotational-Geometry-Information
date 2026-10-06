#pragma once
#include "RgMouseEventArgs.h"
#include "RgKeyboardEventArgs.h"
#include "RigelCore/RgSignal.hpp"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(Interactor);
		rgPointerDeclaration(InteractorStyle);
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;

		/// @ingroup VizClass
		/// @brief `Interactor` 클래스는 사용자 입력 이벤트와 표시 객체 사이의 상호작용을 중계하는 클래스입니다.
		/// @details
		/// 마우스와 키보드 이벤트를 현재 interactor style에 전달하고, 화면 갱신과 선택 상태 변경을 조율합니다.
		class RIGELVIZ_API Interactor : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = Interactor;
			rgNewMacro(Self);
			rgClassNameMacro(Interactor);

			/// @brief `ItemInsertedEvent` 값을 저장합니다.
			RgSignal<void(InteractorStyle*)>	ItemInsertedEvent;
			/// @brief `RemovingItemEvent` 값을 저장합니다.
			RgSignal<void(InteractorStyle*)>	RemovingItemEvent;
			/// @brief `ClearingItemsEvent` 값을 저장합니다.
			RgSignal<void()>	ClearingItemsEvent;

		public:
			/// @brief `Interactor` 객체를 생성합니다.
			Interactor();

			/// @brief `Interactor` 객체가 보유한 리소스를 정리합니다.
			virtual ~Interactor();


			/// @brief `setImageDisplay` 값을 설정합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			void setImageDisplay(ImageDisplay* renderer);


			/// @brief `getImageDisplay` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageDisplay* getImageDisplay() const;

		public:


			/// @brief `LButtonDownEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* LButtonDownEvent(const MouseEventArgs& arg);


			/// @brief `LButtonUpEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* LButtonUpEvent(const MouseEventArgs& arg);


			/// @brief `LButtonDblClkEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* LButtonDblClkEvent(const MouseEventArgs& arg);


			/// @brief `MButtonDownEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* MButtonDownEvent(const MouseEventArgs& arg);


			/// @brief `MButtonUpEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* MButtonUpEvent(const MouseEventArgs& arg);


			/// @brief `MButtonDblClkEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* MButtonDblClkEvent(const MouseEventArgs& arg);


			/// @brief `RButtonDownEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* RButtonDownEvent(const MouseEventArgs& arg);


			/// @brief `RButtonUpEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* RButtonUpEvent(const MouseEventArgs& arg);


			/// @brief `RButtonDblClkEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* RButtonDblClkEvent(const MouseEventArgs& arg);


			/// @brief `MouseMoveEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* MouseMoveEvent(const MouseEventArgs& arg);


			/// @brief `MouseWheelEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* MouseWheelEvent(const MouseEventArgs& arg);


			/// @brief `KeyboardCharEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* KeyboardCharEvent(const KeyboardEventArgs& arg);


			/// @brief `KeyDownEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* KeyDownEvent(const KeyboardEventArgs& arg);


			/// @brief `KeyUpEvent` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* KeyUpEvent(const KeyboardEventArgs& arg);

			/// @brief `FocusLostEvent` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* FocusLostEvent();

			/// @brief `ImeCompositionEvent` 작업을 수행합니다.
			/// @param composition `composition` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* ImeCompositionEvent(const String& composition);
			/// @brief `ImeResultEvent` 작업을 수행합니다.
			/// @param result `result` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* ImeResultEvent(const String& result);
			/// @brief `ImeEndCompositionEvent` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* ImeEndCompositionEvent();

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const Interactor* rhs) const;


			/// @brief `operator==` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator==(const Interactor& rhs) const;


			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			Interactor& operator=(const Interactor& rhs);

		public:


			/// @brief `pushInteractorStyle` 작업을 수행합니다.
			/// @param style `style` 인자를 전달합니다.
			void pushInteractorStyle(InteractorStylePtr style);


			/// @brief `popInteractorStyle` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr popInteractorStyle();


			/// @brief `topInteractorStyle` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr topInteractorStyle() const;


			/// @brief `numOfInteractorStyles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfInteractorStyles() const;
			/// @brief `clearInteractorStyles` 상태나 collection을 초기화합니다.
			void clearInteractorStyles();


			/// @brief `exists` 작업을 수행합니다.
			/// @param style `style` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool exists(InteractorStylePtr style) const;


			/// @brief `exists` 작업을 수행합니다.
			/// @param className `className` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool exists(const String& className) const;


			/// @brief `getInteractorStyle` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const InteractorStylePtr getInteractorStyle(int idx) const;

		public:


			/// @brief `setActiveInteractorStyle` 값을 설정합니다.
			/// @param style `style` 인자를 전달합니다.
			void setActiveInteractorStyle(InteractorStyle* style);


			/// @brief `getActiveInteractorStyle` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyle* getActiveInteractorStyle() const;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			friend class ClearViz;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::viz::Interactor, rg::Object, 0);
