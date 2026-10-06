#pragma once
#include "RgInteractorStyleCreateGraphic.h"




namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicText);
		rgPointerDeclaration(InteractorStyleCreateText);
		rgPointerDeclaration(InteractiveTextSource);

		/// @ingroup VizClass
		/// @brief `InteractiveTextSource` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class InteractiveTextSource
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractiveTextSource;
			rgClassNameMacro(InteractiveTextSource);

		public:
			/// @brief `InteractiveTextSource` 객체를 생성합니다.
			InteractiveTextSource() {}
			/// @brief `InteractiveTextSource` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractiveTextSource() {}


			/// @brief `getText` 값을 반환합니다.
			/// @param text `text` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool getText(GraphicTextPtr text) const = 0;
		};



		/// @ingroup VizClass
		/// @brief `InteractorStyleCreateText` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleCreateText : public InteractorStyleCreateGraphic
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleCreateText;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleCreateText);


		public:
			/// @brief `InteractorStyleCreateText` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleCreateText();

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyleCreateTextPtr copy() const;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;


			/// @brief `registerSource` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void registerSource(InteractiveTextSourcePtr val);

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		protected:
			InteractorStyleCreateText();

		private:
			InteractiveTextSourcePtr m_source;
		};
	}
}


rgRegisterSerializableClass(rg::viz::InteractorStyleCreateText, rg::viz::InteractorStyleCreateGraphic, 0);
