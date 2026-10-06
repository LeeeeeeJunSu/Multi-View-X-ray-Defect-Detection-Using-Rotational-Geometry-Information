#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelCore/RgBox.hpp"
#include "RgGraphicProperty.h"
#include <vector>



namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `GraphicManipulatorSnapPolicy` 구조체는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		struct GraphicManipulatorSnapPolicy
		{
			/// @brief `EnableGridSnap` 값을 저장합니다.
			bool EnableGridSnap = true;
			/// @brief `EnableHandleSnap` 값을 저장합니다.
			bool EnableHandleSnap = true;
			/// @brief `EnableConstraint` 값을 저장합니다.
			bool EnableConstraint = true;
			/// @brief `GridSpacing` 값을 저장합니다.
			float GridSpacing = 0.0f;
		};

		/// @ingroup VizEnum
		/// @brief `ManipulatorCursorType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class ManipulatorCursorType
		{
			Arrow, ///< Arrow 옵션을 의미합니다.
			Hand, ///< Hand 옵션을 의미합니다.
			SizeAll, ///< SizeAll 옵션을 의미합니다.
			SizeNS, ///< SizeNS 옵션을 의미합니다.
			SizeWE, ///< SizeWE 옵션을 의미합니다.
			SizeNWSE, ///< SizeNWSE 옵션을 의미합니다.
			SizeNESW ///< SizeNESW 옵션을 의미합니다.
		};

		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(GraphicCollection);
		rgPointerDeclaration(MeasurementAnnotation);

		/// @ingroup VizClass
		/// @brief `DrawCommandCollection` 클래스의 전방 선언입니다.
		class DrawCommandCollection;
		/// @ingroup VizClass
		/// @brief `GlWindow` 클래스의 전방 선언입니다.
		class GlWindow;
		/// @ingroup VizClass
		/// @brief `DisplayProperty` 클래스의 전방 선언입니다.
		class DisplayProperty;
		/// @ingroup VizClass
		/// @brief `DisplayProperty` 클래스의 전방 선언입니다.
		class DisplayProperty;
		/// @ingroup VizClass
		/// @brief `ImageDisplay` 클래스의 전방 선언입니다.
		class ImageDisplay;

		/// @ingroup VizEnum
		/// @brief `GraphicPropertyValueType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class GraphicPropertyValueType
		{
			Empty, ///< Empty 옵션을 의미합니다.
			String, ///< String 옵션을 의미합니다.
			Float, ///< Float 옵션을 의미합니다.
			Bool, ///< Bool 옵션을 의미합니다.
			Point, ///< Point 옵션을 의미합니다.
			Color, ///< Color 옵션을 의미합니다.
			Int, ///< Int 옵션을 의미합니다.
			Enum, ///< Enum 옵션을 의미합니다.
			LineStyle ///< LineStyle 옵션을 의미합니다.
		};

		/// @brief Measurement 값의 단위 및 표시 의미를 구분합니다.
		enum class MeasurementKind
		{
			Unknown,
			Scalar,
			Length,
			Area,
			Angle,
			Percent,
			Position
		};

		/// @brief Measurement descriptor가 반환하는 원시 값의 단위를 명시합니다.
		enum class MeasurementValueUnit
		{
			None,
			Millimeter,
			SquareMillimeter,
			Degree,
			Radian,
			Fraction
		};

		enum class AnnotationCardRegion
		{
			None,
			Title,
			Measurement,
			Description
		};

		/// @brief Annotation 카드에 출력할 구조화된 Measurement 행입니다.
		struct RIGELVIZ_API MeasurementPresentation
		{
			int measureID = -1;
			MeasurementKind kind = MeasurementKind::Unknown;
			rg::String label;
			rg::String value;
			rg::String unit;
			int order = 0;
		};

		/// @ingroup VizClass
		/// @brief `GraphicPropertyValue` 구조체는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		struct RIGELVIZ_API GraphicPropertyValue
		{
			/// @brief `GraphicPropertyValue` 객체를 생성합니다.
			GraphicPropertyValue();

			/// @brief `StringValue` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue StringValue(const rg::String& value);
			/// @brief `Float` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Float(float value);
			/// @brief `Bool` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Bool(bool value);
			/// @brief `Point` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Point(const RgPoint2f& value);
			/// @brief `Color` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Color(rgba value);
			/// @brief `Int` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Int(int value);
			/// @brief `Enum` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue Enum(int value);
			/// @brief `LineStyleValue` 작업을 수행합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GraphicPropertyValue LineStyleValue(const LineStyle& value);

			/// @brief `type` 값을 저장합니다.
			GraphicPropertyValueType type;
			/// @brief `stringValue` 값을 저장합니다.
			rg::String stringValue;
			/// @brief `floatValue` 값을 저장합니다.
			float floatValue;
			/// @brief `boolValue` 값을 저장합니다.
			bool boolValue;
			/// @brief `pointValue` 값을 저장합니다.
			RgPoint2f pointValue;
			/// @brief `colorValue` 값을 저장합니다.
			rgba colorValue;
			/// @brief `intValue` 값을 저장합니다.
			int intValue;
			/// @brief `lineStyleValue` 값을 저장합니다.
			LineStyle lineStyleValue;
		};

		/// @ingroup VizClass
		/// @brief `GraphicPropertyDescriptor` 구조체는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		struct RIGELVIZ_API GraphicPropertyDescriptor
		{
			/// @brief `GraphicPropertyDescriptor` 객체를 생성합니다.
			GraphicPropertyDescriptor();

			/// @brief `id` 값을 저장합니다.
			int id;
			/// @brief `name` 값을 저장합니다.
			rg::String name;
			/// @brief `type` 값을 저장합니다.
			GraphicPropertyValueType type;
			/// @brief `readable` 값을 저장합니다.
			bool readable;
			/// @brief `editable` 값을 저장합니다.
			bool editable;
			/// @brief `common` 값을 저장합니다.
			bool common;
			/// @brief `order` 값을 저장합니다.
			int order;
			/// @brief `measureID` 값을 저장합니다.
			int measureID;
			/// @brief `unit` 값을 저장합니다.
			rg::String unit;
			/// @brief `format` 값을 저장합니다.
			rg::String format;
			/// @brief `changedFlag` 값을 저장합니다.
			uint changedFlag;
			/// @brief Measurement 표시 형식을 저장합니다.
			MeasurementKind measurementKind;
			/// @brief readProperty가 반환하는 Measurement 원시 단위입니다.
			MeasurementValueUnit measurementValueUnit;
		};


		/// @ingroup VizClass
		/// @brief `GraphicObject` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicObject : public Object
		{
		public:
			/// @brief `SfLineColor` 값을 저장합니다.
			static const uint SfLineColor			= 0x00000001;
			/// @brief `SfFillColor` 값을 저장합니다.
			static const uint SfFillColor			= 0x00000002;
			/// @brief `SfFill` 값을 저장합니다.
			static const uint SfFill				= 0x00000004;
			/// @brief `SfDrawLine` 값을 저장합니다.
			static const uint SfDrawLine			= 0x00000008;
			/// @brief `SfLineStyle` 값을 저장합니다.
			static const uint SfLineStyle			= 0x00000010;
			/// @brief `SfVisible` 값을 저장합니다.
			static const uint SfVisible				= 0x00000020;
			/// @brief `SfSelectedSpaceName` 값을 저장합니다.
			static const uint SfSelectedSpaceName	= 0x00000040;
			/// @brief `SfInteractive` 값을 저장합니다.
			static const uint SfInteractive			= 0x00000080;
			/// @brief `SfSelected` 값을 저장합니다.
			static const uint SfSelected			= 0x00000100;
			/// @brief `SfPosition` 값을 저장합니다.
			static const uint SfPosition			= 0x00000200;
			/// @brief `SfProperty` 값을 저장합니다.
			static const uint SfProperty			= 0x00000400;
			/// @brief `SfAnnUnitChanged` 값을 저장합니다.
			static const uint SfAnnUnitChanged		= 0x00000800;

			/// @ingroup VizClass
			/// @brief `PropertyID` 구조체는 표시와 그래픽 객체의 스타일 또는 속성을 보관하는 클래스입니다.
			/// @details
			/// 색상, 선 모양, 글꼴, 측정 단위처럼 화면 표현에 필요한 값을 한 곳에서 관리합니다.
			struct PropertyID
			{
				/// @ingroup VizEnum
				/// @brief `Type` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
				enum Type
				{
					LineColor = 1, ///< LineColor 옵션을 의미합니다.
					FillColor, ///< FillColor 옵션을 의미합니다.
					LineStyle, ///< LineStyle 옵션을 의미합니다.
					LineWidth, ///< LineWidth 옵션을 의미합니다.
					DrawLine, ///< DrawLine 옵션을 의미합니다.
					Fill, ///< Fill 옵션을 의미합니다.
					Visible, ///< Visible 옵션을 의미합니다.
					Interactive, ///< Interactive 옵션을 의미합니다.
					Selected, ///< Selected 옵션을 의미합니다.
					SelectedSpaceName, ///< SelectedSpaceName 옵션을 의미합니다.
					ID, ///< ID 옵션을 의미합니다.
					ShowID, ///< ShowID 옵션을 의미합니다.
					ShowName, ///< ShowName 옵션을 의미합니다.
					ShowAnnotation, ///< ShowAnnotation 옵션을 의미합니다.
					ShowBoundingBox, ///< ShowBoundingBox 옵션을 의미합니다.
					TypeSpecificBase = 10000 ///< TypeSpecificBase 옵션을 의미합니다.
				};
			};

		public:
			/// @brief `PropertyChangedEvent` 값을 저장합니다.
			RgFastSignal<void(uint)> PropertyChangedEvent;

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicObject;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicObjectPtr;

			rgClassNameMacro(GraphicObject);

		public:


			/// @brief `getDrawingCommand` 값을 반환합니다.
			/// @param cmds `cmds` 인자를 전달합니다.
			/// @param annProp `annProp` 인자를 전달합니다.
			void getDrawingCommand(DrawCommandCollection* cmds, viz::DisplayProperty* annProp);

			/// @ingroup VizEnum
			/// @brief `DrawingViewDependence` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum class DrawingViewDependence
			{
				Independent, ///< Independent 옵션을 의미합니다.
				ScaleOnly, ///< ScaleOnly 옵션을 의미합니다.
				Full ///< Full 옵션을 의미합니다.
			};

			/// @brief `getDrawingViewDependence` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual DrawingViewDependence getDrawingViewDependence() const;

			/// @brief `isDrawingAffectedByViewScaleChange` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool isDrawingAffectedByViewScaleChange() const;

			/// @brief `needsDrawCommandRebuildOnViewChange` 작업을 수행합니다.
			/// @param scaleChanged `scaleChanged` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool needsDrawCommandRebuildOnViewChange(bool scaleChanged) const;

			/// @ingroup VizEnum
			/// @brief `DrawDirtyClass` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum class DrawDirtyClass
			{
				Clean, ///< Clean 옵션을 의미합니다.
				Patchable, ///< Patchable 옵션을 의미합니다.
				Structural ///< Structural 옵션을 의미합니다.
			};

			/// @brief `getDrawDirtyFlags` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getDrawDirtyFlags() const;

			/// @brief `clearDrawDirtyFlags` 상태나 collection을 초기화합니다.
			void clearDrawDirtyFlags();

			/// @brief `classifyDrawDirty` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			DrawDirtyClass classifyDrawDirty() const;


			/// @brief `suspendEvent` 작업을 수행합니다.
			/// @param applyToChildren `applyToChildren` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int suspendEvent(bool applyToChildren = true);


			/// @brief `resumeEvent` 작업을 수행합니다.
			/// @param EmitSuspendedEventExists `EmitSuspendedEventExists` 이벤트 처리에 필요한 입력 정보를 전달합니다.
			/// @param applyToChildren `applyToChildren` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int resumeEvent(bool EmitSuspendedEventExists, bool applyToChildren = true);


			/// @brief `emitPropertyChangedEvent` 작업을 수행합니다.
			/// @param propertyFlag `propertyFlag` 인자를 전달합니다.
			void emitPropertyChangedEvent(uint propertyFlag);


			/// @brief `modified` 작업을 수행합니다.
			void modified() override;

		public:


			/// @brief `setDataObject` 값을 설정합니다.
			/// @param object `object` 인자를 전달합니다.
			void setDataObject(Object* object);


			/// @brief `getDataObject` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			Object* getDataObject();


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual GraphicObjectPtr copyBase() const = 0;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool equals(const GraphicObject* rhs) const = 0;

			/// @brief `getPropertyDescriptors` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual std::vector<GraphicPropertyDescriptor> getPropertyDescriptors() const;
			/// @brief `readProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool readProperty(int id, GraphicPropertyValue& value) const;
			/// @brief `writeProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool writeProperty(int id, const GraphicPropertyValue& value);

		public:


			/// @brief `getProperty` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const GraphicProperty& getProperty() const;


			/// @brief `getID` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			long getID() const;


			/// @brief `setID` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setID(long val);


			/// @brief `showID` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool showID() const;


			/// @brief `showID` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showID(bool val);


			/// @brief `getSelectedSpaceName` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getSelectedSpaceName() const;


			/// @brief `setSelectedSpaceName` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setSelectedSpaceName(const String& val);


			/// @brief `getInteractive` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getInteractive() const;


			/// @brief `setInteractive` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setInteractive(bool val);


			/// @brief `getMoveable` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getMoveable() const;


			/// @brief `setMoveable` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMoveable(bool val);


			/// @brief `getResizable` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getResizable() const;


			/// @brief `setResizable` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setResizable(bool val);


			/// @brief `getSelected` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getSelected() const;


			/// @brief `setSelected` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setSelected(bool val);


			/// @brief `getVisible` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getVisible() const;


			/// @brief `setVisible` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setVisible(bool val);


			/// @brief `getLineColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			const rgba getLineColor() const;


			/// @brief `setLineColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLineColor(rgba val);


			/// @brief `getLineStyle` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const LineStyle& getLineStyle() const;


			/// @brief `setLineStyle` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLineStyle(LineStyle val);


			/// @brief `getDrawLine` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getDrawLine() const;


			/// @brief `setDrawLine` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDrawLine(bool val);


			/// @brief `getFill` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getFill() const;


			/// @brief `setFill` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setFill(bool val);


			/// @brief `getFillColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getFillColor() const;


			/// @brief `setFillColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setFillColor(rgba val);


			/// @brief `showName` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool showName() const;


			/// @brief `showName` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showName(bool val);


			/// @brief `showAnnotation` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool showAnnotation() const;


			/// @brief `showAnnotation` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showAnnotation(bool val);


			/// @brief `showBoundingBox` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool showBoundingBox() const;


			/// @brief `showBoundingBox` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void showBoundingBox(bool val);


			/// @brief `getZ` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getZ() const;


			/// @brief `setZ` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setZ(const float& val);

		public:


			/// @brief `numOfMeasureSlot` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfMeasureSlot() const;


			/// @brief `numOfActivatedMeasureSlot` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfActivatedMeasureSlot() const;


			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual MeasurementAnnotationPtr setMeasureSlotOn(int measureID, const String& prefix = L"");


			/// @brief `setMeasureSlotOff` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			void setMeasureSlotOff(int measureID);


			/// @brief `isMeasureSlotOn` 조건의 만족 여부를 반환합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool isMeasureSlotOn(int measureID) const;


			/// @brief `getMeasurementAnnotation` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			MeasurementAnnotationPtr getMeasurementAnnotation(int id) const;


			/// @brief `getAnnotationPoint` 값을 반환합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual RgPoint2f getAnnotationPoint(int measureID) const;

			/// @brief 개별 Measurement의 선택 상태를 변경합니다.
			bool setMeasurementVisible(int measureID, bool visible);
			/// @brief 개별 Measurement의 선택 상태를 반환합니다.
			bool isMeasurementVisible(int measureID) const;
			/// @brief 개별 Measurement의 카드 행 label을 변경합니다.
			bool setMeasurementLabel(int measureID, const String& label);
			/// @brief 개별 Measurement의 카드 행 label을 반환합니다.
			const String& getMeasurementLabel(int measureID) const;
			/// @brief 현재 선택된 Measurement를 카드 행 형태로 반환합니다.
			std::vector<MeasurementPresentation> getMeasurementPresentations() const;

			bool setAnnotationTitle(const String& title);
			const String& getAnnotationTitle() const;
			bool setAnnotationDescription(const String& description);
			const String& getAnnotationDescription() const;
			virtual bool supportsAnnotationCard() const;
			void setShowTitleSection(bool visible);
			bool showTitleSection() const;
			void setShowMeasurementSection(bool visible);
			bool showMeasurementSection() const;
			void setShowDescriptionSection(bool visible);
			bool showDescriptionSection() const;
			void setAnnotationExpanded(bool expanded);
			bool annotationExpanded() const;
			void moveAnnotationLabel(const RgVec2f& delta);
			const RgVec2f& getAnnotationLabelOffset() const;
			virtual RgPoint2f getAnnotationReferencePoint() const;
			virtual RgPoint2f getAnnotationAnchor(const RgPoint2f& labelPoint) const;
			bool pointOnAnnotationCard(const RgPoint2f& localPoint, const RgMatrix3x3f& localToDeviceTransform) const;
			AnnotationCardRegion annotationCardRegionAt(const RgPoint2f& localPoint, const RgMatrix3x3f& localToDeviceTransform) const;
			void setAnnotationEditState(AnnotationCardRegion region, int caretPos, int selectionStart, int selectionEnd);
			void setAnnotationCompositionText(const String& composition);
			void clearAnnotationEditState();

			// MeasurementAnnotation 호환 객체가 직접 생성되는 legacy custom graphic 경로입니다.
			void registerMeasurementAnnotation(int measureID, MeasurementAnnotation* annotation);
			void unregisterMeasurementAnnotation(int measureID, MeasurementAnnotation* annotation);

		public:


			/// @brief `getDisplay` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageDisplay* getDisplay() const;


			/// @brief `setDisplay` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void setDisplay(ImageDisplay* val);


			/// @brief `getParent` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObject* getParent() const;


			/// @brief `setParent` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setParent(GraphicObject* val);


			/// @brief `getChildren` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollectionPtr getChildren();


			/// @brief `getChildren` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollectionConstPtr getChildren() const;


			/// @brief `getOwner` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollection* getOwner() const;


			/// @brief `setOwner` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setOwner(GraphicCollection* val) const;


			/// @brief `drawingSuppressed` 렌더링 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool drawingSuppressed() const;
			/// @brief `setDrawingSuppressed` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDrawingSuppressed(bool val);

		public:


			/// @brief `numberOfHandles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual size_t numberOfHandles() const = 0;


			/// @brief `getHandlePosition` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual RgPoint2f getHandlePosition(int id) const = 0;


			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void setHandlePosition(int id, const RgPoint2f& val) = 0;

		public:

			/// @brief `getManipulatorMovePolicy` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual GraphicManipulatorSnapPolicy getManipulatorMovePolicy() const;

			/// @brief `getManipulatorResizePolicy` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual GraphicManipulatorSnapPolicy getManipulatorResizePolicy(int handleId) const;

			/// @brief `constrainManipulatorMovePoint` 작업을 수행합니다.
			/// @param inputPoint `inputPoint` 좌표 값을 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual RgPoint2f constrainManipulatorMovePoint(
				const RgPoint2f& inputPoint,
				bool shiftPressed) const;

			/// @brief `constrainManipulatorResizePoint` 작업을 수행합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param inputPoint `inputPoint` 좌표 값을 전달합니다.
			/// @param shiftPressed `shiftPressed` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual RgPoint2f constrainManipulatorResizePoint(
				int handleId,
				const RgPoint2f& inputPoint,
				bool shiftPressed) const;

			/// @brief `getManipulatorHandleCursor` 값을 반환합니다.
			/// @param handleId `handleId` 인자를 전달합니다.
			/// @param localToDeviceTransform `localToDeviceTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual ManipulatorCursorType getManipulatorHandleCursor(
				int handleId,
				const RgMatrix3x3f& localToDeviceTransform) const;

		public:


			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const = 0;


			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const = 0;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			virtual void move(const RgVec2f& delta) = 0;


			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			virtual void transform(const RgMatrix3x3f& mat) {}

		public:


			/// @brief `getSelId` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getSelId() const;


			/// @brief `setSelId` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setSelId(int val);


			/// @brief `buildCharset` 작업을 수행합니다.
			/// @param annotationProp `annotationProp` 그래픽 객체 또는 annotation을 전달합니다.
			virtual void buildCharset(viz::DisplayProperty* annotationProp);

		protected:
			virtual void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) = 0;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		protected:


			GraphicObject(size_t numOfMeasurement);

			virtual ~GraphicObject();

		protected:


			bool equalBase(const GraphicObject* rhs) const;


			void copyBaseOf(const GraphicObject* rhs);

			static GraphicPropertyDescriptor createPropertyDescriptor(
				int id,
				const String& name,
				GraphicPropertyValueType type,
				bool editable,
				bool common,
				int order,
				int measureID,
				uint changedFlag,
				MeasurementKind measurementKind = MeasurementKind::Unknown,
				MeasurementValueUnit measurementValueUnit = MeasurementValueUnit::None);


			const GraphicObject* getThis() const;

		private:
			void resolvePendingLegacyAnnotationOffset() const;
			struct impl;
			std::unique_ptr<impl> m_impl;

		protected:
			std::vector<MeasurementAnnotationPtr> m_annotations;
			std::vector<String> m_annPrefixes;
			std::vector<bool> m_measurementActive;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicObject, rg::Object, 2);
