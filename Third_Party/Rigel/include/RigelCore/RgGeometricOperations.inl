#pragma once
#ifndef __RG_GEOMETRIC_OPERATION_IMPL__
#define __RG_GEOMETRIC_OPERATION_IMPL__




namespace rg
{
	template <typename T>
	_DEV_HOST_DEVICE_ float perimeter(const Sphere<T, 2>& circle) { return pi * circle.radius * 2; }

	template <typename T>
	_DEV_HOST_DEVICE_ Point<T, 2> rotate(const Point<T, 2>& center, const Point<T, 2>& p, double angleInRad)
	{
		const double sin_val = sin(angleInRad);
		const double cos_val = cos(angleInRad);

		const double x = double(p[0] - center[0]);
		const double y = double(p[1] - center[1]);

		return Point<T, 2>({
			T((x * cos_val) - (y * sin_val) + center[0]),
			T((y * cos_val) + (x * sin_val) + center[1]) });
	}

	template <typename T>
	_DEV_HOST_DEVICE_ Point<T, 2> rotate(const Point<T, 2>& center, const Point<T, 2>& p, float angleInRad)
	{
		const float sin_val = sinf(angleInRad);
		const float cos_val = cosf(angleInRad);

		const float x = float(p[0] - center[0]);
		const float y = float(p[1] - center[1]);

		return Point<T, 2>({
			T((x * cos_val) - (y * sin_val) + center[0]),
			T((y * cos_val) + (x * sin_val) + center[1]) });
	}


	template <typename T>
	_DEV_HOST_DEVICE_ void rotate(const Point<T, 2>& center, const Point<T, 2>& p, double angleInRad, Point<T, 2>& out)
	{
		const double sin_val = sin(angleInRad);
		const double cos_val = cos(angleInRad);

		const double x = double(p[0] - center[0]);
		const double y = double(p[1] - center[1]);

		out[0] = (x * cos_val) - (y * sin_val) + center[0];
		out[1] = (y * cos_val) + (x * sin_val) + center[1];
	}



	template <typename T>
	_DEV_HOST_DEVICE_ void rotate(const Point<T, 2>& center, const Point<T, 2>& p, float angleInRad, Point<T, 2>& out)
	{
		const float sin_val = sinf(angleInRad);
		const float cos_val = cosf(angleInRad);

		const float x = float(p[0] - center[0]);
		const float y = float(p[1] - center[1]);

		out[0] = (x * cos_val) - (y * sin_val) + center[0];
		out[1] = (y * cos_val) + (x * sin_val) + center[1];
	}


