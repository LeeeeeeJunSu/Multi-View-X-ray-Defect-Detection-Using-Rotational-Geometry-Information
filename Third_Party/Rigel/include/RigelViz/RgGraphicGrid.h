#pragma once
#include "RgGraphicBox.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicGrid);


		/// @ingroup VizClass
		/// @brief `GraphicGrid` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API  GraphicGrid : public GraphicBox
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicGrid;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicGridPtr;
			rgClassNameMacro(GraphicGrid);

		public:
			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicGridPtr New();
			/// @brief `New` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param grid `grid` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicGridPtr New(const RgBox2f& box, const RgSize2u& grid);
			/// @brief `New` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @param grid `grid` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicGridPtr New(const RgPoint2f& pt1, const RgPoint2f& pt2, const RgSize2u& grid);
			/// @brief `New` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @param grid `grid` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicGridPtr New(const RgPoint2f& pt, const RgSize2f& size, const RgSize2u& grid);
			/// @brief `New` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param w `w` 인자를 전달합니다.
			/// @param h `h` 인자를 전달합니다.
			/// @param grid `grid` 인자를 전달합니다.
			/// @param gridy `gridy` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicGridPtr New(float x, float y, float w, float h, uint grid, uint gridy);

		public:
			/// @brief `GraphicGrid` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicGrid() {}

		public:
			/// @brief `getGridDim` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const RgSize2u& getGridDim() const;
			/// @brief `setGridDim` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGridDim(const RgSize2u& val);

			/// @brief `getGridX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getGridX() const;
			/// @brief `setGridX` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGridX(uint val);

			/// @brief `getGridY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getGridY() const;
			/// @brief `setGridY` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGridY(uint val);

		public:
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicObject* rhs) const override;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicGridPtr rhs) const;
			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicGrid* rhs) const;

		public:
			/// @brief `copyBase` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr copyBase() const override;
			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicGridPtr copy() const;
			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicGrid* rhs);

		private:
			void draw(DrawCommandCollection* cmdColl, viz::DisplayProperty* annProp, const RgMatrix3x3f& localToViewportTransform) override;

		protected:
			GraphicGrid();
			GraphicGrid(const RgBox2f& box, const RgSize2u& grid);
			GraphicGrid(const RgPoint2f& pt1, const RgPoint2f& pt2, const RgSize2u& grid);
			GraphicGrid(const RgPoint2f& pt, const RgSize2f& sz, const RgSize2u& grid);


		protected:
			friend class cereal::access;

			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;

			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			RgSize2u m_gridDim;
		};
	}
}


rgRegisterSerializableClass(rg::viz::GraphicGrid, rg::viz::GraphicBox, 0);
