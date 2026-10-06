///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgLineSegment.hpp

#pragma once
#include "RgMatrix.hpp"





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	A geometric shape for line segment.
	///
	/// @tparam	T  	Generic type parameter of line object.
	/// @tparam	Dim	Dimension of line segment.

	template <typename T, uint Dim>
	struct LineSegment
	{
		static const unsigned int Dimension = Dim;  ///< The dimension

		using Self = LineSegment;   ///< The self

		using ElemType = T; ///< Type of the element

		using PointType = rg::Point<ElemType, Dim>; ///< Type of the point

		using VectorType = rg::Vector<ElemType, Dim>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ LineSegment(){}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p1	The first point.
		/// @param	p2	The second point.

		_DEV_HOST_DEVICE_ LineSegment(const PointType &p1, const PointType &p2) : pt1(p1), pt2(p2){}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p	The start point of the line segment
		/// @param	v	A VectorType to represent the direction of the line segment and end point.

		_DEV_HOST_DEVICE_ LineSegment(const PointType &p, const VectorType& v) : pt1(p), pt2(p + v) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the center of segment
		///
		/// @return	The center.

		_DEV_HOST_DEVICE_ PointType getCenter() const { return (pt1 + pt2) / 2; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a center of segment
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setCenter(const PointType& val)
		{
			PointType delta = val - ((pt1 + pt2) / 2);
			pt1 += delta;
			pt2 += delta;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the bounds
		///
		/// @param        	_min	The minimum.
		/// @param        	_max	The maximum.

		_DEV_HOST_DEVICE_ void getBounds(PointType& _min, PointType& _max) const
		{
			for(uint i =0 ; i < Dimension ; i++)
			{
				if(pt1[i] >=  pt2[i]){
					_min[i] = pt2[i];
					_max[i] = pt1[i];
				}
				else{
					_min[i] = pt1[i];
					_max[i] = pt2[i];
				}
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const Self &rhs) const {
			return pt1 == rhs.pt1 && pt2 == rhs.pt2;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const Self &rhs) const {
			return pt1 != rhs.pt1 || pt2 != rhs.pt2;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'rhs' is empty
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if empty, false if not.

		_DEV_HOST_DEVICE_ bool isEmpty(const Self &rhs) const {
			return pt1 == pt2;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void move(const VectorType& val)
		{
			pt1 += val;
			pt2 += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Transforms the given matrix
		///
		/// @param	mat	The matrix.

		_DEV_HOST_DEVICE_ void transform(const Matrix<float, Dimension+1, Dimension+1>& mat)
		{
			pt1 = mat * pt1;
			pt2 = mat * pt2;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val)
		{
			pt1 += val;
			pt2 += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val)
		{
			pt1 += val;
			pt2 += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val)
		{
			pt1 -= val;
			pt2 -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val)
		{
			pt1 -= val;
			pt2 -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const PointType& val)  const
		{
			return Self(pt1 + val, pt2 + val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const VectorType& val)  const
		{
			return Self(pt1 + val, pt2 + val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const PointType& val) const
		{
			return Self(pt1 - val, pt2 - val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const VectorType& val) const
		{
			return Self(pt1 - val, pt2 - val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the length of line segment
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ float length() const
		{
			float val = 0;
			for (uint i = 0; i < Dimension; i++)
				val += float((pt1[i] - pt2[i]) * (pt1[i] - pt2[i]));
			return ::sqrt(val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Squared length of line segment
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ float squaredLength() const
		{
			float val = 0;
			for (uint i = 0; i < Dimension; i++)
				val += float((pt2[i] - pt1[i]) * (pt2[i] - pt1[i]));
			return val;
		}

		
#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("point1", pt1));
			archive(rgMakeNvp2("point2", pt2));
		}
#endif
		
		PointType pt1;  ///< The first point
		PointType pt2;  ///< The second point
	};
}




#ifndef __SUPPORT_GPU__
template<typename T, uint Dim >
std::ostream & operator<<(std::ostream & os, const rg::LineSegment<T,Dim> & val)	
{
	os << "P1 : " << val.pt1 << " / P2 : " << val.pt2;
	return os;
}

template<typename T, uint Dim>
std::wostream & operator<<(std::wostream & os, const rg::LineSegment<T,Dim> & val)  
{
	os << L"P1 : " << val.pt1 << L" / P2 : " << val.pt2;
	return os;
}
#endif

/// @ingroup CoreTypedef
/// @brief The line segment in 2D space
using RgLineSeg2f = rg::LineSegment<float, 2>;

/// @ingroup CoreTypedef
/// @brief The line segment in 3D space
using RgLineSeg3f = rg::LineSegment<float, 3>;




/// @ingroup CoreTypedef
/// @brief The line segment in 2D space
using RgLineSeg2d = rg::LineSegment<double, 2>;

/// @ingroup CoreTypedef
/// @brief The line segment in 3D space
using RgLineSeg3d = rg::LineSegment<double, 3>;
