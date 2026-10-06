#pragma once
#include "RgInteractorStyle.h"





namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(ImageLayer);
		rgPointerDeclaration(InteractorStyleBrush);

		/// @ingroup VizClass
		/// @brief `InteractorStyleBrush` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleBrush : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleBrush;


			rgClassNameMacro(InteractorStyleBrush);

			rgNewMacro(InteractorStyleBrush);


			/// @brief `New` 작업을 수행합니다.
			/// @param layerName `layerName` 표시 레이어 객체를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static InteractorStyleBrushPtr New(const String& layerName);

		public:
			/// @brief `InteractorStyleBrush` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleBrush();


		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const InteractorStyle* val) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const InteractorStyleBrushPtr val) const;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			InteractorStylePtr copyBase() const override;


			/// @brief `setInteractor` 값을 설정합니다.
			/// @param interactor `interactor` 인자를 전달합니다.
			void setInteractor(Interactor* interactor) override;

		public:


			/// @brief `setOpacity` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setOpacity(float val);


			/// @brief `getOpacity` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getOpacity() const;


			/// @brief `setRadius` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setRadius(float val);


			/// @brief `getRadius` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getRadius() const;


			/// @brief `setColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setColor(rgba val);


			/// @brief `getColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getColor() const;


			/// @brief `getTargetLayer` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerPtr getTargetLayer() const;


			/// @brief `getLayerName` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getLayerName();


			/// @brief `showCursorGraphic` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showCursorGraphic(bool val);


			/// @brief `showCursorGraphic` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool showCursorGraphic() const;


			/// @brief `eraserMode` 대상 객체를 제거합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void eraserMode(bool val);


			/// @brief `eraserMode` 대상 객체를 제거합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool eraserMode() const;


			/// @brief `enableRButtonCancel` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableRButtonCancel(bool val);


			/// @brief `enableRButtonCancel` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableRButtonCancel() const;

		public:


			/// @brief `getUndoArea` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getUndoArea() const;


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


			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;

			/// @brief `OnActivated` 작업을 수행합니다.
			void OnActivated()  override;

			/// @brief `OnDeactivated` 작업을 수행합니다.
			void OnDeactivated()  override;


			/// @brief `cancelInteraction` 조건의 만족 여부를 반환합니다.
			/// @param popCurrentInteractor `popCurrentInteractor` 인자를 전달합니다.
			void cancelInteraction(bool popCurrentInteractor = true) override;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			InteractorStyleBrush();


			InteractorStyleBrush(const String& layerName);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::viz::InteractorStyleBrush, rg::viz::InteractorStyle, 0);
