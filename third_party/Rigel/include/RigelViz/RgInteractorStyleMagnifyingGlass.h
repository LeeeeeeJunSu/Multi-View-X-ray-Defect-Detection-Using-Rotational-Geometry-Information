#pragma once
#include "RgInteractorStyle.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicMagnifyingGlass);
		rgPointerDeclaration(InteractorStyleMagnifyingGlass);

		/// @ingroup VizClass
		/// @brief `InteractorStyleMagnifyingGlass` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleMagnifyingGlass : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleMagnifyingGlass;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleMagnifyingGlass);

		public:
			/// @brief `InteractorStyleMagnifyingGlass` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleMagnifyingGlass();

			/// @brief `getMagnifyingGlass` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicMagnifyingGlassPtr getMagnifyingGlass() const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;

			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;

			/// @brief `setInteractor` 값을 설정합니다.
			/// @param interactor `interactor` 인자를 전달합니다.
			void setInteractor(Interactor* interactor) override;

		protected:
			void OnActivated() override;

			void OnDeactivated() override;

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			InteractorStyleMagnifyingGlass();

		private:
			GraphicMagnifyingGlassPtr m_magnifier;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStyleMagnifyingGlass, rg::viz::InteractorStyle, 0);
