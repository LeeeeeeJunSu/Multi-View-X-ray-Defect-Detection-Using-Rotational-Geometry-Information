///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgSize.hpp

#ifndef __RIGEL_SIZE_TYPE__
#define __RIGEL_SIZE_TYPE__



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A class representing the N dimensional size.
	///
	/// @tparam	T  	Generic type parameter of size.
	/// @tparam	Dim	Dimension of Size object.
	template <typename T, uint Dim>
	struct Size
	{
	public:
		static const uint Dimension = Dim;  ///< The dimension of the size
		typedef Size	Self;				///< Defines an alias representing the self
		typedef T	SizeValueType;			///< Defines an alias representing type of the size value

		T m[Dim];   ///< The data


		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Size()
		{
			for (int i = 0; i < Dim; i++)
				m[i] = T();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Size(const Self& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = rhs.m[i];
		}

		template <typename T2>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Size(const Size<T2, Dim>& rhs)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = (T)rhs.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	size	The size.

		_DEV_HOST_DEVICE_ Size(const T* size)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = size[i];
		}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ explicit Size(const T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] = val;
		}



		_DEV_HOST_ Size(std::initializer_list<T> list)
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




		_DEV_HOST_DEVICE_ ~Size()
		{}  

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void fill(const T& val) { for (int i = 0; i < Dim; i++)	m[i] = val; }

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


		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T& operator[](int idx)
		{
			return m[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T operator[](int idx) const
		{
			return m[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(const Self& val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + val.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(const Self& val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - val.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void	operator+=(const Self& val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += val.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void	operator-=(const Self& val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= val.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator+(T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] + val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator-(T val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] - val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void	operator+=(T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void	operator-=(T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	vec	The vector.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self	operator*(const Self & vec) const
		{
			Size result;
			for (uint i = 0; i < Dim; i++)
				result[i] = m[i] * vec.m[i];
			return result;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	vec	The vector.

		_DEV_HOST_DEVICE_ void	operator*=(const Self & vec)
		{
			for (uint i = 0; i < Dim; i++)
				m[i] *= vec.m[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator*(T val) const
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

		_DEV_HOST_DEVICE_ void	operator*=(T val)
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

		_DEV_HOST_DEVICE_ Self operator/(T val) const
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

		_DEV_HOST_DEVICE_ void	operator/=(T val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] /= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator/(const Self& val) const
		{
			Self res;
			for (int i = 0; i < Dim; i++)
				res.m[i] = m[i] / val[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void	operator/=(const Self& val)
		{
			for (int i = 0; i < Dim; i++)
				m[i] /= val[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is zero
		///
		/// @return	True if zero, false if not.

		_DEV_HOST_DEVICE_ bool isZero() const {
			for (int i = 0; i < Dim; i++)
			{
				if (m[i] != 0.0f)
					return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the area
		///
		/// @return	The area.

		_DEV_HOST_DEVICE_ T getArea() const
		{
			T val = (T)1;
			for (int i = 0; i < Dim; i++)
				val *= m[i];
			return val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the dimension
		///
		/// @return	The dimension.

		_DEV_HOST_DEVICE_ uint getDimension() const { return Dim; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator == (const rg::Size<T, Dim>& rhs) const
		{
			for (int i = 0; i < Dim; i++)
			{
				if (m[i] != rhs.m[i])
					return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator !=(const rg::Size<T, Dim>& rhs) const
		{
			return !(*this == rhs);
		}

#ifndef __SUPPORT_GPU__
		template <typename Archive>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.

		void serialize(Archive& archive)
		{
			char name[10] = { 0 };
			for (int i = 0; i < Dim; i++)
			{
				sprintf_s(name, "dim%d", i);
				archive(rgMakeNvp2(name, m[i]));
			}
		}
#endif
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @tparam	Dim	Dimension of data type
	/// @param	v1		 	The first Size&lt;float,Dim&gt;
	/// @param	v2		 	The second Size&lt;float,Dim&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.
	///
	/// ### tparam	Dim	Dimension of data type

	template <uint Dim>
	_DEV_HOST_DEVICE_ bool almost_equals(const Size<float, Dim>& v1, const Size<float, Dim>& v2, float tolerance = 1e-5f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}

#ifndef __SUPPORT_GPU__
	template <uint Dim>
	inline bool almost_equals(const Size<RgHalf, Dim>& v1, const Size<RgHalf, Dim>& v2, float tolerance = 1e-3f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}


	template<typename T, uint NDimension>
	std::ostream & operator<<(std::ostream & os, const rg::Size<T, NDimension> & vct)   
	{
		if (NDimension == 1)
		{
			os << vct[0];
		}
		else
		{
			for (uint i = 0; i < NDimension - 1; i++)
				os << vct[i] << ", ";
			os << vct[NDimension - 1];
		}
		return os;
	}

	template<typename T, uint NDimension>
	std::wostream & operator<<(std::wostream & os, const rg::Size<T, NDimension> & vct) 
	{
		if (NDimension == 1)
		{
			os << vct[0];
		}
		else
		{
			for (uint i = 0; i < NDimension - 1; i++)
				os << vct[i] << L", ";
			os << vct[NDimension - 1];
		}
		return os;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of data type
	/// @param         is	The input stream.
	/// @param         pt	The point.
	///
	/// @return	The shifted result.

	template<typename T, unsigned int Dim >
	std::istream & operator >> (std::istream & is, rg::Size<typename T, Dim > & pt)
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
	/// @tparam	Dim	Dimension of data type
	/// @param         is	The input stream.
	/// @param         pt	The point.
	///
	/// @return	The shifted result.

	template<typename T, unsigned int Dim >
	std::wistream & operator >> (std::wistream & is, rg::Size<typename T, Dim > & pt)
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
/// @brief	Size 1u
///
/// @param	x	An uint to process.
///
/// @return	A rg::Size&lt;uint,1&gt;

_DEV_HOST_DEVICE_ rg::Size<uint, 1> rgSize1u(uint x) { return rg::Size<uint, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 2u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
///
/// @return	A rg::Size&lt;uint,2&gt;

_DEV_HOST_DEVICE_ rg::Size<uint, 2> rgSize2u(uint x, uint y) { uint v[2] = { x,y }; return rg::Size<uint, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 3u
///
/// @param	x	An uint to process.
/// @param	y	An uint to process.
/// @param	z	An uint to process.
///
/// @return	A rg::Size&lt;uint,3&gt;

_DEV_HOST_DEVICE_ rg::Size<uint, 3> rgSize3u(uint x, uint y, uint z) { uint v[3] = { x,y,z }; return rg::Size<uint, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 1u 64
///
/// @param	x	An uint64 to process.
///
/// @return	A rg::Size&lt;uint64,1&gt;

_DEV_HOST_DEVICE_ rg::Size<uint64, 1> rgSize1u64(uint64 x) { return rg::Size<uint64, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 2u 64
///
/// @param	x	An uint64 to process.
/// @param	y	An uint64 to process.
///
/// @return	A rg::Size&lt;uint64,2&gt;

_DEV_HOST_DEVICE_ rg::Size<uint64, 2> rgSize2u64(uint64 x, uint64 y) { uint64 v[2] = { x,y }; return rg::Size<uint64, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 3u 64
///
/// @param	x	An uint64 to process.
/// @param	y	An uint64 to process.
/// @param	z	An uint64 to process.
///
/// @return	A rg::Size&lt;uint64,3&gt;

_DEV_HOST_DEVICE_ rg::Size<uint64, 3> rgSize3u64(uint64 x, uint64 y, uint64 z) { uint64 v[3] = { x,y,z }; return rg::Size<uint64, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 1i
///
/// @param	x	The x size.
///
/// @return	A rg::Size&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Size<int, 1> rgSize1i(int x) { return rg::Size<int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 2i
///
/// @param	x	The x size.
/// @param	y	The y size.
///
/// @return	A rg::Size&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Size<int, 2> rgSize2i(int x, int y) { int v[2] = { x,y }; return rg::Size<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 3i
///
/// @param	x	The x size.
/// @param	y	The y size.
/// @param	z	The z size.
///
/// @return	A rg::Size&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Size<int, 3> rgSize3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Size<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 1f
///
/// @param	x	The x size.
///
/// @return	A rg::Size&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Size<float, 1> rgSize1f(float x) { return rg::Size<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 2f
///
/// @param	x	The x size.
/// @param	y	The y size.
///
/// @return	A rg::Size&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Size<float, 2> rgSize2f(float x, float y) { float v[2] = { x,y }; return rg::Size<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Size 3f
///
/// @param	x	The x size.
/// @param	y	The y size.
/// @param	z	The z size.
///
/// @return	A rg::Size&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Size<float, 3> rgSize3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Size<float, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sizes the given x size
///
/// @tparam	T	Generic type parameter.
/// @param	x	The x size.
///
/// @return	A rg::Size&lt;T,1&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Size<T, 1> rgSize(T x) { return rg::Size<T, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sizes
///
/// @tparam	T	Generic type parameter.
/// @param	x	The x size.
/// @param	y	The y size.
///
/// @return	A rg::Size&lt;T,2&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Size<T, 2> rgSize(T x, T y) { T v[2] = { x,y }; return rg::Size<T, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sizes
///
/// @tparam	T	Generic type parameter.
/// @param	x	The x size.
/// @param	y	The y size.
/// @param	z	The z size.
///
/// @return	A rg::Size&lt;T,3&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Size<T, 3> rgSize(T x, T y, T z) { T v[3] = { x,y,z };	return rg::Size<T, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sizes
///
/// @tparam	T	Generic type parameter.
/// @param	x	The x size.
/// @param	y	The y size.
/// @param	z	The z size.
/// @param	w	The w size.
///
/// @return	A rg::Size&lt;T,4&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Size<T, 4> rgSize(T x, T y, T z, T w) { T v[4] = { x,y,z,w }; return rg::Size<T, 4>(v); }




/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 1u
typedef rg::Size<uint, 1>	RgSize1u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 1i
typedef rg::Size<int, 1>	RgSize1i;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 1f
typedef rg::Size<float, 1>	RgSize1f;


typedef rg::Size<double, 1>	RgSize1d;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 2u
typedef rg::Size<uint, 2>	RgSize2u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 2i
typedef rg::Size<int, 2>	RgSize2i;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 2f
typedef rg::Size<float, 2>	RgSize2f;

typedef rg::Size<double, 2>	RgSize2d;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 3u
typedef rg::Size<uint, 3>	RgSize3u;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 3i
typedef rg::Size<int, 3>	RgSize3i;

/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the size 3f
typedef rg::Size<float, 3>	RgSize3f;


typedef rg::Size<double, 3>	RgSize3d;

#endif