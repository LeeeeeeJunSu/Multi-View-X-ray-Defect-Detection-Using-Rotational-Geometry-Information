#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A geometric shape for ellipsoid.
	///
	/// @tparam	Dim	Dimension of this object

	template <uint Dim>
	struct Ellipsoid
	{
		using Self = Ellipsoid;	///< The self

		using PointType = rg::Point<float, Dim>; ///< Type of the point

		using VectorType = rg::Vector<float, Dim>;   ///< Type of the vector

		using SizeType = rg::Size<float, Dim>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Ellipsoid() { }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	c	center of the ellipsoid
		/// @param	s	size of the ellipsoid

		_DEV_HOST_DEVICE_ Ellipsoid(const PointType& c, const SizeType& s) : center(c), radius(s) { }



		_DEV_HOST_ Ellipsoid(const std::array<float, Dim*2>& l)
		{
			for (uint i = 0; i < Dim; i++)	{
				center[i] = l[i];
				radius[i] = l[i + Dim];
			}
		}

		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Ellipsoid() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val) { center += val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val) { center += val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val) { center -= val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val) { center -= val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const PointType& val)  const { return Self(center + val, radius); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const VectorType& val)  const { return Self(center + val, radius); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const PointType& val) const { return Self(center - val, radius); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const VectorType& val) const { return Self(center - val, radius); }


		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the bounds
		///
		/// @param        	_min	The minimum.
		/// @param        	_max	The maximum.
		_DEV_HOST_DEVICE_ void getBounds(PointType& _min, PointType& _max) const
		{
			for (uint i = 0; i < Dim; i++) {
				_min[i] = center[i] - radius[i];
				_max[i] = center[i] + radius[i];
			}
		}

//		///-------------------------------------------------------------------------------------------------
//		/// @brief	Query if this object contains the given pt
//		///
//		/// @param	pt	The const PointType&amp; to test for containment.
//		///
//		/// @return	True if the object is in this collection, false if not.
//
		_DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
		{
			float dist = float();
			for (uint i = 0; i < Dim; i++)
				dist += ((pt[i] - center[i]) * (pt[i] - center[i])) / (radius[i] * radius[i]);
			return dist <= 1;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the diameter
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ SizeType diameter() const { return radius * 2.0f; }


#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("center", center));
			archive(rgMakeNvp2("radius", radius));
		}
#endif

		PointType center;   ///< The center
		SizeType radius;	///< The radius
	};

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	template <uint Dim>
	_DEV_HOST_DEVICE_ bool operator==(const Ellipsoid<Dim>& lhs, const Ellipsoid<Dim>& rhs)
	{
		return lhs.center == rhs.center && lhs.radius == rhs.radius;
	}



	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.
	template <uint Dim>
	_DEV_HOST_DEVICE_ bool operator!=(const Ellipsoid<Dim>& lhs, const Ellipsoid<Dim>& rhs)
	{
		return lhs.center != rhs.center || lhs.radius != rhs.radius;
	}



#ifndef __SUPPORT_GPU__
	template <uint Dim>
	std::ostream & operator<<(std::ostream & os, const rg::Ellipsoid<Dim> & val)	
	{
		os << "Center : " << val.center << " / Radius : " << val.radius;
		return os;
	}


	template <uint Dim>
	std::wostream & operator<<(std::wostream & os, const rg::Ellipsoid<Dim> & val)  
	{
		os << L"Center : " << val.center << L" / Radius : " << val.radius;
		return os;
	}
#endif
}


