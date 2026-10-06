#pragma once
#include "RgGraphicObject.h"
#include "RgInteractorStyle.h"




namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `CreateSnapOptions` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		struct CreateSnapOptions
		{
			/// @brief `Enabled` 값을 저장합니다.
			bool Enabled = false;
			/// @brief `EnableGridSnap` 값을 저장합니다.
			bool EnableGridSnap = true;
			/// @brief `EnableHandleSnap` 값을 저장합니다.
			bool EnableHandleSnap = true;
			/// @brief `EnableCloseSnap` 값을 저장합니다.
			bool EnableCloseSnap = false;
			/// @brief `EnableConstraint` 값을 저장합니다.
			bool EnableConstraint = true;
			/// @brief `GridSpacing` 값을 저장합니다.
			float GridSpacing = 1.0f;
			/// @brief `HandleToleranceInDevice` 값을 저장합니다.
			float HandleToleranceInDevice = 8.0f;
			/// @brief `CloseToleranceInDevice` 값을 저장합니다.
			float CloseToleranceInDevice = 10.0f;
			/// @brief `AngleStepDeg` 값을 저장합니다.
			float AngleStepDeg = 45.0f;
		};

		rgPointerDeclaration(InteractorStyleCreateGraphic);

		/// @ingroup VizClass
		/// @brief `InteractorStyleCreateGraphic` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleCreateGraphic : public InteractorStyle
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleCreateGraphic;
			rgClassNameMacro(InteractorStyleCreateGraphic);


		protected:
			InteractorStyleCreateGraphic();

			virtual ~InteractorStyleCreateGraphic();

		public:


			/// @brief `getGroupName` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getGroupName() const;


			/// @brief `setGroupName` 값을 설정합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void setGroupName(const String& groupName);


			/// @brief `getPrototype` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const GraphicObjectPtr getPrototype() const;


			/// @brief `getPrototype` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getPrototype();

			/// @brief `getPrototypeT` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			template <typename T>


			const typename T::Pointer getPrototypeT() const{return std::dynamic_pointer_cast<T>(getPrototype());	}

			/// @brief `getPrototypeT` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			template <typename T>


			typename T::Pointer getPrototypeT() { return std::dynamic_pointer_cast<T>(getPrototype()); }


			/// @brief `interacting` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool interacting() const { return m_interacting; };


			/// @brief `getInteractingGraphic` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getInteractingGraphic() const;

		public:


			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const InteractorStyle* val) const override;

		protected:


			void copyBaseOf(const InteractorStyleCreateGraphic* val);


			void cancelInteraction(bool popCurrentInteractor = true) override;


			void completeCreation(GraphicObjectPtr val);

			RgPoint2f toLocalPoint(const MouseEventArgs& arg) const;

			RgPoint2f applyCreateSnap(
				const MouseEventArgs& arg,
				const RgPoint2f& inputPoint,
				const String& selectedSpaceName,
				const RgPoint2f* anchorPoint = nullptr,
				bool applyAngleConstraint = false,
				bool applySquareConstraint = false,
				const RgPoint2f* closePoint = nullptr,
				bool* snapped = nullptr,
				SnapIndicatorType* snapType = nullptr) const;

			CreateSnapOptions& snapOptions() { return m_snapOptions; }
			const CreateSnapOptions& snapOptions() const { return m_snapOptions; }

		public:
			/// @brief `GraphicCreatedEvent` 값을 저장합니다.
			RgSignal<void(GraphicObjectPtr&)> GraphicCreatedEvent;
			/// @brief `GraphicCreationCancelledEvent` 값을 저장합니다.
			RgSignal<void()> GraphicCreationCancelledEvent;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


		protected:
			GraphicObjectPtr m_prototypeObject;
			String m_groupName;
			bool m_interacting;
			ImageDisplay* m_display;
			RgMatrix3x3f m_deviceToLocal;
			GraphicObjectPtr m_currentGraphic;
			CreateSnapOptions m_snapOptions;
		};
	}
}



rgRegisterSerializableClass(rg::viz::InteractorStyleCreateGraphic, rg::viz::InteractorStyle, 0);
