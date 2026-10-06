#pragma once
#include "RgMath.hpp"
#include "RgPoint.hpp"
#include "RgVectorOperations.hpp"
#include "RgLineSegment.hpp"
#include "RgLine.hpp"
#include "RgRay.hpp"
#include "RgSphere.hpp"
#include "RgBox.hpp"
#include "RgPlane.hpp"

#ifndef __SUPPORT_GPU__
#include "RgRotatedBox.hpp"
#endif



namespace rg
{
	template <typename T>
	_DEV_HOST_DEVICE_ float perimeter(const Sphere<T, 2>& circle);

	template <typename T>
	_DEV_HOST_DEVICE_ Point<T, 2> rotate(const Point<T, 2>& center, const Point<T, 2>& p, float angleInRad);

	template <typename T>
	_DEV_HOST_DEVICE_ void rotate(const Point<T, 2>& center, const Point<T, 2>& p, float angleInRad, Point<T, 2>& out);
	
	template <typename T>
	_DEV_HOST_DEVICE_ float surface_area(const Sphere<T, 3>& sphere);

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Sphere<T, 2>& circle);

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Box<T, 2>& box);

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Point<T, 2>* polygon, uint NumPoint);

	template <typename T>
	_DEV_HOST_DEVICE_ float volume(const Sphere<T, 3>& circle);

	template <typename T>
	_DEV_HOST_DEVICE_ float volume(const Box<T, 3>& box);



	template <typename T>
	_DEV_HOST_DEVICE_ const Point<float, 2> centroid(const Point<T, 2>* polygon, uint NumPoint);
	
	

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ bool parallel(const LineSegment<T, Dim>& line1, const LineSegment<T, Dim>& line2);

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool perpendicular(const LineSegment<T, Dim>& segment1, const LineSegment<T, Dim>& segment2);


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const LineSegment<T, D>& segment1, const LineSegment<T, D>& segment2, const T& fuzzy = T(0.0));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Line<T, D>& line1, const Line<T, D>& line2, const T& fuzzy = T(0.0));

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool intersect(const LineSegment<T, Dim>& segment, const Box<T, Dim>& box, T t[], T epsilon);
	

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const LineSegment<T, D>& segment1, const LineSegment<T, D>& segment2, const T& fuzzy = T(0.0));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const Line<T, D>& line1, const Line<T, D>& line2, const T& fuzzy = T(0.0));




	template <typename T>
	_DEV_HOST_DEVICE_ bool pointInPolygon(const Point<T, 2>* polygon, uint NumPoint, const Point<T, 2>& point);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Vector<T, Dim>& p1, const Vector<T, Dim>& p2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<T, Dim>& p1, const Point<T, Dim>& p2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const LineSegment<T, Dim>& segment);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const Line<T, Dim>& line);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const Ray<T, Dim>& ray);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const LineSegment<T, Dim>& segment1, const LineSegment<T, Dim>& segment2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Line<T, Dim>& line1, const Line<T, Dim>& line2);
	

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Vector<T, Dim>& p1, const Vector<T, Dim>& p2);
	
	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<T, Dim>& p1, const Point<T, Dim>& p2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const LineSegment<T, Dim>& segment);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const Line<T, Dim>& line);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const Ray<T, Dim>& ray);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Ray<T, Dim>& ray, const Point<float, Dim>& point);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const LineSegment<T, Dim>& segment1, const LineSegment<T, Dim>& segment2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Line<T, Dim>& line1, const Line<T, Dim>& line2);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float signedDistance(const Point<T, Dim>& point, const Plane<T, Dim>& plane);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float signedDistance(const Plane<T, Dim>& plane, const Point<T, Dim>& point);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<T, Dim>& point, const Plane<T, Dim>& plane);

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Plane<T, Dim>& plane, const Point<T, Dim>& point);

	

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T manhattan_distance(const Point<T, D>& point1, const Point<T, D>& point2);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T chebyshev_distance(const Point<T, D>& point1, const Point<T, D>& point2);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T inverse_chebyshev_distance(const Point<T, D>& point1, const Point<T, D>& point2);




	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnSegmentFromPoint(const LineSegment<T, D>& segment, const Point<T, D>& point);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnLineFromPoint(const Line<T, D>& line, const Point<T, D>& point);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnRayFromPoint(const Ray<T, D>& ray, const Point<T, D>& point);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnSphereFromPoint(const Sphere<T, D>& sphere, const Point<T, D>& point);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnPlaneFromPoint(const Plane<T, D>& plane, const Point<T, D>& point);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool parallel(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon = T(Epsilon));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon = T(Epsilon));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, Point<T, D>& intersection, const T& epsilon = T(Epsilon));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, Point<T, D>& intersection, T& rayParameter, const T& epsilon = T(Epsilon));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon = T(Epsilon));

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnBoxFromPoint(const Box<T, D>& box, const Point<T, D>& point);


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ LineSegment<T, D> project_onto_axis(const Point<T, D>& point, const Line<T, D>& axis);





	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool is_equal(const Point<T, D>& point1, const Point<T, D>& point2, const T& epsilon);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool is_equal(const Point<T, D>& point1, const Point<T, D>& point2);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool not_equal(const Point<T, D>& point1, const Point<T, D>& point2, const T& epsilon);

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool not_equal(const Point<T, D>& point1, const Point<T, D>& point2);



	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> positive_infinite_point();

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> negative_infinite_point();



	_DEV_HOST_DEVICE_ float angle(const Point<float, 2>& p1, const Point<float, 2>& p2, const Point<float, 2>& p3)
	{
		if (p2 == p1 || p2 == p3)	// p1 , p3 는 같아도 무방 : 0도
			return 0.0f;

		float angle1 = atan2((p2[1] - p1[1]), (p2[0] - p1[0]));
		float angle2 = atan2((p2[1] - p3[1]), (p2[0] - p3[0]));
		float angle = angle2 - angle1;
		if (angle < -pi)
			angle += (pi * 2);
		if (angle > pi)
			angle -= (pi * 2);
		return angle;
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool ensurePointInBox(const Box<T, D>& bbox, Point<T, D>& pt);



	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Box<T, D> boundingRect(const Point<T, D>* pts, uint numPts)
	{
		if (numPts == 0)
			return Box<T, D>();

		Box<T, D> bbox(pts[0], pts[0]);
		for (uint i = 1; i < numPts; i++)
		{
			for (uint d = 0; d < D; d++) {
				const T cur_val = pts[i][d];
				bbox.m_min[d] = bbox.m_min[d] < cur_val ? bbox.m_min[d] : cur_val;
				bbox.m_max[d] = bbox.m_max[d] > cur_val ? bbox.m_max[d] : cur_val;
			}
		}
		return bbox;
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ float perimeter(const Point<T, D>* pts, uint numPts, bool closed)
	{
		if (numPts <= 1)
			return 0.0f;

		float peri = 0.0f;

		for (uint i = 0; i < numPts - 1; i++)
		{
			float dx = float(pts[i + 1][0] - pts[i][0]);
			float dy = float(pts[i + 1][1] - pts[i][1]);
			peri += ::sqrt(dx*dx + dy*dy);
		}
		if(closed == true)
		{ 
			float dx = float(pts[numPts - 1][0] - pts[0][0]);
			float dy = float(pts[numPts - 1][1] - pts[0][1]);
			peri += ::sqrt(dx*dx + dy*dy);
		}
		return peri;
	}



#ifndef __SUPPORT_GPU__
	template <typename T, uint D>
	rg::Box<T, D> boundingRect(const std::vector<Point<T, D >> &pts) { return boundingRect(&pts[0], (uint)pts.size()); }

	template <typename T, uint D>
	float perimeter(const std::vector<Point<T, D>>& pts, bool closed) { return rg::perimeter(&pts[0], (uint)pts.size(), closed); }


	RIGELCORE_API std::vector<RgPoint2i> approximatePoly(const std::vector<RgPoint2i>& pts, float epsilon, bool closed);
	RIGELCORE_API std::vector<RgPoint2f> approximatePoly(const std::vector<RgPoint2f>& pts, float epsilon, bool closed);

	RIGELCORE_API rg::RotatedBox minAreaRect(const std::vector<RgPoint2i>& points);
	RIGELCORE_API rg::RotatedBox minAreaRect(const std::vector<RgPoint2f>& points);

	RIGELCORE_API rg::Sphere<float, 2> minEnclosingCircle(const std::vector<RgPoint2i>& points);
	RIGELCORE_API rg::Sphere<float, 2> minEnclosingCircle(const std::vector<RgPoint2f>& points);

	RIGELCORE_API std::vector<RgPoint2i> convexHull(const std::vector<RgPoint2i>& points, bool clockwise);
	RIGELCORE_API std::vector<RgPoint2f> convexHull(const std::vector<RgPoint2f>& points, bool clockwise);

	RIGELCORE_API bool isConvex(const std::vector<RgPoint2i>& points);
	RIGELCORE_API bool isConvex(const std::vector<RgPoint2f>& points);
#endif
}

#include "RgGeometricOperations.inl"