	template <typename T>
	_DEV_HOST_DEVICE_ float surface_area(const Sphere<T, 3>& sphere) { return 4 * pi * sphere.radius * sphere.radius; }

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Sphere<T, 2>& circle) { return pi * circle.radius * circle.radius; }

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Box<T, 2>& box) { return abs((box.m_max[0] - box.m_min[0]) * (box.m_max[1] - box.m_min[1])); }

	template <typename T>
	_DEV_HOST_DEVICE_ float area(const Point<T, 2>* polygon, uint NumPoint)
	{
		if (NumPoint < 3)
			return 0.0f;

		float area = 0.0f;
		const size_t NumPoints = NumPoint;
		for (size_t i = 0; i < NumPoints; i++)
		{
			const size_t next_id = (i + 1) % NumPoints;
			const Point<T, 2>& pt1 = polygon[i];
			const Point<T, 2>& pt2 = polygon[next_id];
			area += float(pt1[0] * pt2[1] - pt2[0] * pt1[1]);
		}
		return fabs(area*0.5f);
	}

	template <typename T>
	_DEV_HOST_DEVICE_ float volume(const Sphere<T, 3>& sphere) { return 4 / 3.0f * pi * sphere.radius * sphere.radius * sphere.radius; }

	template <typename T>
	_DEV_HOST_DEVICE_ float volume(const Box<T, 3>& box) { return abs((box.m_max[0] - box.m_min[0]) * (box.m_max[1] - box.m_min[1]) * (box.m_max[2] - box.m_min[2])); }

	template <typename T>
	_DEV_HOST_DEVICE_ const Point<float, 2> centroid(const Point<T, 2>* polygon, uint NumOfPoints)
	{
		using InputPointType = Point<T, 2>;
		using OutputPointType = Point<float, 2>;

		if (1 == NumOfPoints)	return polygon[0];
		if (2 == NumOfPoints)	return (polygon[0] + polygon[1]) * 0.5f;

		OutputPointType center;
		float area = 0.0f;
		for (size_t i = 0; i < NumOfPoints; i++)
		{
			const uint next_id = (i + 1) % NumOfPoints;
			const InputPointType& pt1 = polygon[i];
			const InputPointType& pt2 = polygon[next_id];
			center[0] += float((pt1[0] + pt2[0])*(pt1[0] * pt2[1] - pt2[0] * pt1[1]));
			center[1] += float((pt1[1] + pt2[1])*(pt1[0] * pt2[1] - pt2[0] * pt1[1]));
			area += float(pt1[0] * pt2[1] - pt2[0] * pt1[1]);
		}
		return center / (3.0f * area);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ bool parallel(const LineSegment<T, Dim>& line1, const LineSegment<T, Dim>& line2)
	{
		const typename LineSegment<T, Dim>::VectorType v1 = line1.pt1 - line1.pt2;
		const typename LineSegment<T, Dim>::VectorType v2 = line2.pt1 - line2.pt2;
		return sqr(dot(v1, v2)) == dot(v1, v1)*dot(v2, v2);
	}

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool perpendicular(const LineSegment<T, Dim>& segment1, const LineSegment<T, Dim>& segment2)
	{
		return dot(segment1.pt1 - segment1.pt2, segment2.pt1 - segment2.pt2) == (0.0f);
	}



	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const LineSegment<T, D>& segment1, const LineSegment<T, D>& segment2, const T& fuzzy)
	{
		return is_equal(distance(segment1, segment2), fuzzy);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Line<T, D>& line1, const Line<T, D>& line2, const T& fuzzy)
	{
		return is_equal(distance(line1, line2), fuzzy);
	}

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool intersect(const LineSegment<T, Dim>& segment, const Box<T, Dim>& box, T EPSILON)
	{
		Vector<T, Dim> d = (segment.pt2 - segment.pt1) * 0.5f;
		Vector<T, Dim> e = (box.m_max - box.m_min) * 0.5f;
		Vector<T, Dim> c = segment.pt1 + d - (box.m_min + box.m_max) * 0.5f;
		Vector<T, Dim> ad = d.Absolute(); // Returns same vector with all components positive

		if (fabsf(c[0]) > e[0] + ad[0])
			return false;
		if (fabsf(c[1]) > e[1] + ad[1])
			return false;
		if (fabsf(c[2]) > e[2] + ad[2])
			return false;
		if (fabsf(d[1] * c[2] - d[2] * c[1]) > e[1] * ad[2] + e[2] * ad[1] + EPSILON)
			return false;
		if (fabsf(d[2] * c[0] - d[0] * c[2]) > e[2] * ad[0] + e[0] * ad[2] + EPSILON)
			return false;
		if (fabsf(d[0] * c[1] - d[1] * c[0]) > e[0] * ad[1] + e[1] * ad[0] + EPSILON)
			return false;
		return true;
	}

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool intersect(const LineSegment<T, Dim>& segment, const Box<T, Dim>& box, T t[], T epsilon)
	{
		auto O = segment.pt1;
		auto D = segment.pt2;
		auto min = box.m_min;
		auto max = box.m_max;

		Vector<T, Dim> C = (min + max) * (T)0.5;
		Vector<T, Dim> e = (max - min) * (T)0.5;
		int parallel = 0;
		bool found = false;
		Vector<T, Dim> d = C - O;

		for (int i = 0; i < Dim; ++i)
		{
			if (abs(D) < epsilon)
				parallel |= 1 << i;
			else
			{
				T es = (D > (T)0.0) ? e : -e;
				T invDi = (T)1.0 / D;

				if (!found)
				{
					t[0] = (d - es) * invDi;
					t[1] = (d + es) * invDi;
					found = true;
				}
				else
				{
					T s = (d - es) * invDi;
					if (s > t[0])
						t[0] = s;
					s = (d + es) * invDi;
					if (s < t[1])
						t[1] = s;
					if (t[0] > t[1])
						return false;
				}
			}
		}
		if (parallel)
			for (int i = 0; i < Dim; ++i)
				if (parallel & (1 << i))
					if (abs(d - t[0] * D) > e || abs(d - t[1] * D) > e)
						return false;
		return true;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const LineSegment<T, D>& segment1, const LineSegment<T, D>& segment2, const T& fuzzy)
	{
		const Vector<T, D> u = segment1[1] - segment1[0];
		const Vector<T, D> v = segment2[1] - segment2[0];
		const Vector<T, D> w = segment1[0] - segment2[0];

		const T a = dot(u, u);
		const T b = dot(u, v);
		const T c = dot(v, v);
		const T d = dot(u, w);
		const T e = dot(v, w);

		const T dt = a * c - b * b;

		T sd = dt;
		T td = dt;
		T sn = T(0.0);
		T tn = T(0.0);

		if (is_equal(dt, T(0.0)))
		{
			sn = T(0.0);
			sd = T(1.00);
			tn = e;
			td = c;
		}
		else
		{
			sn = (b * e - c * d);
			tn = (a * e - b * d);
			if (sn < T(0.0))
			{
				sn = T(0.0);
				tn = e;
				td = c;
			}
			else if (sn > sd)
			{
				sn = sd;
				tn = e + b;
				td = c;
			}
		}

		if (tn < T(0.0))
		{
			tn = T(0.0);
			if (-d < T(0.0))
				sn = T(0.0);
			else if (-d > a)
				sn = sd;
			else
			{
				sn = -d;
				sd = a;
			}
		}
		else if (tn > td)
		{
			tn = td;
			if ((-d + b) < T(0.0))
				sn = T(0.0);
			else if ((-d + b) > a)
				sn = sd;
			else
			{
				sn = (-d + b);
				sd = a;
			}
		}

		T sc = T(0.0);
		T tc = T(0.0);

		if (is_equal(sn, T(0.0)))
			sc = T(0.0);
		else
			sc = sn / sd;

		if (is_equal(tn, T(0.0)))
			tc = T(0.0);
		else
			tc = tn / td;

		const Vector<T, D> dv = w + (sc * u) - (tc * v);

		if (less_than_or_equal(dot(dv, dv), sqr(fuzzy)))
		{
			return ((segment1[0] + (sc * u)) + (segment2[0] + (tc * v))) * T(0.5);
		}
		else
		{
			return positive_infinite_point<T, D>();
		}
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const Line<T, D>& line1, const Line<T, D>& line2, const T& fuzzy)
	{
		const Vector<T, D> u = line1.pt2 - line1.pt1;
		const Vector<T, D> v = line2.pt2 - line2.pt1;
		const Vector<T, D> w = line1.pt1 - line2.pt1;

		const T a = dot(u, u);
		const T b = dot(u, v);
		const T c = dot(v, v);
		const T d = dot(u, w);
		const T e = dot(v, w);

		const T dt = a * c - b * b;

		T sc = T(0.0);
		T tc = T(0.0);

		if (is_equal(dt, T(0.0)))
		{
			sc = T(0.0);

			if (b > c)
				tc = d / b;
			else
				tc = e / c;
		}
		else
		{
			sc = (b * e - c * d) / dt;
			tc = (a * e - b * d) / dt;
		}

		const Vector<T, D> dv = w + (sc * u) - (tc * v);

		if (true == less_than_or_equal(dot(dv, dv), sqr(fuzzy)))
		{
			return ((line1.pt1 + (sc * u)) + (line2.pt1 + (tc * v))) * T(0.5f);
		}
		else
		{
			return positive_infinite_point<T, D>();
		}
	}

	template <typename T>
	_DEV_HOST_DEVICE_ bool pointInPolygon(const Point<T, 2>* polygon, uint NumPoint, const Point<T, 2>& pt)
	{
		bool inside = false;
		for (size_t i = 0, j = NumPoint - 1; i < NumPoint; j = i++)
		{
			const Point<T, 2> &pt1 = polygon[i];
			const Point<T, 2> &pt2 = polygon[j];
			if (((pt1[1] > pt[1]) != (pt2[1] > pt[1])) && (pt[0] < (pt2[0] - pt1[0])*(pt[1] - pt1[1]) / (pt2[1] - pt1[1]) + pt1[0]))
				inside = !inside;
		}
		return inside;
	}


	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Vector<T, Dim>& p1, const Vector<T, Dim>& p2)
	{
		float dist = 0.0f;
		for (int i = 0; i < Dim; i++)
			dist += float((p1.m[i] - p2.m[i])*(p1.m[i] - p2.m[i]));
		return dist;
	}


	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<T, Dim>& p1, const Point<T, Dim>& p2)
	{
		float dist = 0.0f;
		for (int i = 0; i < Dim; i++)
			dist += float((p1.m[i] - p2.m[i])*(p1.m[i] - p2.m[i]));
		return dist;
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const LineSegment<T, Dim>& segment)
	{
		return distanceSquared(closestPointOnSegmentFromPoint(segment, point), point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const Line<T, Dim>& line)
	{
		return distanceSquared(closestPointOnLineFromPoint(line, point), point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distanceSquared(const Point<float, Dim>& point, const Ray<T, Dim>& ray)
	{
		return distanceSquared(closestPointOnRayFromPoint(ray, point), point);
	}

	template <typename T, unsigned int D>
	_DEV_HOST_DEVICE_ float distanceSquared(const LineSegment<T, D>& segment1, const LineSegment<T, D>& segment2)
	{
		const Vector<T, D> u = segment1.pt2 - segment1.pt1;
		const Vector<T, D> v = segment2.pt2 - segment2.pt1;
		const Vector<T, D> w = segment1.pt1 - segment2.pt1;

		const T a = dot(u, u);
		const T b = dot(u, v);
		const T c = dot(v, v);
		const T d = dot(u, w);
		const T e = dot(v, w);

		const T dt = a * c - b * b;

		T sd = dt;
		T td = dt;
		T sn = T(0.0);
		T tn = T(0.0);

		if (is_equal(dt, T(0.0)))
		{
			sn = T(0.0);
			sd = T(1.0);
			tn = e;
			td = c;
		}
		else
		{
			sn = (b * e - c * d);
			tn = (a * e - b * d);

			if (sn < T(0.0))
			{
				sn = T(0.0);
				tn = e;
				td = c;
			}
			else if (sn > sd)
			{
				sn = sd;
				tn = e + b;
				td = c;
			}
		}

		if (tn < T(0.0))
		{
			tn = T(0.0);

			if (-d < T(0.0))
				sn = T(0.0);
			else if (-d > a)
				sn = sd;
			else
			{
				sn = -d;
				sd = a;
			}
		}
		else if (tn > td)
		{
			tn = td;

			if ((-d + b) < T(0.0))
				sn = T(0.0);
			else if ((-d + b) > a)
				sn = sd;
			else
			{
				sn = (-d + b);
				sd = a;
			}
		}

		T sc = T(0.0);
		T tc = T(0.0);

		if (is_equal(sn, T(0.0)))
			sc = T(0.0);
		else
			sc = sn / sd;

		if (is_equal(tn, T(0.0)))
			tc = T(0.0);
		else
			tc = tn / td;

		const Vector<T, D> dv = w + (sc * u) - (tc * v);
		return dot(dv, dv);
	}

	template <typename T, unsigned int D>
	_DEV_HOST_DEVICE_ float distanceSquared(const Line<T, D>& line1, const Line<T, D>& line2)
	{
		const Vector<T, D> u = line1.pt2 - line1.pt1;
		const Vector<T, D> v = line2.pt2 - line2.pt1;
		const Vector<T, D> w = line1.pt1 - line2.pt1;

		const T a = dot(u, u);
		const T b = dot(u, v);
		const T c = dot(v, v);
		const T d = dot(u, w);
		const T e = dot(v, w);

		const T dt = a * c - b * b;

		T sc = T(0.0);
		T tc = T(0.0);

		if (is_equal(dt, T(0.0)))
		{
			sc = T(0.0);

			if (b > c)
				tc = d / b;
			else
				tc = e / c;
		}
		else
		{
			sc = (b * e - c * d) / dt;
			tc = (a * e - b * d) / dt;
		}

		const Vector<T, D> dv = w + (sc * u) - (tc * v);

		return dot(dv, dv);
	}


	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Vector<T, Dim>& p1, const Vector<T, Dim>& p2)
	{
		float dist = 0.0f;
		for (int i = 0; i < Dim; i++)
			dist += float((p1.m[i] - p2.m[i])*(p1.m[i] - p2.m[i]));
		return ::sqrt(dist);
	}


	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<T, Dim>& p1, const Point<T, Dim>& p2)
	{
		float dist = 0.0f;
		for (int i = 0; i < Dim; i++)
			dist += float((p1.m[i] - p2.m[i])*(p1.m[i] - p2.m[i]));
		return ::sqrt(dist);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const LineSegment<T, Dim>& segment)
	{
		return distance(closestPointOnSegmentFromPoint(segment, point), point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const Line<T, Dim>& line)
	{
		return distance(closestPointOnLineFromPoint(line, point), point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<float, Dim>& point, const Ray<T, Dim>& ray)
	{
		return distance(closestPointOnRayFromPoint(ray, point), point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Ray<T, Dim>& ray, const Point<float, Dim>& point)
	{
		return distance(point, ray);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const LineSegment<T, Dim>& segment1, const LineSegment<T, Dim>& segment2)
	{
		return ::sqrt(distanceSquared(segment1, segment2));
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Line<T, Dim>& line1, const Line<T, Dim>& line2)
	{
		return ::sqrt(distanceSquared(line1, line2));
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float signedDistance(const Point<T, Dim>& point, const Plane<T, Dim>& plane)
	{
		return plane.signedDistance(point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float signedDistance(const Plane<T, Dim>& plane, const Point<T, Dim>& point)
	{
		return plane.signedDistance(point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Point<T, Dim>& point, const Plane<T, Dim>& plane)
	{
		return plane.distance(point);
	}

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ float distance(const Plane<T, Dim>& plane, const Point<T, Dim>& point)
	{
		return plane.distance(point);
	}



	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T manhattan_distance(const Point<T, D>& point1, const Point<T, D>& point2)
	{
		T sum = T(0.0);

		for (uint i = 0; i < D; ++i)
		{
			sum += abs(point1[i] - point2[i]);
		}

		return sum;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T chebyshev_distance(const Point<T, D>& point1, const Point<T, D>& point2)
	{
		T max_diff = abs(point1[0] - point2[0]);

		for (uint i = 1; i < D; ++i)
		{
			max_diff = max(max_diff, abs(point1[i] - point2[i]));
		}

		return max_diff;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ T inverse_chebyshev_distance(const Point<T, D>& point1, const Point<T, D>& point2)
	{
		T min_diff = abs(point1[0] - point2[0]);

		for (uint i = 1; i < D; ++i)
		{
			min_diff = min(min_diff, abs(point1[i] - point2[i]));
		}

		return min_diff;
	}




	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool is_equal(const Point<T, D>& point1, const Point<T, D>& point2, const T& epsilon)
	{
		for (uint i = 0; i < D; ++i) {
			if (!is_equal(point1[i], point2[i], epsilon))
			{
				return false;
			}
		}
		return true;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool is_equal(const Point<T, D>& point1, const Point<T, D>& point2)
	{
		for (uint i = 0; i < D; ++i)
		{
			if (!is_equal(point1[i], point2[i], T(Epsilon)))
			{
				return false;
			}
		}
		return true;
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool not_equal(const Point<T, D>& point1, const Point<T, D>& point2, const T& epsilon)
	{
		return !is_equal(point1, point2, epsilon);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool not_equal(const Point<T, D>& point1, const Point<T, D>& point2)
	{
		return !is_equal(point1, point2);
	}




	template <typename T, uint D>
	_DEV_HOST_DEVICE_ LineSegment<T, D> project_onto_axis(const Point<T, D>& point, const Line<T, D>& axis)
	{
		Point<T, D> _point = closest_point_on_line_from_point(axis, point);
		return LineSegment<T, D>(_point, _point);
	}





	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnSegmentFromPoint(const LineSegment<T, D>& segment, const Point<T, D>& point)
	{
		const Vector<T, D> v1 = segment.pt2 - segment.pt1;
		const Vector<T, D> v2 = point - segment.pt1;
		const T c1 = dot(v1, v2);
		if (c1 <= T(0.0))
			return segment.pt1;

		const T c2 = dot(v1, v1);

		if (c2 <= c1)
			return segment.pt2;

		const T ratio = c1 / c2;
		Point<T, D> _point;
		for (uint i = 0; i < D; ++i)
			_point[i] = segment.pt1[i] + ratio * v1[i];

		return _point;
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnLineFromPoint(const Line<T, D>& line, const Point<T, D>& point)
	{
		const Vector<T, D> v1 = line.pt2 - line.pt1;
		const Vector<T, D> v2 = point - line.pt1;

		const T c1 = dot(v1, v2);
		const T c2 = dot(v1, v1);
		const T ratio = c1 / c2;
		Point<T, D> _point;

		for (uint i = 0; i < D; ++i)
			_point[i] = line.pt1[i] + ratio * v1[i];
		return _point;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnRayFromPoint(const Ray<T, D>& ray, const Point<T, D>& point)
	{
		const T c2 = dot(ray.direction, ray.direction);
		if (is_equal(c2, T(0.0)))
			return ray.origin;

		const Vector<T, D> v = point - ray.origin;
		const T c1 = dot(ray.direction, v);
		if (c1 <= T(0.0))
			return ray.origin;

		const T ratio = c1 / c2;
		Point<T, D> closest;
		for (uint i = 0; i < D; ++i)
			closest[i] = ray.origin[i] + ratio * ray.direction[i];
		return closest;
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnSphereFromPoint(const Sphere<T, D>& sphere, const Point<T, D>& point)
	{
		return sphere.center + sphere.radius / distance(sphere.center, point) * (point - sphere.center);
	}


	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnPlaneFromPoint(const Plane<T, D>& plane, const Point<T, D>& point)
	{
		return plane.project(point);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool parallel(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon)
	{
		return is_equal(T(dot(ray.direction, plane.normal)), T(0), epsilon);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon)
	{
		Point<T, D> intersection;
		T rayParameter = T(0);
		return intersect(ray, plane, intersection, rayParameter, epsilon);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, Point<T, D>& intersection, const T& epsilon)
	{
		T rayParameter = T(0);
		return intersect(ray, plane, intersection, rayParameter, epsilon);
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool intersect(const Ray<T, D>& ray, const Plane<T, D>& plane, Point<T, D>& intersection, T& rayParameter, const T& epsilon)
	{
		static_assert(std::is_floating_point<T>::value, "dot product requires floating-point types (float or double).");
		const T denominator = dot(plane.normal, ray.direction);
		const T numerator = dot(plane.normal, plane.point - ray.origin);

		if (is_equal(T(denominator), T(0), epsilon))
		{
			if (plane.contains(ray.origin, epsilon))
			{
				rayParameter = T(0);
				intersection = ray.origin;
				return true;
			}

			return false;
		}

		const T param = numerator / denominator;
		if (param < -epsilon)
			return false;

		rayParameter = T(param);
		intersection = ray.origin + ray.direction * rayParameter;
		return true;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> intersection_point(const Ray<T, D>& ray, const Plane<T, D>& plane, const T& epsilon)
	{
		Point<T, D> intersection = positive_infinite_point<T, D>();
		T rayParameter = T(0);
		if (intersect(ray, plane, intersection, rayParameter, epsilon))
			return intersection;
		return intersection;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> closestPointOnBoxFromPoint(const Box<T, D>& box, const Point<T, D>& point)
	{
		Point<T, D> _point = point;

		for (uint i = 0; i < D; ++i)
		{
			const T max_v = max(box[0][i], box[1][i]);
			const T min_v = min(box[0][i], box[1][i]);

			if (_point[i] < min_v)
			{
				_point[i] = min_v;
			}
			else if (_point[i] > max_v)
			{
				_point[i] = max_v;
			}
		}
		return _point;
	}





	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> positive_infinite_point()
	{
		Point<T, D> _point;
		for (uint i = 0; i < D; ++i)
			_point[i] = +infinity<T>();
		return _point;
	}

	template <typename T, uint D>
	_DEV_HOST_DEVICE_ Point<T, D> negative_infinite_point()
	{
		Point<T, D> _point;
		for (uint i = 0; i < D; ++i)
			_point[i] = -infinity<T>();
		return _point;
	}



	template <typename T, uint D>
	_DEV_HOST_DEVICE_ bool ensurePointInBox(const Box<T, D>& bbox, Point<T, D>& pt)
	{
		bool modified = false;
		for (uint i = 0; i < D; i++)
		{
			if (pt[i] < bbox.m_min[i])
			{
				pt[i] = bbox.m_min[i];
				modified = true;
			}

			if (pt[i] > bbox.m_max[i])
			{
				pt[i] = bbox.m_max[i];
				modified = true;
			}
		}
		return modified;
	}
}

#endif
