#pragma once
#include "RgGraphicContainer.h"
#include "RgInteractorStyle.h"
#include "RgPickResult.h"
#include <Windows.h>


namespace rg
{
	namespace internals
	{
		/// @ingroup VizClass
		/// @brief `GroupSelectionHelper` 클래스의 전방 선언입니다.
		class GroupSelectionHelper;
		/// @ingroup VizClass
		/// @brief `AnnotationMovingHelper` 클래스의 전방 선언입니다.
		class AnnotationMovingHelper;
		/// @ingroup VizClass
		/// @brief `MovingHelper` 클래스의 전방 선언입니다.
		class MovingHelper;
		/// @ingroup VizClass
		/// @brief `ResizingHelper` 클래스의 전방 선언입니다.
		class ResizingHelper;
		rgPointerDeclaration(ResizeGraphicCommand);
	}


	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `ManipulatorSnapOptions` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		struct ManipulatorSnapOptions
		{
			/// @brief `Enabled` 값을 저장합니다.
			bool Enabled = false;
			/// @brief `EnableGridSnap` 값을 저장합니다.
			bool EnableGridSnap = true;
			/// @brief `EnableHandleSnap` 값을 저장합니다.
			bool EnableHandleSnap = true;
			/// @brief `EnableConstraint` 값을 저장합니다.
			bool EnableConstraint = true;
			/// @brief `GridSpacing` 값을 저장합니다.
			float GridSpacing = 4.0f;
			/// @brief `HandleToleranceInDevice` 값을 저장합니다.
			float HandleToleranceInDevice = 8.0f;
		};

		rgPointerDeclaration(Picker);
		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(InteractorStyleManipulator);
		rgPointerDeclaration(GraphicAnnotation);
			rgPointerDeclaration(TransformAlignedGraphics);


		/// @ingroup VizEnum
		/// @brief `RgManipulatingConstant` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum RgManipulatingConstant
		{
			RgManiMoving, ///< RgManiMoving 옵션을 의미합니다.
			RgManiAnnMoving, ///< RgManiAnnMoving 옵션을 의미합니다.
			RgManiAnnotationLabelMoving, ///< RgManiAnnotationLabelMoving 옵션을 의미합니다.
			RgManiResizing, ///< RgManiResizing 옵션을 의미합니다.
			RgManiAreaSelection, ///< RgManiAreaSelection 옵션을 의미합니다.
			RgManiIdle ///< RgManiIdle 옵션을 의미합니다.
		};

		/// @ingroup VizClass
		/// @brief `InteractorStyleManipulator` 클래스는 마우스와 키보드 입력에 대한 표시 화면의 상호작용 방식을 정의하는 클래스입니다.
		/// @details
		/// 선택, 생성, 이동, 확대, 픽셀 조회 같은 사용자 조작을 display와 graphic object에 전달하는 정책을 캡슐화합니다.
		class RIGELVIZ_API InteractorStyleManipulator : public InteractorStyle
		{
		public:
			/// @brief `GraphicUnselectedEvent` 값을 저장합니다.
			RgFastSignal<void(GraphicCollection*)>	GraphicUnselectedEvent;
			/// @brief `GraphicSelectedEvent` 값을 저장합니다.
			RgFastSignal<void(GraphicCollection*)>	GraphicSelectedEvent;
			/// @brief `DraggingEvent` 값을 저장합니다.
			RgFastSignal<void(GraphicCollection*)>	DraggingEvent;
			/// @brief `DraggingStoppedEvent` 값을 저장합니다.
			RgFastSignal<void(GraphicCollection*)>	DraggingStoppedEvent;

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = InteractorStyleManipulator;
			rgNewMacro(Self);
			rgClassNameMacro(InteractorStyleManipulator);


		public:
			/// @brief `InteractorStyleManipulator` 객체가 보유한 리소스를 정리합니다.
			virtual ~InteractorStyleManipulator();

		public:


			/// @brief `OnLeftButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDown(const MouseEventArgs& arg) override;

			/// @brief `OnLeftButtonDblClk` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonDblClk(const MouseEventArgs& arg) override;

			/// @brief `OnRightButtonDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnRightButtonDown(const MouseEventArgs& arg) override;


			/// @brief `OnLeftButtonUp` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnLeftButtonUp(const MouseEventArgs& arg) override;


			/// @brief `OnKeyDown` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnKeyDown(const KeyboardEventArgs& arg) override;


			/// @brief `OnMouseMove` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseMove(const MouseEventArgs& arg) override;


