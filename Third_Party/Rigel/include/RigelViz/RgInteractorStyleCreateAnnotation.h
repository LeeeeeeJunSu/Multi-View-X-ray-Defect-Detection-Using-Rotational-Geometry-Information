#pragma once
#include "RigelViz/RgInteractorStyleCreateGraphic.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicAnnotation);
		rgPointerDeclaration(InteractorStyleCreateAnnotation);

		/// @ingroup VizClass
		/// @brief `InteractorStyleCreateAnnotation` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleCreateAnnotation : public InteractorStyleCreateGraphic
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleCreateAnnotation;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleCreateAnnotation);

			/// @brief `InteractorStyleCreateAnnotation` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleCreateAnnotation();

			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyleCreateAnnotationPtr copy() const;
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;

			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;
			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDown(const MouseEventArgs& arg) override;
			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;
			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override;
			/// @brief `OnChar` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnChar(const KeyboardEventArgs& arg) override;
			/// @brief `OnKeyDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnKeyDown(const KeyboardEventArgs& arg) override;
			/// @brief `OnFocusLost` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnFocusLost() override;
			/// @brief `OnImeComposition` 작업을 수행합니다.
			/// @param composition `composition` 좌표 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnImeComposition(const String& composition) override;
			/// @brief `OnImeResult` 작업을 수행합니다.
			/// @param result `result` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnImeResult(const String& result) override;
			/// @brief `OnImeEndComposition` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnImeEndComposition() override;
			/// @brief `beginEditing` 작업을 수행합니다.
			/// @param annotation `annotation` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param editText `editText` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool beginEditing(GraphicAnnotationPtr annotation, bool editText = false);
			/// @brief 일반 GraphicObject의 attached annotation Title 또는 Description을 편집합니다.
			bool beginEditing(GraphicObjectPtr graphic, AnnotationCardRegion region);

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			InteractorStyleCreateAnnotation();
			GraphicAnnotationPtr currentAnnotation() const;
			GraphicObjectPtr currentCardGraphic() const;
			void cancelAnnotationInput(bool popCurrentInteractor);
			bool completeAnnotationInput();
			String getCurrentText(const GraphicObjectPtr& graphic) const;
			void setCurrentText(const GraphicObjectPtr& graphic, const String& text);
			void syncEditState();
			void resetCaret(bool toEnd);
			bool handleEditingKey(const GraphicObjectPtr& graphic, const KeyboardEventArgs& arg);

		private:
			bool m_inputtingTitle;
			bool m_inputtingText;
			bool m_editingExisting;
			String m_originalTitle;
			String m_originalText;
			bool m_originalExpanded;
			int m_caretPos;
			int m_selAnchor;
			RgPoint2f m_startPointInDevice;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStyleCreateAnnotation, rg::viz::InteractorStyleCreateGraphic, 0);
