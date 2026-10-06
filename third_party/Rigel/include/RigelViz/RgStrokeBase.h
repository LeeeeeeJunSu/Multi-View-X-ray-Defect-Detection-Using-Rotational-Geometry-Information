#pragma once
#include "RigelCore/RgCommand.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageLayer);

		/// @ingroup VizClass
		/// @brief `StrokeBase` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		template <typename T>
		class RIGELVIZ_API StrokeBase : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = StrokeBase;

			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = std::shared_ptr<Self>;

			/// @brief `ImageType` 타입 별칭입니다.
			using ImageType = Image<T, 2>;

			/// @brief `ImagePtr` 타입 별칭입니다.
			using ImagePtr = typename Image<T, 2>::Pointer;

			rgClassNameMacro(StrokeBase);

		public:
			/// @brief `StrokeBase` 객체가 보유한 리소스를 정리합니다.
			virtual ~StrokeBase();

		public:
			/// @brief `setRadius` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setRadius(uint val);

			/// @brief `getRadius` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getRadius() const;

			/// @brief `getUndoArea` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f getUndoArea() const;

		public:
			/// @brief `begin` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			void begin(const RgPoint2f& pt);

			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param pt `pt` 인자를 전달합니다.
			void move(const RgPoint2f& pt);

			/// @brief `end` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			CommandPtr end();

			/// @brief `setDrawLine` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDrawLine(bool val)	{ m_drawLine = val;		}
			/// @brief `getDrawLine` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getDrawLine() const	{ return m_drawLine;	}

		protected:
			virtual void stroke(const RgPoint2f& startPt, const RgPoint2f endPt) = 0;

		protected:
			StrokeBase(ImagePtr renderTarget);

		protected:
			ImagePtr	m_renderTarget;
			RgPoint2f	m_lastPoint;
			RgPoint2f	m_UndoAreaMinPt;
			RgPoint2f	m_UndoAreaMaxPt;
			ImagePtr	m_undoImage;
			ImagePtr	m_redoImage;
			RgSize2u m_size;
			uint m_radius;
			bool m_stroking;
			bool m_showCursor;
			bool m_drawLine;
		};
	}
}
