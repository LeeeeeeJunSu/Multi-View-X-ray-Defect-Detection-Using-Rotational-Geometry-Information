#pragma once
#include "RgLine.hpp"
#include "RgLineSegment.hpp"
#include "RgPoint.hpp"
#include "RgVector.hpp"
#include "RgVectorOperations.hpp"

namespace rg
{
	template <typename T, uint Dim>
	struct LineEquation;

	template <typename T>
	struct LineEquation<T, 2>
	{
	public:
		using Self = LineEquation<T, 2>;
		static const uint Dimension = 2;
		static constexpr T Epsilon = static_cast<T>(1e-12);
		
		using PointType = Point<T, 2>;
		using VectorType = Vector<T, 2>;
		using LineType = Line<T, 2>;
		using LineSegmentType = LineSegment<T, 2>;

		T a = 0; // coefficient of x
		T b = 0; // coefficient of y
		T c = 0; // constant term

	public:
		_DEV_HOST_DEVICE_ LineEquation() {}

		_DEV_HOST_DEVICE_ LineEquation(T _a, T _b, T _c) : a(_a), b(_b), c(_c) {}

		_DEV_HOST_DEVICE_ LineEquation(const PointType& pt1, const PointType& pt2)
		{
			if (std::fabs(pt1[0] - pt2[0]) < Epsilon &&
				std::fabs(pt1[1] - pt2[1]) < Epsilon) {
				a = b = c = std::numeric_limits<T>::quiet_NaN();
				return;
			}
			a = (pt1[1] - pt2[1]);
			b = (pt2[0] - pt1[0]);
			c = (pt1[0] * pt2[1] - pt2[0] * pt1[1]);
			normalize();
		}

		_DEV_HOST_DEVICE_ LineEquation(const PointType& pt, const VectorType& v) : LineEquation(pt, pt + v) {}

		_DEV_HOST_DEVICE_ LineEquation(const LineType& line) : LineEquation(line.pt1, line.pt2) {}

		_DEV_HOST_DEVICE_ LineEquation(const LineSegmentType& line) : LineEquation(line.pt1, line.pt2) {}

		_DEV_HOST_DEVICE_ void normalize()
		{
			T norm = std::sqrt(a * a + b * b);
			if (norm < Epsilon)
				return;
			a /= norm; b /= norm; c /= norm;
		}

		_DEV_HOST_DEVICE_ T eval(T x, T y) const
		{
			return a * x + b * y + c;
		}

		_DEV_HOST_DEVICE_ T distance(const PointType& pt) const
		{
			T norm = std::sqrt(a * a + b * b);
			if (norm < Epsilon)
				return std::numeric_limits<T>::quiet_NaN();

			T d = eval(pt[0], pt[1]) / norm;
			return std::fabs(d);
		}

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt, T tol = static_cast<T>(1e-6)) const
		{
			T d = distance(pt);
			return d <= tol;
		}

		_DEV_HOST_DEVICE_ PointType intersection(const Self& rhs) const
		{
			T a1 = this->a, b1 = this->b, c1 = this->c;
			T a2 = rhs.a, b2 = rhs.b, c2 = rhs.c;
			T det = a1 * b2 - a2 * b1;

			T x, y;
			if (std::fabs(det) < static_cast<T>(1e-12)) {
				x = std::numeric_limits<T>::quiet_NaN();
				y = std::numeric_limits<T>::quiet_NaN();
			}
			else {
				x = (b1 * c2 - b2 * c1) / det;
				y = (c1 * a2 - c2 * a1) / det;
			}
			PointType pt;
			pt[0] = x;
			pt[1] = y;
			return pt;
		}

		_DEV_HOST_DEVICE_ T slope() const
		{
			if (std::fabs(b) < Epsilon) {
				const T nan = std::numeric_limits<T>::quiet_NaN();
				return nan;
			}
			return -a / b;
		}

		_DEV_HOST_DEVICE_ PointType xIntercept() const
		{
			if (std::fabs(a) < Epsilon) {
				const T nan = std::numeric_limits<T>::quiet_NaN();
				PointType pt;
				pt[0] = nan;
				pt[1] = nan;
				return pt;
			}

			T x = static_cast<T>(-c / a);
			PointType pt;
			pt[0] = x;
			pt[1] = 0;
			return pt;
		}

