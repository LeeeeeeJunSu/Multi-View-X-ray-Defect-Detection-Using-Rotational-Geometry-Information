#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgCoordinateSpaceDefs.h"
#include "RigelCore/RgEllipse2D.hpp"
#include "RigelCore/RgLine.hpp"
#include "RigelCore/RgLineSegment.hpp"
#include "RigelCore/RgRotatedBox.hpp"
#include "RigelCore/RgRGB.hpp"
#include "RigelCore/RgSerialization.h"
#include "RigelCore/RgSphere.hpp"
#include <cereal/types/vector.hpp>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineGraphicDataObject);

	/**
	 * @brief 파이프라인 그래픽 요소의 기본 표시 스타일을 정의한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineGraphicStyle
	{
		bool visible; ///< 그래픽을 표시할지 여부.
		bool drawLine; ///< 외곽선 또는 선을 그릴지 여부.
		rgba lineColor; ///< 선 색상.
		bool fill; ///< 내부를 채울지 여부.
		rgba fillColor; ///< 채움 색상.

		/**
		 * @brief 기본 그래픽 스타일을 생성한다.
		 */
		PipelineGraphicStyle();

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("visible", visible),
				rgMakeNvp2("drawLine", drawLine),
				rgMakeNvp2("lineColorR", lineColor.r),
				rgMakeNvp2("lineColorG", lineColor.g),
				rgMakeNvp2("lineColorB", lineColor.b),
				rgMakeNvp2("lineColorA", lineColor.a),
				rgMakeNvp2("fill", fill),
				rgMakeNvp2("fillColorR", fillColor.r),
				rgMakeNvp2("fillColorG", fillColor.g),
				rgMakeNvp2("fillColorB", fillColor.b),
				rgMakeNvp2("fillColorA", fillColor.a));
		}
	};

	/**
	 * @brief 단일 geometry와 향후 확장 가능한 per-item 정보를 보관하는 그래픽 항목.
	 * @tparam GeometryT 보관할 geometry 타입.
	 */
	template <typename GeometryT>
	/// @ingroup Pipeline
	struct PipelineGraphicItem
	{
		GeometryT geometry; ///< 그래픽 항목의 geometry.

		/**
		 * @brief 기본 geometry로 그래픽 항목을 생성한다.
		 */
		PipelineGraphicItem()
		{
		}

		/**
		 * @brief 지정한 geometry를 보관하는 그래픽 항목을 생성한다.
		 * @param geometry_ 보관할 geometry.
		 */
		explicit PipelineGraphicItem(const GeometryT& geometry_)
			: geometry(geometry_)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("geometry", geometry));
		}
	};

	/**
	 * @brief 파이프라인에서 전달되는 2D 그래픽/ROI geometry 컬렉션.
	 *
	 * PipelineGraphicDataObject는 선, 선분, polygon, 박스, 회전 박스, 원, 타원 geometry를 한 객체에
	 * 모아 Tool 입력 ROI나 실행 결과 표시 annotation으로 전달한다. spaceName은 기준 영상 또는
	 * 좌표계와의 대응을 나타내며, defaultStyle은 UI가 별도 스타일 정보 없이 렌더링할 때 사용한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineGraphicDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineGraphicDataObject;
		using Pointer = PipelineGraphicDataObjectPtr;
		using Polygon2D = std::vector<Point<float, 2>>;
		using Line2DItem = PipelineGraphicItem<Line<float, 2>>;
		using LineSegment2DItem = PipelineGraphicItem<LineSegment<float, 2>>;
		using Polygon2DItem = PipelineGraphicItem<Polygon2D>;
		using Box2DItem = PipelineGraphicItem<Box<float, 2>>;
		using RotatedBox2DItem = PipelineGraphicItem<RotatedBox>;
		using Sphere2DItem = PipelineGraphicItem<Sphere<float, 2>>;
		using Ellipse2DItem = PipelineGraphicItem<Ellipse2D>;
		using Box3DItem = PipelineGraphicItem<Box<float, 3>>;
		using Sphere3DItem = PipelineGraphicItem<Sphere<float, 3>>;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineGraphicDataObject);

	public:
		/**
		 * @brief 그래픽 데이터 객체를 소멸한다.
		 */
		~PipelineGraphicDataObject() override;

		/**
		 * @brief 그래픽이 정의된 공간 이름을 반환한다.
		 * @return 공간 이름.
		 */
		const String& getSpaceName() const;

		/**
		 * @brief 그래픽이 정의된 공간 이름을 설정한다.
		 * @param spaceName 새 공간 이름.
		 */
		void setSpaceName(const String& spaceName);

		/**
		 * @brief 기본 그래픽 표시 스타일을 반환한다.
		 * @return 기본 스타일.
		 */
		const PipelineGraphicStyle& getDefaultStyle() const;

		/**
		 * @brief 기본 그래픽 표시 스타일을 설정한다.
		 * @param style 새 기본 스타일.
		 */
		void setDefaultStyle(const PipelineGraphicStyle& style);

		/**
		 * @brief 2D 무한선을 추가한다.
		 * @param line 추가할 2D 선 geometry.
		 */
		void add(const Line<float, 2>& line);

		/**
		 * @brief 2D 선분을 추가한다.
		 * @param lineSegment 추가할 2D 선분 geometry.
		 */
		void add(const LineSegment<float, 2>& lineSegment);

		/**
		 * @brief 닫힌 2D polygon을 추가한다.
		 * @param polygon polygon 꼭짓점 목록. 첫 점을 끝에 반복하지 않는다.
		 */
		void addPolygon(const Polygon2D& polygon);

		/**
		 * @brief 축 정렬 2D 박스를 추가한다.
		 * @param box 추가할 2D 박스 geometry.
		 */
		void add(const Box<float, 2>& box);

		/**
		 * @brief 회전 2D 박스를 추가한다.
		 * @param box 추가할 회전 박스 geometry.
		 */
		void add(const RotatedBox& box);

		/**
		 * @brief 2D 원을 추가한다.
		 * @param sphere 추가할 2D 원 geometry.
		 */
		void add(const Sphere<float, 2>& sphere);

		/**
		 * @brief 2D 타원을 추가한다.
		 * @param ellipse 추가할 2D 타원 geometry.
		 */
		void add(const Ellipse2D& ellipse);

		void add(const Box<float, 3>& box);

		void add(const Sphere<float, 3>& sphere);

		/**
		 * @brief 저장된 2D 선 목록을 반환한다.
		 * @return 2D 선 항목 목록.
		 */
		const std::vector<Line2DItem>& getLines2D() const;

		/**
		 * @brief 저장된 2D 선분 목록을 반환한다.
		 * @return 2D 선분 항목 목록.
		 */
		const std::vector<LineSegment2DItem>& getLineSegments2D() const;

		/**
		 * @brief 저장된 닫힌 2D polygon 목록을 반환한다.
		 * @return 2D polygon 항목 목록.
		 */
		const std::vector<Polygon2DItem>& getPolygons2D() const;

		/**
		 * @brief 저장된 축 정렬 2D 박스 목록을 반환한다.
		 * @return 2D 박스 항목 목록.
		 */
		const std::vector<Box2DItem>& getBoxes2D() const;

		/**
		 * @brief 저장된 회전 2D 박스 목록을 반환한다.
		 * @return 회전 박스 항목 목록.
		 */
		const std::vector<RotatedBox2DItem>& getRotatedBoxes2D() const;

		/**
		 * @brief 저장된 2D 원 목록을 반환한다.
		 * @return 2D 원 항목 목록.
		 */
		const std::vector<Sphere2DItem>& getSpheres2D() const;

		/**
		 * @brief 저장된 2D 타원 목록을 반환한다.
		 * @return 2D 타원 항목 목록.
		 */
		const std::vector<Ellipse2DItem>& getEllipses2D() const;

		const std::vector<Box3DItem>& getBoxes3D() const;

		const std::vector<Sphere3DItem>& getSpheres3D() const;

		/**
		 * @brief 모든 geometry 항목 수를 반환한다.
		 * @return 전체 그래픽 항목 개수.
		 */
		size_t numberOfGraphics() const;

		/**
		 * @brief 그래픽 항목이 비어 있는지 확인한다.
		 * @return 항목이 없으면 true이다.
		 */
		bool empty() const;

		/**
		 * @brief 모든 그래픽 항목을 제거한다.
		 */
		void clear();

	protected:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const
		{
			static_cast<void>(version);
			archive(
				rgMakeNvp2("spaceName", m_spaceName),
				rgMakeNvp2("defaultStyle", m_defaultStyle),
				rgMakeNvp2("lines2D", m_lines2D),
				rgMakeNvp2("lineSegments2D", m_lineSegments2D),
				rgMakeNvp2("boxes2D", m_boxes2D),
				rgMakeNvp2("rotatedBoxes2D", m_rotatedBoxes2D),
				rgMakeNvp2("spheres2D", m_spheres2D),
				rgMakeNvp2("ellipses2D", m_ellipses2D),
				rgMakeNvp2("boxes3D", m_boxes3D),
				rgMakeNvp2("spheres3D", m_spheres3D));
			if (version >= 1)
				archive(rgMakeNvp2("polygons2D", m_polygons2D));
		}

		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			static_cast<void>(version);
			archive(
				rgMakeNvp2("spaceName", m_spaceName),
				rgMakeNvp2("defaultStyle", m_defaultStyle),
				rgMakeNvp2("lines2D", m_lines2D),
				rgMakeNvp2("lineSegments2D", m_lineSegments2D),
				rgMakeNvp2("boxes2D", m_boxes2D),
				rgMakeNvp2("rotatedBoxes2D", m_rotatedBoxes2D),
				rgMakeNvp2("spheres2D", m_spheres2D),
				rgMakeNvp2("ellipses2D", m_ellipses2D),
				rgMakeNvp2("boxes3D", m_boxes3D),
				rgMakeNvp2("spheres3D", m_spheres3D));
			if (version >= 1)
				archive(rgMakeNvp2("polygons2D", m_polygons2D));
			modified();
		}

		PipelineGraphicDataObject();

	private:
		String m_spaceName;
		PipelineGraphicStyle m_defaultStyle;
		std::vector<Line2DItem> m_lines2D;
		std::vector<LineSegment2DItem> m_lineSegments2D;
		std::vector<Polygon2DItem> m_polygons2D;
		std::vector<Box2DItem> m_boxes2D;
		std::vector<RotatedBox2DItem> m_rotatedBoxes2D;
		std::vector<Sphere2DItem> m_spheres2D;
		std::vector<Ellipse2DItem> m_ellipses2D;
		std::vector<Box3DItem> m_boxes3D;
		std::vector<Sphere3DItem> m_spheres3D;
	};
}

rgRegisterSerializableClass(rg::PipelineGraphicDataObject, rg::Object, 1);
