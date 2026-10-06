///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgLine.hpp

#ifndef __RG_GEOMETRIC_LINE__
#define __RG_GEOMETRIC_LINE__




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A geometric shape for N-dimensional line.
	///
	/// @tparam	T  	Generic type parameter for line object.
	/// @tparam	Dim	Dimension of line.

	template <typename T, uint Dim>
	struct Line
	{
		static const unsigned int Dimension = Dim;  ///< The dimension

		using Self = Line;  ///< The self

		using ElemType = T; ///< Type of the element

		using PointType = rg::Point<ElemType, Dim>; ///< Type of the point

		using VectorType = rg::Vector<ElemType, Dim>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Line() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p1	The first point.
		/// @param	p2	The second point.

		_DEV_HOST_DEVICE_ Line(const PointType &p1, const PointType &p2): pt1(p1), pt2(p2) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p	The point on the line.
		/// @param	v	A Vector to represent the direction.

		_DEV_HOST_DEVICE_ Line(const PointType &p, const VectorType& v) : pt1(p), pt2(p + v) {}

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
		/// @brief	Gets the direction
		///
		/// @return	A Vector&lt;ElemType,Dim&gt;

		_DEV_HOST_DEVICE_ Vector<ElemType, Dim> direction() const
		{
			Vector<ElemType, Dim> dir;
			if (pt1[0] < pt2[0]){
				for (uint i = 0; i < Dim; i++)
					dir[i] = pt2[i] - pt1[i];
			}
			else{
				for (uint i = 0; i < Dim; i++)
					dir[i] = pt1[i] - pt2[i];
			}
			return dir;
		}

#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.

		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("pt1", pt1));
			archive(rgMakeNvp2("pt2", pt2));
		}
#endif

		PointType pt1;  ///< The first point
		PointType pt2;  ///< The second point
	};
}



/// @ingroup CoreTypedef
/// @brief The line in 2D space
using RgLine2f = rg::Line<float, 2>;	

/// @ingroup CoreTypedef
/// @brief The line in 3D space 
using RgLine3f = rg::Line<float, 3>;




#ifndef __SUPPORT_GPU__
template<typename T, uint Dim >
std::ostream & operator<<(std::ostream & os, const rg::Line<T, Dim> & val)  
{
	os << "P1 : " << val.pt1 << " / P2 : " << val.pt2;
	return os;
}

template<typename T, uint Dim > 
std::wostream & operator<<(std::wostream & os, const rg::Line<T, Dim> & val)
{
	os << L"P1 : " << val.pt1 << L" / P2 : " << val.pt2;
	return os;
}
#endif



#endif