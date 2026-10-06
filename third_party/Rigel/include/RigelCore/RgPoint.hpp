///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgPoint.hpp

#ifndef __RIGEL_POINT__
#define __RIGEL_POINT__
#include "RgVector.hpp"
#include "RgSize.hpp"





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A point.
	///
	/// @tparam	T  	Generic type parameter for point.
	/// @tparam	Dim	Dimension of point.

	template <typename T, unsigned int Dim>
	struct Point
	{
		/// @brief	Defines an alias representing the self
		typedef Point Self;
		/// @brief	Defines an alias representing type of the value
		typedef T	ValueType;
		/// @brief	Defines an alias representing type of the vector
		typedef Vector<T, Dim>	VectorType;

		static const unsigned int Dimension = Dim;  ///< The dimension
		static const unsigned int Size = Dim;   ///< The size

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Point() { for (int i = 0; i < Dim; i++)m[i] = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	v	A T to process.

		_DEV_HOST_DEVICE_ Point(const T* v) { for (int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Point(const Self& rhs) { for (int i = 0; i < Dim; i++)m[i] = rhs.m[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Point(const VectorType& rhs) { for (int i = 0; i < Dim; i++)m[i] = rhs[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ explicit Point(T val) { for (int i = 0; i < Dim; i++)m[i] = val; }
		

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.
		template <typename T2>
		_DEV_HOST_DEVICE_ Point(const Point<T2, Dim>& rhs) { for (int i = 0; i < Dim; i++)m[i] = (T)rhs.m[i]; }


		/// @brief	Destructor
		
		_DEV_HOST_DEVICE_ ~Point() {}


		_DEV_HOST_ Point(std::initializer_list<T> list)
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
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ VectorType operator + (const Self& rhs) const
		{
			VectorType res;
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

		_DEV_HOST_DEVICE_ Self operator + (const VectorType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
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

		_DEV_HOST_DEVICE_ void operator += (const VectorType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ VectorType operator - (const Self& rhs) const
		{
			VectorType res;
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

		_DEV_HOST_DEVICE_ Self operator - (const VectorType& rhs) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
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

		_DEV_HOST_DEVICE_ void operator -= (const VectorType& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= rhs.m[i];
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
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator += (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += val;
			return *this;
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
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator -= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= val;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (const Self& val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res[i] = m[i] * val[i];
			return res;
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
				res[i] = m[i] * val;
			return res;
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
				res[i] = m[i] / val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator *= (const Self& val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] *= val[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator *= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] *= val;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator /= (T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] /= val;
			return *this;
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
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator == (const T* rhs) const
		{
			for (int i = 0; i < Dim; i++)
				if (m[i] != rhs[i]) return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator != (const T* rhs) const
		{
			return !(*this == rhs);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	unary operators
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ const Self& operator + () const { return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - () const {
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = -m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void fill(const T& val) { for (int i = 0; i < Dim; i++)	m[i] = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the given v
		///
		/// @param	v	The v to set.

		_DEV_HOST_ void set(const std::array<T, Dim>& v) { for (int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the given v
		///
		/// @param        	v	The v to set.

		_DEV_HOST_DEVICE_ void set(T* v) { for (int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ unsigned int getSize() const { return Dim; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the dimension
		///
		/// @return	The dimension.

		_DEV_HOST_DEVICE_ unsigned int getDimension() const { return Dim; }
		/// @brief	Zeroes this object
		_DEV_HOST_DEVICE_ void zero() { for (unsigned int i = 0; i < Dim; i++)m[i] = 0.0f; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is zero
		///
		/// @return	True if zero, false if not.

		_DEV_HOST_DEVICE_ bool isZero() const
		{
			for (unsigned int i = 0; i < Dim; i++)
				if (m[i] != 0.0f)
					return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets vector from origin
		///
		/// @return	The vector from origin.

		_DEV_HOST_DEVICE_ VectorType getVectorFromOrigin() const {
			VectorType res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a VectorType
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ operator VectorType () const {
			VectorType res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i];
			return res;
		}

#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			char name[10] = {0};
			for (int i = 0; i < Dim; i++)
			{
				sprintf_s(name, "dim%d", i);
				archive(rgMakeNvp2(name, m[i]));
			}
		}
#endif
		T m[Dim];   ///< The m[ dim]
	};

	
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @param	v1		 	The first Point&lt;float,Dim&gt;
	/// @param	v2		 	The second Point&lt;float,Dim&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.
	template <uint Dim>
	_DEV_HOST_DEVICE_ bool almost_equals(const Point<float, Dim>& v1, const Point<float, Dim>& v2, float tolerance = 1e-5f)
	{
		for (uint c = 0; c < Dim ; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}


#ifndef __SUPPORT_GPU__
	template <uint Dim>
	bool almost_equals(const Point<RgHalf, Dim>& v1, const Point<RgHalf, Dim>& v2, float tolerance = 1e-3f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}
#endif
}



#ifndef __SUPPORT_GPU__


namespace rg
{
	template<typename T, unsigned int Dim >
	std::ostream & operator<<(std::ostream & os, const rg::Point<typename T, Dim > & pt)	
	{
		if (Dim == 1) {
			os << pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
				os << pt[i] << ", ";
			os << pt[Dim - 1];
		}
		return os;
	}



	template<typename T, unsigned int Dim >
	std::wostream & operator<<(std::wostream & os, const rg::Point<typename T, Dim > & pt)  
	{
		if (Dim == 1) {
			os << pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
				os << pt[i] << L", ";
			os << pt[Dim - 1];
		}
		return os;
	}

	

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	is	The is.
	/// @param        	pt	The point.
	///
	/// @return	The shifted result.
	template<typename T, unsigned int Dim >
	std::istream & operator >> (std::istream & is, rg::Point<typename T, Dim > & pt)
	{
		if (Dim == 1) {
			is >> pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
			{
				is >> std::skipws >> pt[i] >> std::skipws;
				is.ignore(1);
			}
			is >> std::skipws >> pt[Dim - 1];
		}
		return is;
	}

	template<typename T, unsigned int Dim >

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @param        	is	The is.
	/// @param        	pt	The point.
	///
	/// @return	The shifted result.

	std::wistream & operator >> (std::wistream & is, rg::Point<typename T, Dim > & pt)
	{
		if (Dim == 1) {
			is >> pt[0];
		}
		else {
			for (unsigned int i = 0; i < Dim - 1; i++)
			{
				is >> std::skipws >> pt[i] >> std::skipws;
				is.ignore(1);
			}
			is >> std::skipws >> pt[Dim - 1];
		}
		return is;
	}
}
#endif





///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Points the given x coordinate
///
/// @param	x	A T to process.
///
/// @return	A rg::Point&lt;T,1&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Point<T, 1> rgPoint(T x) { return rg::Point<T, 1>(&x); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Points
///
/// @param	x	A T to process.
/// @param	y	A T to process.
///
/// @return	A rg::Point&lt;T,2&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Point<T, 2> rgPoint(T x, T y) { T v[2] = { x,y };	return rg::Point<T, 2>(v); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Points
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
///
/// @return	A rg::Point&lt;T,3&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Point<T, 3> rgPoint(T x, T y, T z) { T v[3] = { x,y,z }; return rg::Point<T, 3>(v); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Points
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
/// @param	w	A T to process.
///
/// @return	A rg::Point&lt;T,4&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Point<T, 4> rgPoint(T x, T y, T z, T w) { T v[4] = { x,y,z,w };	return rg::Point<T, 4>(v); }



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 1i
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Point&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Point<int, 1> rgPoint1i(int x) { return rg::Point<int, 1>(&x); }



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 2i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Point&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Point<int, 2> rgPoint2i(int x, int y) { int v[2] = { x,y }; return rg::Point<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 3i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Point&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Point<int, 3> rgPoint3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Point<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 1u
///
/// @param	x	An uint to process.
///
/// @return	A rg::Point&lt;uint,1&gt;

_DEV_HOST_DEVICE_ rg::Point<uint, 1> rgPoint1u(uint x) { return rg::Point<uint, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 2u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
///
/// @return	A rg::Point&lt;uint,2&gt;

_DEV_HOST_DEVICE_ rg::Point<uint, 2> rgPoint2u(uint x, uint y) { uint v[2] = { x,y }; return rg::Point<uint, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 3u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
/// @param	z	An uint to process.
///
/// @return	A rg::Point&lt;uint,3&gt;

_DEV_HOST_DEVICE_ rg::Point<uint, 3> rgPoint3u(uint x, uint y, uint z) { uint v[3] = { x,y,z }; return rg::Point<uint, 3>(v); }







#ifndef __SUPPORT_GPU__
///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 1h
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Point&lt;RgHalf,1&gt;

_DEV_HOST_DEVICE_ rg::Point<RgHalf, 1> rgPoint1h(RgHalf x) { return rg::Point<RgHalf, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 2h
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Point&lt;RgHalf,2&gt;

_DEV_HOST_DEVICE_ rg::Point<RgHalf, 2> rgPoint2h(RgHalf x, RgHalf y) { RgHalf v[2] = { x,y }; return rg::Point<RgHalf, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 3h
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Point&lt;RgHalf,3&gt;

_DEV_HOST_DEVICE_ rg::Point<RgHalf, 3> rgPoint3h(RgHalf x, RgHalf y, RgHalf z) { RgHalf v[3] = { x,y,z }; return rg::Point<RgHalf, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 4h
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Point&lt;RgHalf,4&gt;

_DEV_HOST_DEVICE_ rg::Point<RgHalf, 4> rgPoint4h(RgHalf x, RgHalf y, RgHalf z, RgHalf w) { RgHalf v[4] = { x,y,z,w }; return rg::Point<RgHalf, 4>(v); }
#endif








///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Point&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Point<float, 1> rgPoint1f(float x) { return rg::Point<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Point&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Point<float, 2> rgPoint2f(float x, float y) { float v[2] = { x,y }; return rg::Point<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Point&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Point<float, 3> rgPoint3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Point<float, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Point&lt;float,4&gt;

_DEV_HOST_DEVICE_ rg::Point<float, 4> rgPoint4f(float x, float y, float z, float w) { float v[4] = { x,y,z,w }; return rg::Point<float, 4>(v); }







///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Point&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Point<double, 1> rgPoint1d(double x) { return rg::Point<double, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Point&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Point<double, 2> rgPoint2d(double x, double y) { double v[2] = { x,y }; return rg::Point<double, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Point&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Point<double, 3> rgPoint3d(double x, double y, double z) { double v[3] = { x,y,z }; return rg::Point<double, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	make Point 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Point&lt;float,4&gt;

_DEV_HOST_DEVICE_ rg::Point<double, 4> rgPoint4d(double x, double y, double z, double w) { double v[4] = { x,y,z,w }; return rg::Point<double, 4>(v); }




using RgPoint1i = rg::Point<int, 1>;	///< Defines an alias representing the point 1i
using RgPoint2i = rg::Point<int, 2>;	///< Defines an alias representing the point 2i
using RgPoint3i = rg::Point<int, 3>;	///< Defines an alias representing the point 3i

using RgPoint1u = rg::Point<uint, 1>;	///< Defines an alias representing the point 1u
using RgPoint2u = rg::Point<uint, 2>;	///< Defines an alias representing the point 2u
using RgPoint3u = rg::Point<uint, 3>;	///< Defines an alias representing the point 3u

#ifndef __SUPPORT_GPU__
using RgPoint1h = rg::Point<RgHalf, 1>;	///< Defines an alias representing the point 1h
using RgPoint2h = rg::Point<RgHalf, 2>;	///< Defines an alias representing the point 2h
using RgPoint3h = rg::Point<RgHalf, 3>;	///< Defines an alias representing the point 3h
using RgPoint4h = rg::Point<RgHalf, 4>;	///< Defines an alias representing the point 4h
#endif

using RgPoint1f = rg::Point<float, 1>;	///< Defines an alias representing the point 1f
using RgPoint2f = rg::Point<float, 2>;	///< Defines an alias representing the point 2f
using RgPoint3f = rg::Point<float, 3>;	///< Defines an alias representing the point 3f
using RgPoint4f = rg::Point<float, 4>;	///< Defines an alias representing the point 4f


using RgPoint1d = rg::Point<double, 1>;	///< Defines an alias representing the point 1f
using RgPoint2d = rg::Point<double, 2>;	///< Defines an alias representing the point 2f
using RgPoint3d = rg::Point<double, 3>;	///< Defines an alias representing the point 3f
using RgPoint4d = rg::Point<double, 4>;	///< Defines an alias representing the point 4f


#endif