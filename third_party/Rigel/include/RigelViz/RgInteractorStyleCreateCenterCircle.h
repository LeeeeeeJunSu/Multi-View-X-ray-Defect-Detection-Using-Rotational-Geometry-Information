#pragma once
#include "RigelViz/RgInteractorStyleCreateGraphic.h"




namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicCircle);
		rgPointerDeclaration(InteractorStyleCreateCenterCircle);

		/// @ingroup VizClass
		/// @brief `InteractorStyleCreateCenterCircle` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleCreateCenterCircle : public InteractorStyleCreateGraphic
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleCreateCenterCircle;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleCreateCenterCircle);

		public:
			/// @brief `InteractorStyleCreateCenterCircle` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleCreateCenterCircle();

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStyleCreateCenterCirclePtr copy() const;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			InteractorStyleCreateCenterCircle();

		};
	}
}


rgRegisterSerializableClass(rg::viz::InteractorStyleCreateCenterCircle, rg::viz::InteractorStyleCreateGraphic, 0);
