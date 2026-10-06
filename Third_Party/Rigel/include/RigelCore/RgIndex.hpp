///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgIndex.hpp

#ifndef __RIGEL_INDEX__
#define __RIGEL_INDEX__
#include "RgOffset.hpp"
#include "RgVector.hpp"
#include "RgPoint.hpp"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	An index.
	template <typename T, uint Dim>
	struct Index
	{
		static const uint Dimension = Dim;  ///< The dimension

	public:
		/// @brief	Defines an alias representing the self
		typedef Index	Self;
		/// @brief	Defines an alias representing type of the index value
		typedef T IndexValueType;
		/// @brief	Defines an alias representing type of the index
		typedef Index<T, Dim>		IndexType;
		/// @brief	Defines an alias representing type of the size
		typedef Size<T, Dim>		SizeType;
		/// @brief	Defines an alias representing type of the offset
		typedef Offset<T, Dim>	OffsetType;
		/// @brief	Defines an alias representing type of the vector
		typedef Vector<T, Dim>	VectorType;
		/// @brief	Defines an alias representing type of the point
		typedef rg::Point<T, Dim>		PointType;

	public:
		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Index() { for (int i = 0; i < Dim; i++)m[i] = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param        	v	If non-null, a T to process.

		_DEV_HOST_DEVICE_ Index(T* v) { for (int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Index(const Self &rhs) { for (int i = 0; i < Dim; i++)m[i] = rhs.m[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Index(const VectorType&rhs) { for (int i = 0; i < Dim; i++)m[i] = rhs.m[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		/// 
		/// @param	list	inlist initializer list

		_DEV_HOST_ Index(std::initializer_list<T> list)
		{
			unsigned int i = 0;
			for (auto& v : list)
			{
				if (i < Dim)
					m[i++] = v;
			}
			// 부족한 경우 0 초기화
			for (; i < Dim; ++i)
				m[i] = T();
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.
		template <typename T2>
		_DEV_HOST_DEVICE_ Index(const Index<T2, Dim>& rhs) { for (int i = 0; i < Dim; i++)m[i] = (T)rhs.m[i]; }


		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Index() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void fill(const T& val) { for (int i = 0; i < Dim; i++)	m[i] = val; }


	public:
		//  -----------  Indexing -----------  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T& operator[](uint idx) { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T operator[](uint idx) const { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T& operator[](size_t idx) { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T operator[](size_t idx) const { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T& operator[](int idx) { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T operator[](int idx) const { return	m[idx]; }


	public:
		//  -----------  Type Casting -----------  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to an OffsetType
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ operator OffsetType() const { return OffsetType(m); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a PointType
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ operator PointType() const { return	PointType(m); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a VectorType
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ operator VectorType() const { return VectorType(m); }



	public:
		//  -----------  Assignment -----------  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const Self& rhs)
		{
			if (this == &rhs)
				return *this;
			for (int i = 0; i < Dim; i++)
				m[i] = rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = val;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const T* val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = val[i];
			return *this;
		}


		_DEV_HOST_ 	Self& operator=(std::initializer_list<T> list)
		{
			unsigned int i = 0;
			for (auto& v : list)
			{
				if (i < Dim)
					m[i++] = v;
			}
			for (; i < Dim; ++i)
				m[i] = T();
			return *this;
		}



		//  -----------  Arithmatic -----------  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const PointType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const SizeType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const OffsetType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ OffsetType operator + (const Self& rhs) const
		{
			OffsetType res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator += (const PointType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator += (const SizeType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator += (const OffsetType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator += (const Self& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (const PointType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (const SizeType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (const OffsetType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ OffsetType operator - (const Self& rhs) const
		{
			OffsetType res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator -= (const PointType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator -= (const SizeType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator -= (const OffsetType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator -= (const Self& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (SizeType val)
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res[i] = m[i] * val.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (T val)
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res[i] = m[i] * val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	val	The value.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator == (const Self& val) const
		{
			for (int i = 0; i < Dim; i++)
				if (m[i] != val[i]) return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	val	The value.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator != (const Self& val) const
		{
			return !(*this == val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator
		///
		/// @param	val	The value.
		///
		/// @return	True if the first parameter is greater than to the second.

		_DEV_HOST_DEVICE_ bool operator > (const Self& val) const
		{
			for (int i = Dim-1; i >= 0; i--)
				if (m[i] > val[i]) return true;
			return false;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator
		///
		/// @param	val	The value.
		///
		/// @return	True if the first parameter is greater than or equal to the second.

		_DEV_HOST_DEVICE_ bool operator >= (const Self& val) const
		{
			for (int i = Dim - 1; i >= 0; i--)
				if (m[i] >= val[i]) return true;
			return false;
		}

		_DEV_HOST_DEVICE_ bool operator < (const Self& val) const   
		{
			for (int i = Dim - 1; i >= 0; i--)
				if (m[i] < val[i]) return true;
			return false;
		}

		_DEV_HOST_DEVICE_ bool operator <= (const Self& val) const  
		{
			for (int i = Dim - 1; i >= 0; i--)
				if (m[i] <= val[i]) return true;
			return false;
		}



		//  -----------  Methods -----------  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the dimension
		///
		/// @return	The dimension.

		_DEV_HOST_DEVICE_ int getDimension() { return Dim; }

		/// @brief	Zeroes this object
		_DEV_HOST_DEVICE_ void zero() { for (int i = 0; i < Dim; i++)m[i] = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the index
		///
		/// @return	Null if it fails, else the index.

		_DEV_HOST_DEVICE_ const T* getIndex() const { return m; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an index
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setIndex(const T val[Dim]) { for (uint i = 0; i < Dim; i++)	m[i] = val[i]; }


		template <typename Archive>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.

		_DEV_HOST_ void serialize(Archive& archive)
		{
			char name[10] = { 0 };
			for (int i = 0; i < Dim; i++)
			{
				sprintf_s(name, "dim%d", i);
				archive(rgMakeNvp2(name, m[i]));
			}
		}

		T m[Dim];   ///< The m[ dim]
	};



	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @param	v1		 	The first Index&lt;float,Dim&gt;
	/// @param	v2		 	The second Index&lt;float,Dim&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.

	template <uint Dim>
	_DEV_HOST_DEVICE_ bool almost_equals(const Index<float, Dim>& v1, const Index<float, Dim>& v2, float tolerance = 1e-5f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}





#ifndef __SUPPORT_GPU__
	template <uint Dim>
	inline bool almost_equals(const Index<RgHalf, Dim>& v1, const Index<RgHalf, Dim>& v2, float tolerance = 1e-3f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}




	template<typename T, uint Dim>
	std::ostream & operator<<(std::ostream & os, const rg::Index< T, Dim > & ind)   
	{
		for (uint i = 0; i + 1 < Dim; ++i)
		{
			os << ind[i] << ", ";
		}
		if (Dim >= 1)
		{
			os << ind[Dim - 1];
		}
		return os;
	}

	template<typename T, uint Dim>
	std::wostream & operator<<(std::wostream & os, const rg::Index< T, Dim > & ind) 
	{
		for (uint i = 0; i + 1 < Dim; ++i)
		{
			os << ind[i] << L", ";
		}
		if (Dim >= 1)
		{
			os << ind[Dim - 1];
		}
		return os;
	}


	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	is	The is.
	/// @param        	pt	The point.
	///
	/// @return	The shifted result.
	template<typename T, unsigned int Dim >
	std::istream & operator >> (std::istream & is, rg::Index<typename T, Dim > & pt)
	{
		if (Dim == 1) {
			is >> pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
			{
				is >> std::skipws >> pt[i];
				is.ignore(1);
			}
			is >> std::skipws >> pt[Dim - 1];
		}
		return is;
	}



	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	is	The is.
	/// @param        	pt	The point.
	///
	/// @return	The shifted result.
	
	template<typename T, unsigned int Dim >
	std::wistream & operator >> (std::wistream & is, rg::Index<typename T, Dim > & pt)
	{
		if (Dim == 1) {
			is >> pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
			{
				is >> std::skipws >> pt[i];
				is.ignore(1);
			}
			is >> std::skipws >> pt[Dim - 1];
		}
		return is;
	}
	
#endif

}




///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Indexes the given x coordinate
///
/// @param	x	A T to process.
///
/// @return	A rg::Index&lt;T,1&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Index<T, 1> rgIndex(T x)
{
	return rg::Index<T, 1>(&x);
}


///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Indexes
///
/// @param	x	A T to process.
/// @param	y	A T to process.
///
/// @return	A rg::Index&lt;T,2&gt;


template <typename T>
_DEV_HOST_DEVICE_ rg::Index<T, 2> rgIndex(T x, T y) {
	T v[2] = { x,y };
	return rg::Index<T, 2>(v);
}


///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Indexes
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
///
/// @return	A rg::Index&lt;T,3&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Index<T, 3> rgIndex(T x, T y, T z)
{
	T v[3] = { x,y,z };
	return rg::Index<T, 3>(v);
}


///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Indexes
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
/// @param	w	A T to process.
///
/// @return	A rg::Index&lt;T,4&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Index<T, 4> rgIndex(T x, T y, T z, T w)
{
	T v[4] = { x,y,z,w };
	return rg::Index<T, 4>(v);
}
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 1ll
using RgIndex1ll = rg::Index<long long, 1>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 2ll
using RgIndex2ll = rg::Index<long long, 2>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 3ll
using RgIndex3ll = rg::Index<long long, 3>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 1i
using RgIndex1i = rg::Index<int, 1>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 2i
using RgIndex2i = rg::Index<int, 2>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 3i
using RgIndex3i = rg::Index<int, 3>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 1u
using RgIndex1u = rg::Index<uint, 1>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 2u
using RgIndex2u = rg::Index<uint, 2>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 3u
using RgIndex3u = rg::Index<uint, 3>	;


/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 1f
using RgIndex1f = rg::Index<float, 1>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 2f
using RgIndex2f = rg::Index<float, 2>	;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the index 3f
using RgIndex3f = rg::Index<float, 3>	;




using RgIndex1d = rg::Index<double, 1>;
using RgIndex2d = rg::Index<double, 2>;
using RgIndex3d = rg::Index<double, 3>;



///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 1ll
///
/// @param	x	A long to process.
///
/// @return	A rg::Index&lt;long long,1&gt;

_DEV_HOST_DEVICE_ rg::Index<long long, 1> rgIndex1ll(long long x) { return rg::Index<long long, 1>(&x); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 2ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
///
/// @return	A rg::Index&lt;long long,2&gt;

_DEV_HOST_DEVICE_ rg::Index<long long, 2> rgIndex2ll(long long x, long long y) { long long v[2] = { x,y }; return rg::Index<long long, 2>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 3ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
/// @param	z	A long to process.
///
/// @return	A rg::Index&lt;long long,3&gt;

_DEV_HOST_DEVICE_ rg::Index<long long, 3> rgIndex3ll(long long x, long long y, long long z) { long long v[3] = { x,y,z }; return rg::Index<long long, 3>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 4ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
/// @param	z	A long to process.
/// @param	w	A long to process.
///
/// @return	A rg::Index&lt;long long,4&gt;

_DEV_HOST_DEVICE_ rg::Index<long long, 4> rgIndex4ll(long long x, long long y, long long z, long long w) { long long v[4] = { x,y,z,w }; return rg::Index<long long, 4>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 1i
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Index&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Index<int, 1> rgIndex1i(int x) { return rg::Index<int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 2i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Index&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Index<int, 2> rgIndex2i(int x, int y) { int v[2] = { x,y }; return rg::Index<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 3i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Index&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Index<int, 3> rgIndex3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Index<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 1u
///
/// @param	x	An uint to process.
///
/// @return	A rg::Index&lt;uint,1&gt;

_DEV_HOST_DEVICE_ rg::Index<uint, 1> rgIndex1u(uint x) { return rg::Index<uint, 1>(&x); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 2u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
///
/// @return	A rg::Index&lt;uint,2&gt;

_DEV_HOST_DEVICE_ rg::Index<uint, 2> rgIndex2u(uint x, uint y) { uint v[2] = { x,y }; return rg::Index<uint, 2>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 3u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
/// @param	z	An uint to process.
///
/// @return	A rg::Index&lt;uint,3&gt;

_DEV_HOST_DEVICE_ rg::Index<uint, 3> rgIndex3u(uint x, uint y, uint z) { uint v[3] = { x,y,z }; return rg::Index<uint, 3>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Index&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Index<float, 1> rgIndex1f(float x) { return rg::Index<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Index&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Index<float, 2> rgIndex2f(float x, float y) { float v[2] = { x,y }; return rg::Index<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Index 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Index&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Index<float, 3> rgIndex3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Index<float, 3>(v); }






#endif