#pragma once
#include <functional>
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgSignal.hpp"
#include "RgFont.h"
#include "RgLineStyle.h"


namespace rg
{

	namespace viz
	{
		/// @ingroup VizEnum
		/// @brief `LengthUnit` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class LengthUnit {
			Nanometer, ///< Nanometer 옵션을 의미합니다.
			Micrometer, ///< Micrometer 옵션을 의미합니다.
			Millimeter, ///< Millimeter 옵션을 의미합니다.
			Centimeter, ///< Centimeter 옵션을 의미합니다.
			Meter, ///< Meter 옵션을 의미합니다.
			Inch, ///< Inch 옵션을 의미합니다.
			Mil ///< Mil 옵션을 의미합니다.
		};

		/// @ingroup VizEnum
		/// @brief `AngleUnit` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class AngleUnit {
			Radian, ///< Radian 옵션을 의미합니다.
			Degree ///< Degree 옵션을 의미합니다.
		};

		/// @ingroup VizClass
		/// @brief `DisplayProperty` 클래스는 표시와 그래픽 객체의 스타일 또는 속성을 보관하는 클래스입니다.
		/// @details
		/// 색상, 선 모양, 글꼴, 측정 단위처럼 화면 표현에 필요한 값을 한 곳에서 관리합니다.
		class RIGELVIZ_API DisplayProperty
		{
		public:
			/// @brief `SfLengthUnit` 값을 저장합니다.
			static const uint SfLengthUnit	= 0x00000001;
			/// @brief `SfAngleUnit` 값을 저장합니다.
			static const uint SfAngleUnit	= 0x00000002;
			/// @brief `SfPrecision` 값을 저장합니다.
			static const uint SfPrecision	= 0x00000004;
			/// @brief `SfHandleSize` 값을 저장합니다.
			static const uint SfHandleSize	= 0x00000008;
			/// @brief `SfHandleColor` 값을 저장합니다.
			static const uint SfHandleColor = 0x00000010;
			/// @brief `SfPixelOriginCenter` 값을 저장합니다.
			static const uint SfPixelOriginCenter = 0x00000020;


		public:
			/// @brief `PropChangedEvent` 값을 저장합니다.
			RgFastSignal<void(const uint&)> PropChangedEvent;

		public:
			/// @brief `DisplayProperty` 객체를 생성합니다.
			DisplayProperty();


			/// @brief `DisplayProperty` 객체를 생성합니다.
			/// @param lu `lu` 인자를 전달합니다.
			/// @param au `au` 인자를 전달합니다.
			DisplayProperty(LengthUnit lu, AngleUnit au);


			/// @brief `DisplayProperty` 객체를 생성합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			DisplayProperty(const DisplayProperty& rhs);
			/// @brief `DisplayProperty` 객체가 보유한 리소스를 정리합니다.
			~DisplayProperty();

		public:


			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			DisplayProperty& operator=(const DisplayProperty& rhs);


			/// @brief `operator==` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator==(const DisplayProperty& rhs) const;


			/// @brief `operator!=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator!=(const DisplayProperty& rhs) const;

		public:


			/// @brief `getMeasureFont` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const Font& getMeasureFont() const;


			/// @brief `setMeasureFont` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMeasureFont(const Font& val);


			/// @brief `getMeasureTextColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getMeasureTextColor() const;


			/// @brief `setMeasureTextColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMeasureTextColor(rgba val);


			/// @brief `getMeasureIndicatorColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getMeasureIndicatorColor() const;


			/// @brief `setMeasureIndicatorColor` 값을 설정합니다.
			/// @param clr `clr` 인자를 전달합니다.
			void setMeasureIndicatorColor(const rgba& clr);


			/// @brief `getMeasureIndicatorLineStyle` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LineStyle getMeasureIndicatorLineStyle() const;


			/// @brief `setMeasureIndicatorLineStyle` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMeasureIndicatorLineStyle(const LineStyle& val);


			/// @brief `getHandleColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getHandleColor() const;


			/// @brief `setHandleColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandleColor(const rgba& val);


			/// @brief `getHandleSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getHandleSize() const;


			/// @brief `setHandleSize` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHandleSize(float val);


			/// @brief `verticalFlip` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool verticalFlip() const;


			/// @brief `verticalFlip` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void verticalFlip(bool val);


			/// @brief `isPixelOriginCenter` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool isPixelOriginCenter() const;


			/// @brief `setPixelOriginCenter` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPixelOriginCenter(bool val);



		public:


			/// @brief `getLengthUnit` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			LengthUnit getLengthUnit() const;


			/// @brief `setLengthUnit` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setLengthUnit(LengthUnit val);


			/// @brief `getAngleUnit` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			AngleUnit getAngleUnit() const;


			/// @brief `setAngleUnit` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAngleUnit(AngleUnit val);


			/// @brief `getPrecision` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getPrecision() const;


			/// @brief `setPrecision` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPrecision(int val);

		public:
			/// @brief `serialize` 작업을 수행합니다.
			/// @param archive `archive` 인자를 전달합니다.
			template <typename Archive>
			void serialize(Archive& archive)
			{
				archive(rgMakeNvp2("Font", m_font));
				archive(rgMakeNvp2("TextColor", m_textColor));
				archive(rgMakeNvp2("LineStyle", m_lineStyle));
				archive(rgMakeNvp2("LineColor", m_lineColor));
				archive(rgMakeNvp2("HandleColor", m_handleColor));
				archive(rgMakeNvp2("HandleSize", m_handleSize));
				archive(rgMakeNvp2("LengthUnit", m_lengthUnit));
				archive(rgMakeNvp2("AngleUnit", m_angleUnit));
				archive(rgMakeNvp2("Precision", m_precision));
				archive(rgMakeNvp2("VerticalFlip", m_verticalFlip));
				archive(rgMakeNvp2("PixelOriginCenter", m_pixelOriginCenter));
			}

		private:
			Font m_font;
			rgba m_textColor;
			LineStyle m_lineStyle;
			rgba m_lineColor;
			rgba m_handleColor;
			float m_handleSize;
			LengthUnit m_lengthUnit;
			AngleUnit m_angleUnit;
			int m_precision;
			bool m_verticalFlip;
			bool m_pixelOriginCenter;
		};



		/// @brief `GlobalDispProp` 값을 저장합니다.
		RIGELVIZ_API extern DisplayProperty GlobalDispProp;
		/// @ingroup VizFunction
		/// @brief `operator<<` 연산자 동작을 수행합니다.
		/// @param os `os` 인자를 전달합니다.
		/// @param rhs `rhs` 인자를 전달합니다.
		/// @return 요청한 객체 참조를 반환합니다.
		RIGELVIZ_API std::ostream& operator<<(std::ostream& os, const DisplayProperty& rhs);
	}
}
