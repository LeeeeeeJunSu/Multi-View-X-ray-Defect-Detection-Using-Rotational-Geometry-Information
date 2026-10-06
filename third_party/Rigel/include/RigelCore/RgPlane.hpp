///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgPlane.hpp

#pragma once
#include "RgMath.hpp"
#include "RgPoint.hpp"
#include "RgVector.hpp"
#include "RgVectorOperations.hpp"

namespace rg
{
	template <typename T, uint Dim>
	struct Plane
	{
		static const unsigned int Dimension = Dim;

		using Self = Plane;
		using PointType = Point<T, Dim>;
		using VectorType = Vector<T, Dim>;

		_DEV_HOST_DEVICE_ Plane() : point(), normal() {}

		_DEV_HOST_DEVICE_ Plane(const PointType& pointOnPlane, const VectorType& planeNormal)
			: point(pointOnPlane), normal(planeNormal)
		{
		}

		_DEV_HOST_DEVICE_ Plane(const PointType& p1, const PointType& p2, const PointType& p3)
		{
			setFromPoints(p1, p2, p3);
		}

		_DEV_HOST_DEVICE_ void set(const PointType& pointOnPlane, const VectorType& planeNormal)
		{
			point = pointOnPlane;
			normal = planeNormal;
		}

		_DEV_HOST_DEVICE_ void setFromPoints(const PointType& p1, const PointType& p2, const PointType& p3)
		{
			static_assert(Dim == 3, "Plane::setFromPoints is only supported for 3D planes.");
			point = p1;
			normal = cross(p2 - p1, p3 - p1);
		}

		_DEV_HOST_DEVICE_ bool isValid(const T& epsilon = T(Epsilon)) const
		{
			return !is_equal(normal.squaredNorm(), T(0), epsilon);
		}

		_DEV_HOST_DEVICE_ T squaredNormalLength() const
		{
			return normal.squaredNorm();
		}

		_DEV_HOST_DEVICE_ T normalLength() const
		{
			return normal.norm();
		}

		_DEV_HOST_DEVICE_ VectorType normalizedNormal() const
		{
			return normalize(normal);
		}

		_DEV_HOST_DEVICE_ Self normalized() const
		{
			Self plane(*this);
			plane.normalize();
			return plane;
		}

		_DEV_HOST_DEVICE_ void normalize()
		{
			normal = rg::normalize(normal);
		}

		_DEV_HOST_DEVICE_ void flip()
		{
			normal = -normal;
		}

		_DEV_HOST_DEVICE_ Self flipped() const
		{
			return Self(point, -normal);
		}

		_DEV_HOST_DEVICE_ void translate(const VectorType& offset)
		{
			point += offset;
		}

		_DEV_HOST_DEVICE_ T evaluate(const PointType& queryPoint) const
		{
			return dot(normal, queryPoint - point);
		}

		_DEV_HOST_DEVICE_ T signedDistance(const PointType& queryPoint) const
		{
			const T denom = normal.squaredNorm();
			if (is_equal(denom, 0.0f))
				return 0.0f;

			return evaluate(queryPoint) / ::sqrt(denom);
		}

		_DEV_HOST_DEVICE_ T distance(const PointType& queryPoint) const
		{
			return abs(signedDistance(queryPoint));
		}

		_DEV_HOST_DEVICE_ PointType project(const PointType& queryPoint) const
		{
			const T	 denom = normal.squaredNorm();
			if (is_equal(denom, 0.0f))
				return queryPoint;

			const T scale = evaluate(queryPoint) / denom;
			return queryPoint - normal * T(scale);
		}

		_DEV_HOST_DEVICE_ bool contains(const PointType& queryPoint, const T& epsilon = T(Epsilon)) const
		{
			return is_equal(T(evaluate(queryPoint)), T(0), epsilon);
		}

		_DEV_HOST_DEVICE_ bool operator==(const Self& rhs) const
		{
			return point == rhs.point && normal == rhs.normal;
		}

		_DEV_HOST_DEVICE_ bool operator!=(const Self& rhs) const
		{
			return !(*this == rhs);
		}

		PointType  point;
		VectorType normal;
	};
}


using RgPlane2f = rg::Plane<float, 2>;
using RgPlane3f = rg::Plane<float, 3>;
using RgPlane2d = rg::Plane<double, 2>;
using RgPlane3d = rg::Plane<double, 3>;
