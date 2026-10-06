///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgSphere.hpp

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A sphere.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	struct Sphere
	{
		static const unsigned int Dimension = Dim;  ///< The dimension

		using Self = Sphere;	///< The self

		using DataType = T; ///< Type of the data

		using PointType = rg::Point<DataType, Dim>; ///< Type of the point

		using VectorType = rg::Vector<DataType, Dim>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Sphere() : radius(DataType()){ ; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	c	A PointType to process.
		/// @param	r	A DataType to process.

		_DEV_HOST_DEVICE_ Sphere(PointType c, DataType r) : center(c), radius(r){ }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	l	A std::array&lt;DataType,Dim+1&gt; to process.

		_DEV_HOST_ Sphere(const std::array<DataType, Dim+1>& l)
		{
			for (uint i = 0; i < Dim; i++)
				center[i] = l[i];
			radius = l[Dim];
		}

		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Sphere(){}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val)		{	center += val;		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val)	{	center += val;		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val)		{	center -= val;		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val)	{	center -= val;		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const PointType& val)  const	{	return Self(center + val, radius);	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const VectorType& val)  const	{	return Self(center + val, radius);	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const PointType& val) const	{	return Self(center - val, radius);	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const VectorType& val) const	{	return Self(center - val, radius);	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Transforms the given matrix
		///
		/// @param	mat	The matrix.

		_DEV_HOST_DEVICE_ void transform(const Matrix<float, Dimension+1, Dimension+1>& mat)
		{ 
			PointType p1 = center;
			p1[0] += radius;

			center = mat * center;
			p1 = mat * p1;

			float dist = 0.0f;
			for (int i = 0; i < Dimension; i++)
				dist += float((p1.m[i] - center.m[i])*(p1.m[i] - center.m[i]));
			radius = sqrtf(dist);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the bounds
		///
		/// @param        	_min	The minimum.
		/// @param        	_max	The maximum.

		_DEV_HOST_DEVICE_ void getBounds(PointType& _min, PointType& _max) const
		{
			for (uint i = 0; i < Dimension; i++) {
				_min[i] = center[i] - radius;
				_max[i] = center[i] + radius;
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given pt
		///
		/// @param	pt	The const PointType&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
		{
			DataType dist = DataType();
			for (uint i = 0; i < Dimension; i++)
				dist += ((pt[i] - center[i]) * (pt[i] - center[i]));
			return dist <= (radius * radius);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the diameter
		///
		/// @return	A DataType.

		_DEV_HOST_DEVICE_ DataType diameter() const	{return 2 * radius;	}
		
#ifndef __SUPPORT_GPU__
		template <typename Archive>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.

		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("center", center));
			archive(rgMakeNvp2("radius", radius));
		}
#endif

		
		PointType center;   ///< The center
		DataType radius;	///< The radius
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool operator==(const Sphere<T,Dim>& lhs, const Sphere<T, Dim>& rhs){return lhs.center == rhs.center && lhs.radius == rhs.radius;}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ bool operator!=(const Sphere<T, Dim>& lhs, const Sphere<T, Dim>& rhs)
	{
		return lhs.center != rhs.center || lhs.radius != rhs.radius;
	}

	

#ifndef __SUPPORT_GPU__
	template <typename T, uint Dim>
	std::ostream & operator<<(std::ostream & os, const rg::Sphere<T, Dim> & val)	
	{
		os << "Center : " << val.center << " / Radius : " << val.radius;
		return os;
	}

	template <typename T, uint Dim>
	std::wostream & operator<<(std::wostream & os, const rg::Sphere<T, Dim> & val)  
	{
		os << L"Center : " << val.center << L" / Radius : " << val.radius;
		return os;
	}
#endif
	
	/// @ingroup CoreTypedef
	/// @brief The 2-dimensional circle
	using Circle = Sphere<float, 2>;	

	/// @ingroup CoreTypedef
	/// @brief The 3-dimensional sphere
	using Sphere3 = Sphere<float, 3>;  
}



/// @ingroup CoreTypedef
/// @brief The 2-dimensional circle
using RgSphere2f = rg::Sphere<float, 2>;

/// @ingroup CoreTypedef
/// @brief The 3-dimensional sphere
using RgSphere3f = rg::Sphere<float, 3>;
