#pragma once
#include <functional>
#include "RgGraphicObject.h"
#include "RgFont.h"







namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(GraphicText);
		/// @ingroup VizClass
		/// @brief `GraphicText` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicText : public GraphicObject
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicText;
			/// @brief `Super` 타입 별칭입니다.
			using Super = GraphicObject;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicTextPtr;


			rgClassNameMacro(GraphicText);


			rgNewMacro(Self);


			/// @brief `New` 작업을 수행합니다.
			/// @param text `text` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicTextPtr New(const String& text);


			/// @brief `New` 작업을 수행합니다.
			/// @param text `text` 인자를 전달합니다.
			/// @param position `position` 좌표 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicTextPtr New(const String& text, const RgPoint2f& position);


			/// @brief `New` 작업을 수행합니다.
			/// @param text `text` 인자를 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicTextPtr New(const String& text, float x, float y);

		public:
			/// @brief `GraphicText` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicText();

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicTextPtr copy() const;


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const  override;

		public:


			/// @brief `numberOfHandles` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numberOfHandles() const  override;


			/// @brief `getHandlePosition` 값을 반환합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getHandlePosition(int id) const  override;


			/// @brief `setHandlePosition` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandlePosition(int id, const RgPoint2f& val)  override;

		public:


			/// @brief `pointOnObject` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param tolerance `tolerance` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool pointOnObject(const RgPoint2f& pt, float tolerance, const RgMatrix3x3f& localToViewportTransform) const  override;


			/// @brief `intersect` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool intersect(const RgBox2f& box, const RgMatrix3x3f& localToViewportTransform) const  override;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;


			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override;

		public:


			/// @brief `getText` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getText() const;


			/// @brief `setText` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setText(const String& val);


			/// @brief `getFont` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const Font&	getFont() const;


			/// @brief `setFont` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void	setFont(const Font& val);


			/// @brief `getJustification` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			Justification getJustification() const;


			/// @brief `setJustification` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setJustification(Justification val);


			/// @brief `getVerticalAlign` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			VerticalAlign getVerticalAlign() const;


			/// @brief `setVerticalAlign` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setVerticalAlign(VerticalAlign val);


			/// @brief `getPosition` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f getPosition() const;


			/// @brief `setPosition` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPosition(const RgPoint2f& val);


			/// @brief `setPosition` 값을 설정합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			void setPosition(float x, float y);


			/// @brief `setTextColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTextColor(const rgba val);


			/// @brief `getTextColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getTextColor() const;


			/// @brief `setHighlightColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHighlightColor(const rgba val);


			/// @brief `getHighlightColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getHighlightColor() const;


			/// @brief `setLineSpacingRatio` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLineSpacingRatio(float val);


			/// @brief `getLineSpacingRatio` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getLineSpacingRatio() const;

		public:


			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.

		public:


			/// @brief `buildCharset` 작업을 수행합니다.
			/// @param annotationProp `annotationProp` 그래픽 객체 또는 annotation을 전달합니다.
			void buildCharset(viz::DisplayProperty* annotationProp) override;

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;



		private:

			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

			DrawingViewDependence getDrawingViewDependence() const override;

		protected:
			GraphicText();


			GraphicText(const String& text);


			GraphicText(const String& text, float x, float y);


			void OnPropertyChanged(uint flag);

		private:


			GraphicText(const GraphicText& rhs) = delete;


			GraphicText& operator=(const GraphicText& rhs) = delete;

		protected:
			RgPoint2f m_position;
			Font m_font;
			String m_text;
			LineStyle m_indicatorLineStyle;
			RgBox2f m_boundingRect;
			Justification	m_justification;
			VerticalAlign	m_verticalAlign;
			rgba m_textColor;
			rgba m_highlightColor;
			int m_measureID;
			float m_lineSpacingRatio;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicText, rg::viz::GraphicObject, 0);
