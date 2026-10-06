#pragma once




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A geometric shape for cylinder.
	/// 		
	struct Cylinder
	{
		using Self = Cylinder;	///< The self

		using PointType = rg::Point<float, 3>; ///< Type of the point

		using VectorType = rg::Vector<float, 3>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Cylinder() : radius(0.0f), height(0.0f){ ; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	c	center of cylinder
		/// @param	r	radius of cylinder
		/// @param	h	height of cylinder

		_DEV_HOST_DEVICE_ Cylinder(PointType c, float r, float h) : center(c), radius(r), height(h) { }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x	   	The x coordinate of cylinder center
		/// @param	y	   	The y coordinate of cylinder center.
		/// @param	z	   	The z coordinate of cylinder center.
		/// @param	_radius	The radius of cylinder.
		/// @param	_height	The height of cylinder.

		_DEV_HOST_DEVICE_ Cylinder(float x, float y, float z, float _radius, float _height)
		{
			center[0] = x;
			center[1] = y;
			center[2] = z;
			radius = _radius;
			height = _height;
		}

		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Cylinder() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val) { center += val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified vector
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val) { center += val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val) { center -= val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified vector
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val) { center -= val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const PointType& val)  const { return Self(center + val, radius, height); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const VectorType& val)  const { return Self(center + val, radius, height); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const PointType& val) const { return Self(center - val, radius, height); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move the cylinder by the specified Position
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const VectorType& val) const { return Self(center - val, radius, height); }


		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the bounds
		///
		/// @param        	_min	The minimum.
		/// @param        	_max	The maximum.
		_DEV_HOST_DEVICE_ void getBounds(PointType& _min, PointType& _max) const
		{
			for (uint i = 0; i < 2; i++) {
				_min[i] = center[i] - radius;
				_max[i] = center[i] + radius;
			}
			_min[2] = center[2] - (height / 2.0f);
			_max[2] = center[2] + (height / 2.0f);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given pt
		///
		/// @param	pt	The const PointType&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
		{
			if (pt[2] < center[2] - (height / 2.0f) || pt[2] > center[2] + (height / 2.0f))
				return false;

			float dist = float();
			for (uint i = 0; i < 2; i++)
				dist += ((pt[i] - center[i]) * (pt[i] - center[i]));

			return dist <= (radius * radius);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the diameter
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ float diameter() const { return 2 * radius; }

#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("center", center));
			archive(rgMakeNvp2("radius", radius));
			archive(rgMakeNvp2("height", height));
		}
#endif


		PointType center;   ///< The center
		float radius;		///< The radius
		float height;		///< The height
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.
	
	
	_DEV_HOST_DEVICE_ bool operator==(const Cylinder& lhs, const Cylinder& rhs)
	{
		return lhs.center == rhs.center && lhs.radius == rhs.radius && lhs.height == rhs.height;
	}

	

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.
	_DEV_HOST_DEVICE_ bool operator!=(const Cylinder& lhs, const Cylinder& rhs)
	{
		return lhs.center != rhs.center || lhs.radius != rhs.radius || lhs.height != rhs.height;
	}



#ifndef __SUPPORT_GPU__
	inline std::ostream & operator<<(std::ostream & os, const rg::Cylinder & val)	
	{
		os << "Center : " << val.center << " / Radius : " << val.radius << " / Height : " << val.height;
		return os;
	}

	inline std::wostream & operator<<(std::wostream & os, const rg::Cylinder & val)  
	{
		os << L"Center : " << val.center << L" / Radius : " << val.radius << L" / Height : " << val.height;
		return os;
	}
#endif


}