		_DEV_HOST_DEVICE_ PointType yIntercept() const
		{
			if (std::fabs(b) < Epsilon) {
				const T nan = std::numeric_limits<T>::quiet_NaN();
				PointType pt;
				pt[0] = nan;
				pt[1] = nan;
				return pt;
			}

			T y = static_cast<T>(-c / b);
			PointType pt;
			pt[0] = 0;
			pt[1] = y;
			return pt;
		}
	};



	template<typename T>
	struct LineEquation<T, 3>
	{
	public:
		using Self = LineEquation<T, 3>;
		static const uint Dimension = 3;
		static constexpr T Epsilon = static_cast<T>(1e-12);
		
		using PointType = Point<T, 3>;
		using VectorType = Vector<T, 3>;
		using LineType = Line<T, 3>;
		using LineSegmentType = LineSegment<T, 3>;
		
		PointType p; // a point on the line
		VectorType v; // direction vector of the line

	public:
		_DEV_HOST_DEVICE_ LineEquation() {}

		_DEV_HOST_DEVICE_ LineEquation(const PointType& pt1, const PointType& pt2)
		{
			if (std::fabs(pt1[0] - pt2[0]) < Epsilon &&
				std::fabs(pt1[1] - pt2[1]) < Epsilon &&
				std::fabs(pt1[2] - pt2[2]) < Epsilon)
			{
				p[0] = p[1] = p[2] = std::numeric_limits<T>::quiet_NaN();
				v[0] = v[1] = v[2] = std::numeric_limits<T>::quiet_NaN();
				return;
			}

			this->p = pt1;
			this->v = pt2 - pt1;
			normalize();
		}

		_DEV_HOST_DEVICE_ LineEquation(const PointType& pt, const VectorType& v)
		{
			this->p = pt;
			this->v = v;
			normalize();
		}

		_DEV_HOST_DEVICE_ LineEquation(const LineType& line) : LineEquation(line.pt1, line.pt2) {}

		_DEV_HOST_DEVICE_ LineEquation(const LineSegmentType& line) : LineEquation(line.pt1, line.pt2) {}

		_DEV_HOST_DEVICE_ void normalize()
		{
			T norm = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
			if (norm < Epsilon)
				return;
			v /= static_cast<T>(norm);
		}

		_DEV_HOST_DEVICE_ PointType pointAt(T t) const
		{
			return p + v * t;
		}

		_DEV_HOST_DEVICE_ T distance(const PointType& pt) const
		{
			VectorType w = pt - p;
			VectorType cross_vec = rg::cross(w, v);
			return std::sqrt(rg::dot(cross_vec, cross_vec));
		}

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt, T tol = static_cast<T>(1e-6)) const
		{
			return distance(pt) <= tol;
		}

		// Ax + By + Cz + D = 0
		_DEV_HOST_DEVICE_ PointType intersectionWithPlane(T A, T B, T C, T D) const
		{
			T denom = A * v[0] + B * v[1] + C * v[2];
			if (std::fabs(denom) < Epsilon) {
				const T nan = std::numeric_limits<T>::quiet_NaN();
				PointType pt;
				pt[0] = nan;
				pt[1] = nan;
				pt[2] = nan;
				return pt;
			}
			T t = -(A * p[0] + B * p[1] + C * p[2] + D) / denom;
			return pointAt(static_cast<T>(t));
		}

		_DEV_HOST_DEVICE_ T distanceToLine(const LineEquation<T, 3>& other) const
		{
			VectorType n = rg::cross(v, other.v);
			T n_norm = std::sqrt(rg::dot(n, n));
			if (n_norm < Epsilon)
				return other.distance(p);
			VectorType diff = other.p - p;
			return std::fabs(rg::dot(diff, n)) / n_norm;
		}
	};
}

using RgLineEquation2D = rg::LineEquation<float, 2>;
using RgLineEquation2Dd = rg::LineEquation<double, 2>;

using RgLineEquation3D = rg::LineEquation<float, 3>;
using RgLineEquation3Dd = rg::LineEquation<double, 3>;
