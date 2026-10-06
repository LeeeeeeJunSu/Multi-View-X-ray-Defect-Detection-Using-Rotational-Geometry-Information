
#pragma once
#include "RgGraphicObject.h"
#include "RigelCore/RgHistogram.h"
#include <shared_mutex>


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicHistogram);
		/// @ingroup VizClass
		/// @brief `GraphicHistogram` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicHistogram : public GraphicObject
		{
			enum MeasureID { NumOfMeasureItem };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicHistogram;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicHistogramPtr;


			rgClassNameMacro(GraphicHistogram);


			rgNewMacro(GraphicHistogram);


			/// @brief `New` 작업을 수행합니다.
			/// @param histo `histo` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHistogramPtr New(const HistogramPtr histo);


			/// @brief `New` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param histo `histo` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHistogramPtr New(const RgBox2f& box, const HistogramPtr histo = nullptr);


			/// @brief `New` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @param histo `histo` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHistogramPtr New(const RgPoint2f& pt, const RgSize2f& size, const HistogramPtr histo = nullptr);


			/// @brief `New` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param w `w` 인자를 전달합니다.
			/// @param h `h` 인자를 전달합니다.
			/// @param histo `histo` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicHistogramPtr New(float x, float y, float w, float h, const HistogramPtr histo = nullptr);

		public:


			/// @brief `setHistogram` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHistogram(HistogramPtr val);


			/// @brief `getHistogram` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const HistogramPtr getHistogram() const;

		public:
			/// @brief `GraphicHistogram` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicHistogram();

		public:


			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicHistogramPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicHistogram* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicHistogramPtr rhs) const;


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicHistogram* rhs) const;

		public:


			/// @brief `move` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param delta `delta` 인자를 전달합니다.
			void move(const RgVec2f& delta) override;


			/// @brief `transform` 작업을 수행합니다.
			/// @param mat `mat` 인자를 전달합니다.
			void transform(const RgMatrix3x3f& mat) override {}

		public:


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

		public:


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

		public:


			/// @brief `setMeasureSlotOn` 값을 설정합니다.
			/// @param measureID `measureID` 인자를 전달합니다.
			/// @param prefix `prefix` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			/// @brief `updateDrawingPoints` 표시 상태를 갱신합니다.
			void updateDrawingPoints();
			/// @brief `dirty` 작업을 수행합니다.
			void dirty();

		private:


			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

			DrawingViewDependence getDrawingViewDependence() const override;

		protected:
			GraphicHistogram();


			GraphicHistogram(const RgBox2f& box);


			GraphicHistogram(const RgPoint2f& pt1, const RgPoint2f& pt2);


			GraphicHistogram(const RgPoint2f& pt, const RgSize2f& sz);

		private:
			HistogramPtr m_histogram;
			RgPoint2f m_pt1, m_pt2;
			RgBox2f m_data;
			bool m_dirty;
			std::vector<RgPoint2f> m_drawingPoints;
			std::shared_mutex m_mutex;
		};
	}
}