			/// @brief `OnMouseWheel` 작업을 수행합니다.
			/// @param arg `arg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool OnMouseWheel(const MouseEventArgs& arg) override;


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
			InteractorStyleManipulatorPtr copy() const;

		public:


			/// @brief `getManipulatingMode` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgManipulatingConstant getManipulatingMode() const;


			/// @brief `enableMultiSelection` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableMultiSelection(bool val);


			/// @brief `enableMultiSelection` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableMultiSelection() const;


			/// @brief `setTolerance` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setTolerance(float val);


			/// @brief `getTolerance` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getTolerance() const;


			/// @brief `accumulatePick` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void accumulatePick(bool val);


			/// @brief `accumulatePick` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool accumulatePick() const;


			/// @brief `suspendGraphicEventWhileDragging` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool suspendGraphicEventWhileDragging() const;


			/// @brief `suspendGraphicEventWhileDragging` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void suspendGraphicEventWhileDragging(bool val);



			/// @brief `ignoreMinorMovement` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool ignoreMinorMovement() const;


			/// @brief `ignoreMinorMovement` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void ignoreMinorMovement(bool val);

			/// @brief `setUseHardwarePicker` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setUseHardwarePicker(bool val);
			/// @brief `useHardwarePicker` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool useHardwarePicker() const;

			/// @brief `snapOptions` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			ManipulatorSnapOptions& snapOptions() { return m_snapOptions; }
			/// @brief `snapOptions` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const ManipulatorSnapOptions& snapOptions() const { return m_snapOptions; }

			/// @brief `applyMoveSnap` 작업을 수행합니다.
			/// @param inputPointInDevice `inputPointInDevice` 좌표 값을 전달합니다.
			/// @param selectedGraphics `selectedGraphics` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @param disableSnap `disableSnap` 인자를 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f applyMoveSnap(
				const RgPoint2f& inputPointInDevice,
				GraphicContainerPtr selectedGraphics,
				ImageDisplay* display,
				bool disableSnap,
				bool shiftPressed) const;

			/// @brief `applyResizeSnap` 작업을 수행합니다.
			/// @param inputPointInDevice `inputPointInDevice` 좌표 값을 전달합니다.
			/// @param selectedGraphic `selectedGraphic` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @param disableSnap `disableSnap` 인자를 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f applyResizeSnap(
				const RgPoint2f& inputPointInDevice,
				GraphicObjectPtr selectedGraphic,
				ImageDisplay* display,
				bool disableSnap,
				bool shiftPressed,
				int handleId) const;




		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			InteractorStyleManipulator();
			void clearState();
			bool startAnnotationLabelDrag(GraphicObjectPtr annotation, float x, float y);
			void moveAnnotationLabel(float x, float y);
			rg::internals::ResizeGraphicCommandPtr endAnnotationLabelDrag();
			GraphicAnnotationPtr annotationTitleMarkerAt(float x, float y);
			bool showAnnotationContextMenu(const GraphicAnnotationPtr& annotation, float deviceX, float deviceY);
			void setCursor(HCURSOR cursor) const;
			void updateHoverCursor(float x, float y);
			bool updateHandleHighlight(PointPickResultPtr pickResult);
			void updateManipulatingCursor() const;
			HCURSOR cursorForPickResult(PointPickResultPtr pickResult) const;
			HCURSOR toWinCursor(ManipulatorCursorType cursorType) const;

		private:
			RgManipulatingConstant m_manipulatingMode;
			bool m_useHardwareAcceleration;
			PickerPtr m_picker;
			rg::internals::GroupSelectionHelper* m_groupSelectionHelper;
			rg::internals::AnnotationMovingHelper *m_annMovingHelper;
			rg::internals::MovingHelper *m_movingHelper;
			rg::internals::ResizingHelper *m_resizingHelper;
			bool m_enableMultiSelection;
			bool m_accumulatingPick;
			bool m_suspendGraphicEventWhileDragging;
			ManipulatorSnapOptions m_snapOptions;
			GraphicObjectPtr m_lastHoveredGraphic;
			int m_lastHoveredHandleId;
			RgPoint2f m_lastHoverEventPosition;
			GraphicObjectPtr m_annotationLabelDragGraphic;
			RgPoint2f m_annotationLabelDragStartPosition;
			RgVec2f m_annotationLabelDragOffsetInDevice;
		};



	}
}


rgRegisterSerializableClass(rg::viz::InteractorStyleManipulator, rg::viz::InteractorStyle, 0);
