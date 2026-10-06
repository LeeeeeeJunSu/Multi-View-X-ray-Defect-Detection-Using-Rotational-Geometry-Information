///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgRay.hpp

#pragma once
#include "RgMath.hpp"
#include "RgPoint.hpp"
#include "RgVector.hpp"
#include "RgVectorOperations.hpp"




namespace rg
{
	template <typename T, uint Dim>
	struct Ray
	{
		static const unsigned int Dimension = Dim;

		using Self = Ray;
		using ElemType = T;
		using PointType = Point<T, Dim>;
		using VectorType = Vector<T, Dim>;

		_DEV_HOST_DEVICE_ Ray() : origin(), direction() {}
		_DEV_HOST_DEVICE_ Ray(const PointType& origin, const VectorType& direction) : origin(origin), direction(direction) {}
		_DEV_HOST_DEVICE_ Ray(const Self& rhs) : origin(rhs.origin), direction(rhs.direction) {}

		_DEV_HOST_DEVICE_ Self& operator=(const Self& rhs)
		{
			if (this == &rhs)
				return *this;
			origin = rhs.origin;
			direction = rhs.direction;
			return *this;
		}

		_DEV_HOST_DEVICE_ bool operator==(const Self& rhs) const
		{
			return origin == rhs.origin && direction == rhs.direction;
		}

		_DEV_HOST_DEVICE_ bool operator!=(const Self& rhs) const
		{
			return !(*this == rhs);
		}

		_DEV_HOST_DEVICE_ bool isValid(const T& epsilon = T(Epsilon)) const
		{
			return !is_equal(T(direction.squaredNorm()), T(0), epsilon);
		}

		_DEV_HOST_DEVICE_ float length() const
		{
			return direction.norm();
		}

		_DEV_HOST_DEVICE_ float squaredLength() const
		{
			return direction.squaredNorm();
		}

		_DEV_HOST_DEVICE_ VectorType normalizedDirection() const
		{
			return rg::normalize(direction);
		}

		_DEV_HOST_DEVICE_ Self normalized() const
		{
			return Self(origin, rg::normalize(direction));
		}

		_DEV_HOST_DEVICE_ void normalize()
		{
			direction = rg::normalize(direction);
		}

		_DEV_HOST_DEVICE_ PointType pointAt(T t) const
		{
			return origin + direction * t;
		}

		_DEV_HOST_DEVICE_ void move(const VectorType& offset)
		{
			origin += offset;
		}

		_DEV_HOST_DEVICE_ void setOrigin(const PointType& value)
		{
			origin = value;
		}

		_DEV_HOST_DEVICE_ void setDirection(const VectorType& value)
		{
			direction = value;
		}

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val)
		{
			origin += val;
		}

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val)
		{
			origin += val;
		}

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val)
		{
			origin -= val;
		}

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val)
		{
			origin -= val;
		}

		_DEV_HOST_DEVICE_ Self operator+(const PointType& val) const
		{
			return Self(origin + val, direction);
		}

		_DEV_HOST_DEVICE_ Self operator+(const VectorType& val) const
		{
			return Self(origin + val, direction);
		}

		_DEV_HOST_DEVICE_ Self operator-(const PointType& val) const
		{
			return Self(origin - val, direction);
		}

		_DEV_HOST_DEVICE_ Self operator-(const VectorType& val) const
		{
			return Self(origin - val, direction);
		}

#ifndef __SUPPORT_GPU__
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("origin", origin));
			archive(rgMakeNvp2("direction", direction));
		}
#endif

		PointType  origin;
		VectorType direction;
	};
}


using RgRay2f = rg::Ray<float, 2>;
using RgRay3f = rg::Ray<float, 3>;
using RgRay2d = rg::Ray<double, 2>;
using RgRay3d = rg::Ray<double, 3>;


#ifndef __SUPPORT_GPU__
template<typename T, uint Dim >
std::ostream& operator<<(std::ostream& os, const rg::Ray<T, Dim>& val)
{
	os << "Origin : " << val.origin << " / Direction : " << val.direction;
	return os;
}

template<typename T, uint Dim >
std::wostream& operator<<(std::wostream& os, const rg::Ray<T, Dim>& val)
{
	os << L"Origin : " << val.origin << L" / Direction : " << val.direction;
	return os;
}
#endif
