#pragma once
#include "RgGraphicObject.h"
#include "RgFont.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicAnnotation);

		/// @ingroup VizClass
		/// @brief `GraphicAnnotation` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicAnnotation : public GraphicObject
		{
		public:
			/// @ingroup VizEnum
			/// @brief `LabelRegion` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum class LabelRegion
			{
				None, ///< None 옵션을 의미합니다.
				Title, ///< Title 옵션을 의미합니다.
				Text ///< Text 옵션을 의미합니다.
			};

			/// @ingroup VizEnum
			/// @brief `PropertyID` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum PropertyID
			{
				Title = GraphicObject::PropertyID::TypeSpecificBase, ///< Title 옵션을 의미합니다.
				Text, ///< Text 옵션을 의미합니다.
				Expanded, ///< Expanded 옵션을 의미합니다.
				AnchorPoint, ///< AnchorPoint 옵션을 의미합니다.
				LabelPoint, ///< LabelPoint 옵션을 의미합니다.
				MarkerRadiusInDevice, ///< MarkerRadiusInDevice 옵션을 의미합니다.
				BackgroundPaddingInDevice, ///< BackgroundPaddingInDevice 옵션을 의미합니다.
				MarkerColor, ///< MarkerColor 옵션을 의미합니다.
				IndicatorColor, ///< IndicatorColor 옵션을 의미합니다.
				TextColor, ///< TextColor 옵션을 의미합니다.
				BackgroundColor, ///< BackgroundColor 옵션을 의미합니다.
				AnchorMovable ///< AnchorMovable 옵션을 의미합니다.
			};

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicAnnotation;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicAnnotationPtr;

			rgClassNameMacro(GraphicAnnotation);
			rgNewMacro(Self);

			/// @brief `New` 작업을 수행합니다.
			/// @param title `title` 인자를 전달합니다.
			/// @param anchorPoint `anchorPoint` 좌표 값을 전달합니다.
			/// @param labelPoint `labelPoint` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicAnnotationPtr New(const String& title, const RgPoint2f& anchorPoint, const RgPoint2f& labelPoint);

		public:
			/// @brief `GraphicAnnotation` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicAnnotation();

			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicAnnotationPtr copy() const;
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicAnnotation* rhs);
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicAnnotation* rhs) const;

			/// @brief `numberOfHandles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numberOfHandles() const override;
			/// @brief `getHandlePosition` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getHandlePosition(int id) const override;
			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandlePosition(int id, const RgPoint2f& val) override;

			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;
			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const override;

			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;
			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;

			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			/// @brief `getPropertyDescriptors` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			std::vector<GraphicPropertyDescriptor> getPropertyDescriptors() const override;
			/// @brief `readProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readProperty(int id, GraphicPropertyValue& value) const override;
			/// @brief `writeProperty` 작업을 수행합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param value `value` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool writeProperty(int id, const GraphicPropertyValue& value) override;
			/// @brief `buildCharset` 작업을 수행합니다.
			/// @param annotationProp `annotationProp` 그래픽 객체 또는 annotation을 전달합니다.
			void buildCharset(viz::DisplayProperty* annotationProp) override;

			/// @brief `getTitle` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getTitle() const;
			/// @brief `setTitle` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTitle(const String& val);
			/// @brief `getText` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getText() const;
			/// @brief `setText` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setText(const String& val);
			/// @brief `getExpanded` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getExpanded() const;
			/// @brief `setExpanded` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setExpanded(bool val);
			/// @brief `getAnchorPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getAnchorPoint() const;
			/// @brief `setAnchorPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAnchorPoint(const RgPoint2f& val);
			/// @brief `getLabelPoint` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getLabelPoint() const;
			/// @brief `setLabelPoint` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLabelPoint(const RgPoint2f& val);
			/// @brief `getMarkerRadiusInDevice` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMarkerRadiusInDevice() const;
			/// @brief `setMarkerRadiusInDevice` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMarkerRadiusInDevice(float val);
			/// @brief `getBackgroundPaddingInDevice` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getBackgroundPaddingInDevice() const;
			/// @brief `setBackgroundPaddingInDevice` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBackgroundPaddingInDevice(float val);
			/// @brief `getMarkerColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getMarkerColor() const;
			/// @brief `setMarkerColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMarkerColor(rgba val);
			/// @brief `getIndicatorColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getIndicatorColor() const;
			/// @brief `setIndicatorColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setIndicatorColor(rgba val);
			/// @brief `getTextColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getTextColor() const;
			/// @brief `setTextColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTextColor(rgba val);
			/// @brief `getBackgroundColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getBackgroundColor() const;
			/// @brief `setBackgroundColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBackgroundColor(rgba val);
			/// @brief `getDisplayText` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			String getDisplayText() const;
			/// @brief `setShowCaret` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setShowCaret(bool val);
			/// @brief `setEditState` 값을 설정합니다.
			/// @param field `field` 인자를 전달합니다.
			/// @param caretPos `caretPos` 좌표 값을 전달합니다.
			/// @param selStart `selStart` 인자를 전달합니다.
			/// @param selEnd `selEnd` 인자를 전달합니다.
			void setEditState(LabelRegion field, int caretPos, int selStart, int selEnd);
			/// @brief `setCompositionText` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setCompositionText(const String& val);
			/// @brief `clearEditState` 상태나 collection을 초기화합니다.
			void clearEditState();
			/// @brief `getFont` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const Font& getFont() const;
			/// @brief `setFont` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setFont(const Font& val);
			/// @brief `getAnchorMovable` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getAnchorMovable() const;
			bool supportsAnnotationCard() const override { return true; }
			/// @brief `setAnchorMovable` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAnchorMovable(bool val);
			/// @brief `pointOnLabel` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnLabel(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const;
			/// @brief `labelRegionAt` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LabelRegion labelRegionAt(const RgPoint2f& pt, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const;
			/// @brief `pointOnTitleMarker` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnTitleMarker(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform = RgMatrix3x3f()) const;

		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			GraphicAnnotation();
			GraphicAnnotation(const String& title, const RgPoint2f& anchorPoint, const RgPoint2f& labelPoint);
			GraphicAnnotation(const GraphicAnnotation& rhs) = delete;
			GraphicAnnotation& operator=(const GraphicAnnotation& rhs) = delete;

			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;
			RgMatrix3x3f getDeviceToLocalTransform(const RgMatrix3x3f& localToViewportTransform) const;
			RgBox2f getTextBoxInLocalCoord(const RgMatrix3x3f& deviceToLocalTransform) const;

		private:
			RgPoint2f m_anchorPoint;
			RgPoint2f m_labelPoint;
			Font m_font;
			float m_markerRadiusInDevice;
			float m_backgroundPaddingInDevice;
			LineStyle m_indicatorLineStyle;
			rgba m_markerColor;
			rgba m_indicatorColor;
			rgba m_textColor;
			rgba m_backgroundColor;
			bool m_showCaret;
			bool m_anchorMovable;
			LabelRegion m_caretField;
			int m_caretPos;
			int m_selStart;
			int m_selEnd;
			String m_composition;
			mutable RgBox2f m_textBoxInDevice;
			mutable float m_titleBottomInDevice;
			mutable RgPoint2f m_titleMarkerCenterInDevice;
			mutable float m_titleMarkerRadiusInDevice;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicAnnotation, rg::viz::GraphicObject, 3);
