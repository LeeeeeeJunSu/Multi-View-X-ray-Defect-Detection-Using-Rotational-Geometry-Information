///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgOffset.hpp

#ifndef __RIGEL_OFFSET_TYPE__
#define __RIGEL_OFFSET_TYPE__
#include "RgSize.hpp"





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	Represent a n-dimensional offset between two n-dimensional indexes of n-dimensional image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// 			
	/// @sa rg::Index

	template <typename T, unsigned int Dim>
	struct Offset
	{
	public:
		static const unsigned int Dimension = Dim;  ///< The dimension

	public:
		/// @brief	Defines an alias representing the self
		typedef Offset Self;
		/// @brief	Defines an alias representing type of the offset value
		typedef T 	OffsetValueType;
		/// @brief	Defines an alias representing type of the size
		typedef Size<T, Dim>	SizeType;

	public:

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Offset() { for (int i = 0; i < Dim; i++)m[i] = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	v	A T to process.

		_DEV_HOST_DEVICE_ Offset(const T* v) { for (int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Offset(const Self& rhs) { for (int i = 0; i < Dim; i++)m[i] = rhs.m[i]; }


		_DEV_HOST_ Offset(std::initializer_list<T> list)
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


		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Offset() {}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T& operator[](unsigned int idx) { return	m[idx]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T operator[](unsigned int idx) const { return	m[idx]; }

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

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const Self& rhs) {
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

		_DEV_HOST_DEVICE_ Self& operator=(T val) {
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

		_DEV_HOST_DEVICE_ Self& operator=(const T* val) {
			for (int i = 0; i < Dim; i++)
				m[i] = val[i];
			return *this;
		}



		_DEV_HOST_ Self& operator=(std::initializer_list<T> list)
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


		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the dimension
		///
		/// @return	The dimension.

		_DEV_HOST_DEVICE_ int getDimension() const
		{
			return Dim;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const Self& rhs) const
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
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator += (const Self& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator += (const SizeType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator += (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (const Self& rhs) const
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
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator -= (const Self& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator -= (const SizeType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator -= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= val;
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
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] * val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator *= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] *= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator / (T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] / val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator /= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] /= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets basis offset
		///
		/// @param	dim	The dim.
		///
		/// @return	The basis offset.

		_DEV_HOST_DEVICE_ Self getBasisOffset(unsigned int dim)
		{
			Self ind;
			ind.m_Offset[dim] = 1;
			return ind;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the offset
		///
		/// @return	Null if it fails, else the offset.

		_DEV_HOST_DEVICE_ const T* getOffset() const
		{
			return m;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an offset
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setOffset(const T val[Dim]) const
		{
			for (unsigned int i = 0; i < Dim; i++)m[i] = val[i];
		}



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

		T	m[Dim]; ///< The m[ dim]
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @tparam	Dim	Dimension of the image.
	/// @param	v1		 	The first Offset&lt;float,Dim&gt;
	/// @param	v2		 	The second Offset&lt;float,Dim&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.

	template <uint Dim>
	_DEV_HOST_DEVICE_ bool almost_equals(const Offset<float, Dim>& v1, const Offset<float, Dim>& v2, float tolerance = 1e-5f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}



#ifndef __SUPPORT_GPU__

	template <uint Dim>
	inline bool almost_equals(const Offset<RgHalf, Dim>& v1, const Offset<RgHalf, Dim>& v2, float tolerance = 1e-3f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}





	template< typename T, unsigned int Dim >
	std::ostream & operator<<(std::ostream & os, const rg::Offset< T, Dim> & ind)   
	{
		unsigned int dimlim = Dim - 1;
		for (unsigned int i = 0; i < dimlim; ++i)
		{
			os << ind[i] << ", ";
		}
		if (Dim >= 1)
		{
			os << ind[Dim - 1];
		}
		return os;
	}



	template< typename T, unsigned int Dim >
	std::wostream & operator<<(std::wostream & os, const rg::Offset< T, Dim> & ind) 
	{
		unsigned int dimlim = Dim - 1;
		for (unsigned int i = 0; i < dimlim; ++i)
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
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// @param          	is	The is.
	/// @param          	pt	The point.
	///
	/// @return	The shifted result.

	template<typename T, unsigned int Dim >
	std::istream & operator >> (std::istream & is, rg::Offset<typename T, Dim > & pt)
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
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// @param          	is	The is.
	/// @param          	pt	The point.
	///
	/// @return	The shifted result.

	template<typename T, unsigned int Dim >
	std::wistream & operator >> (std::wistream & is, rg::Offset<typename T, Dim > & pt)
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
/// @ingroup CoreFunction
/// @brief	Offset 1ll
///
/// @param	x	A long to process.
///
/// @return	A rg::Offset&lt;long long,1&gt;

_DEV_HOST_DEVICE_ rg::Offset<long long, 1> rgOffset1ll(long long x) { return rg::Offset<long long, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 2ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
///
/// @return	A rg::Offset&lt;long long,2&gt;

_DEV_HOST_DEVICE_ rg::Offset<long long, 2> rgOffset2ll(long long x, long long y) { long long v[2] = { x,y }; return rg::Offset<long long, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 3ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
/// @param	z	A long to process.
///
/// @return	A rg::Offset&lt;long long,3&gt;

_DEV_HOST_DEVICE_ rg::Offset<long long, 3> rgOffset3ll(long long x, long long y, long long z) { long long v[3] = { x,y,z }; return rg::Offset<long long, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 4ll
///
/// @param	x	A long to process.
/// @param	y	A long to process.
/// @param	z	A long to process.
/// @param	w	A long to process.
///
/// @return	A rg::Offset&lt;long long,4&gt;

_DEV_HOST_DEVICE_ rg::Offset<long long, 4> rgOffset4ll(long long x, long long y, long long z, long long w) { long long v[4] = { x,y,z,w }; return rg::Offset<long long, 4>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 1u
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Offset&lt;unsigned int,1&gt;

_DEV_HOST_DEVICE_ rg::Offset<unsigned int, 1> rgOffset1u(unsigned int x) { return rg::Offset<unsigned int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 2u
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Offset&lt;unsigned int,2&gt;

_DEV_HOST_DEVICE_ rg::Offset<unsigned int, 2> rgOffset2u(unsigned int x, unsigned int y) { unsigned int v[2] = { x,y }; return rg::Offset<unsigned int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 3u
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Offset&lt;unsigned int,3&gt;

_DEV_HOST_DEVICE_ rg::Offset<unsigned int, 3> rgOffset3u(unsigned int x, unsigned int y, unsigned int z) { unsigned int v[3] = { x,y,z }; return rg::Offset<unsigned int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 1i
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Offset&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Offset<int, 1> rgOffset1i(int x) { return rg::Offset<int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 2i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Offset&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Offset<int, 2> rgOffset2i(int x, int y) { int v[2] = { x,y }; return rg::Offset<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 3i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Offset&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Offset<int, 3> rgOffset3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Offset<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Offset&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Offset<float, 1> rgOffset1f(float x) { return rg::Offset<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Offset&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Offset<float, 2> rgOffset2f(float x, float y) { float v[2] = { x,y }; return rg::Offset<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offset 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Offset&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Offset<float, 3> rgOffset3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Offset<float, 3>(v); }



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offsets the given x coordinate
///
/// @param	x	A T to process.
///
/// @return	A rg::Offset&lt;T,1&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Offset<T, 1> rgOffset(T x)
{
	return rg::Offset<T, 1>(&x);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offsets
///
/// @param	x	A T to process.
/// @param	y	A T to process.
///
/// @return	A rg::Offset&lt;T,2&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Offset<T, 2> rgOffset(T x, T y) {
	T v[2] = { x,y };
	return rg::Offset<T, 2>(v);
}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offsets
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
///
/// @return	A rg::Offset&lt;T,3&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Offset<T, 3> rgOffset(T x, T y, T z)
{
	T v[3] = { x,y,z };
	return rg::Offset<T, 3>(v);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Offsets
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
/// @param	w	A T to process.
///
/// @return	A rg::Offset&lt;T,4&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Offset<T, 4> rgOffset(T x, T y, T z, T w)
{
	T v[4] = { x,y,z,w };
	return rg::Offset<T, 4>(v);
}


/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 1u
typedef rg::Offset<unsigned int, 1>	RgOffset1u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 1f
typedef rg::Offset<float, 1>	RgOffset1f;

typedef rg::Offset<double, 1>	RgOffset1d;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 2u
typedef rg::Offset<unsigned int, 2>	RgOffset2u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 2f
typedef rg::Offset<float, 2>	RgOffset2f;

typedef rg::Offset<double, 2>	RgOffset2d;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 3u
typedef rg::Offset<unsigned int, 3>	RgOffset3u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the offset 3f
typedef rg::Offset<float, 3>	RgOffset3f;


typedef rg::Offset<double, 3>	RgOffset3d;



#endif