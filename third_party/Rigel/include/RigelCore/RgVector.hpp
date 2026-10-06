///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgVector.hpp

#ifndef __RIGEL_VECTOR__
#define __RIGEL_VECTOR__




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A vector with fixed size
	template <typename T, unsigned int Dim>
	struct Vector
	{
	public:
		static const unsigned int Size = Dim;		///< The size
		static const unsigned int Dimension = Dim;  ///< The dimension
		/// @brief	Defines an alias representing the self
		typedef Vector	Self;
		/// @brief	Defines an alias representing type of the vector value
		typedef T	VectorValueType;


		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Vector() { for (unsigned int i = 0; i < Dim; i++)m[i] = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	v	A T to process.

		_DEV_HOST_DEVICE_ Vector(const T* v) { for (unsigned int i = 0; i < Dim; i++)m[i] = v[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	v	A T to process.

		_DEV_HOST_DEVICE_ explicit Vector(const T& v) { for (unsigned int i = 0; i < Dim; i++)m[i] = v; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Vector(const Self& rhs) { for (unsigned int i = 0; i < Dim; i++)m[i] = rhs.m[i]; }



		_DEV_HOST_ Vector(std::initializer_list<T> list)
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
		_DEV_HOST_DEVICE_ Vector(const Vector<T2, Dim>& rhs) { for (int i = 0; i < Dim; i++)m[i] = (T)rhs.m[i]; }


		/// @brief	Destructor
		
		_DEV_HOST_DEVICE_ ~Vector() {}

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
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const Self& rhs) {
			if (this == &rhs)
				return *this;
			for (unsigned int i = 0; i < Dim; i++)
				m[i] = rhs.m[i];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(T rhs) {
			for (unsigned int i = 0; i < Dim; i++)
				m[i] = rhs;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const T* rhs) {
			for (unsigned int i = 0; i < Dim; i++)
				m[i] = rhs[i];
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
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const Self& rhs) const
		{
			Self res;
			for (unsigned int i = 0; i < Dim; i++)
				res.m[i] = m[i] + rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator += (const Self& rhs)
		{
			for (unsigned int i = 0; i < Dim; i++)
				m[i] += rhs.m[i];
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
			for (unsigned int i = 0; i < Dim; i++)
				res.m[i] = m[i] - rhs.m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ void operator -= (const Self& rhs)
		{
			for (unsigned int i = 0; i < Dim; i++)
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
			for (unsigned int i = 0; i < Dim; i++)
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
			for (unsigned int i = 0; i < Dim; i++)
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
			for (unsigned int i = 0; i < Dim; i++)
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
			for (unsigned int i = 0; i < Dim; i++)
				m[i] -= val;
			return *this;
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
			for (unsigned int i = 0; i < Dim; i++)
				res.m[i] = m[i] * val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator *= (T val)
		{
			for (unsigned int i = 0; i < Dim; i++)
				m[i] *= val;
			return *this;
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
			for (unsigned int i = 0; i < Dim; i++)
				res.m[i] = m[i] / val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self& operator /= (T val)
		{
			for (unsigned int i = 0; i < Dim; i++)
				m[i] /= val;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Elementwise Product of two vector
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (const Self& val) const
		{
			Self v;
			for (unsigned int i = 0; i < Dim; i++)
				v[i] = m[i] * val[i];
			return v;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Elementwise Product of two vector
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator *= (const Self& val)
		{
			for (unsigned int i = 0; i < Dim; i++)
				m[i] *= val[i];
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
			for (unsigned int i = 0; i < Dim; i++)
				res.m[i] = -m[i];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator == (const Self& rhs) const
		{
			for (int i = 0; i < Dim; i++)
				if (m[i] != rhs.m[i]) return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator != (const Self& rhs) const
		{
			return !(*this == rhs);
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
		/// @brief	Gets the normalise
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ float norm() const
		{
			float n = 0.0f;
			for (unsigned int i = 0; i < Dim; i++)
				n += float(m[i] * m[i]);
			return ::sqrt(n);
		}

		_DEV_HOST_DEVICE_ float length() const	/// Alias of norm
		{
			float n = 0.0f;
			for (unsigned int i = 0; i < Dim; i++)
				n += float(m[i] * m[i]);
			return ::sqrt(n);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Squared normalise
		///
		/// @return	A float.

		_DEV_HOST_DEVICE_ float squaredNorm() const
		{
			float n = 0.0f;
			for (unsigned int i = 0; i < Dim; i++)
				n += (m[i] * m[i]);
			return n;
		}


		/// @brief	Normalizes this object
		_DEV_HOST_DEVICE_ void normalize()
		{
			float n = norm();
			if (n == 0)
				return;
			for (unsigned int i = 0; i < Dim; i++)
				m[i] /= n;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void fill(const T& val) { for (int i = 0; i < Dim; i++)	m[i] = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the given value
		///
		/// @param	val	The Value to set.

		_DEV_HOST_ void set(const std::array<T,Dim>& val) { for (int i = 0; i < Dim; i++)	m[i] = val[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'x' is equal
		///
		/// @param	x	A Self to process.
		///
		/// @return	True if equal, false if not.

		_DEV_HOST_DEVICE_ bool isEqual(const Self& x) const
		{
			for (int i = 0; i < Dim; i++)
				if (m[i] != x[i])
					return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'x' is equal
		///
		/// @param	x  	A Self to process.
		/// @param	tol	The tolerance.
		///
		/// @return	True if equal, false if not.

		_DEV_HOST_DEVICE_ bool isEqual(const Self& x, float tol) const
		{
			for (int i = 0; i < Dim; i++)
				if (::abs(float(m[i] - x[i])) > tol)
					return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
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
	/// @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @param	v1		 	The first Vector&lt;float,Dim&gt;
	/// @param	v2		 	The second Vector&lt;float,Dim&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.
	template <uint Dim>
	_DEV_HOST_DEVICE_ bool almost_equals(const Vector<float, Dim>& v1, const Vector<float, Dim>& v2, float tolerance = 1e-5f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}
	

#ifndef __SUPPORT_GPU__
	template <uint Dim>
	inline bool almost_equals(const Vector<RgHalf, Dim>& v1, const Vector<RgHalf, Dim>& v2, float tolerance = 1e-3f)
	{
		for (uint c = 0; c < Dim; c++)
			if (fabs(v1[c] - v2[c]) > tolerance)
				return false;
		return true;
	}


	template <typename T, unsigned int Dim>
	std::ostream & operator<<(std::ostream & os, const rg::Vector< T, Dim > & vct)  
	{
		if (Dim == 1)
		{
			os << vct[0];
		}
		else
		{
			for (unsigned int i = 0; i < Dim - 1; i++)
				os << vct[i] << ", ";
			os << vct[Dim - 1];
		}
		return os;
	}


	template <typename T, unsigned int Dim>
	std::wostream & operator<<(std::wostream & os, const rg::Vector< T, Dim > & vct)	
	{
		if (Dim == 1)
		{
			os << vct[0];
		}
		else
		{
			for (unsigned int i = 0; i < Dim - 1; i++)
				os << vct[i] << L", ";
			os << vct[Dim - 1];
		}
		return os;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Convert this object into a string representation
	///
	/// @param	vec	The vector.
	///
	/// @return	A rg::String that represents this object.

	template<typename T, uint NDimension>
	rg::String toString(const rg::Vector<T, NDimension>& vec)
	{
		std::wostringstream os;
		if (NDimension == 1)
		{
			os << vec[0];
		}
		else
		{
			for (uint i = 0; i < NDimension - 1; i++)
				os << vec[i] << L", ";
			os << vec[NDimension - 1];
		}
		return rg::String(os.str().c_str());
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
	std::istream & operator >> (std::istream & is, rg::Vector<typename T, Dim > & pt)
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
	/// @param        	is	The is.
	/// @param        	pt	The point.
	///
	/// @return	The shifted result.
	template<typename T, unsigned int Dim >
	std::wistream & operator >> (std::wistream & is, rg::Vector<typename T, Dim > & pt)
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





/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 1i
typedef rg::Vector<int, 1>	RgVec1i;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 2i
typedef rg::Vector<int, 2>	RgVec2i;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 3i
typedef rg::Vector<int, 3>	RgVec3i;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 4i
typedef rg::Vector<int, 4>	RgVec4i;


/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 1f
typedef rg::Vector<float, 1>	RgVec1f;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 2f
typedef rg::Vector<float, 2>	RgVec2f;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 3f
typedef rg::Vector<float, 3>	RgVec3f;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 4f
typedef rg::Vector<float, 4>	RgVec4f;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 5f
typedef rg::Vector<float, 5>	RgVec5f;




typedef rg::Vector<double, 1>	RgVec1d;
typedef rg::Vector<double, 2>	RgVec2d;
typedef rg::Vector<double, 3>	RgVec3d;
typedef rg::Vector<double, 4>	RgVec4d;
typedef rg::Vector<double, 5>	RgVec5d;




#ifndef __SUPPORT_GPU__
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 1h
typedef rg::Vector<RgHalf, 1>	RgVec1h;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 2h
typedef rg::Vector<RgHalf, 2>	RgVec2h;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 3h
typedef rg::Vector<RgHalf, 3>	RgVec3h;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 4h
typedef rg::Vector<RgHalf, 4>	RgVec4h;
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the vector 5h
typedef rg::Vector<RgHalf, 5>	RgVec5h;
#endif

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 1i
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Vector&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 1> rgVec1i(int x) { return rg::Vector<int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 2i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Vector&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 2> rgVec2i(int x, int y) { int v[2] = { x,y }; return rg::Vector<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 3i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Vector&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 3> rgVec3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Vector<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Vector&lt;int,4&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 4> rgVec4i(int x, int y, int z, int w) { int v[4] = { x,y,z,w }; return rg::Vector<int, 4>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Vector&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 1> rgVec1f(float x) { return rg::Vector<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Vector&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 2> rgVec2f(float x, float y) { float v[2] = { x,y }; return rg::Vector<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Vector&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 3> rgVec3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Vector<float, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Vector&lt;float,4&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 4> rgVec4f(float x, float y, float z, float w) { float v[4] = { x,y,z,w }; return rg::Vector<float, 4>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
/// @param	q	A float to process.
///
/// @return	A rg::Vector&lt;float,5&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 5> rgVec5f(float x, float y, float z, float w, float q) { float v[5] = { x,y,z,w,q }; return rg::Vector<float, 5>(v); }






#ifndef __SUPPORT_GPU__


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Vector&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 1> rgVec1h(RgHalf x) { return rg::Vector<RgHalf, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Vector&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 2> rgVec2h(RgHalf x, RgHalf y) { RgHalf v[2] = { x,y }; return rg::Vector<RgHalf, 2>(v); }
_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 2> rgVec2h(float x, float y) { RgHalf v[2] = { (RgHalf)x,(RgHalf)y }; return rg::Vector<RgHalf, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Vector&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 3> rgVec3h(RgHalf x, RgHalf y, RgHalf z) { RgHalf v[3] = { x,y,z }; return rg::Vector<RgHalf, 3>(v); }
_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 3> rgVec3h(float x, float y, float z) { RgHalf v[3] = { (RgHalf)x,(RgHalf)y,(RgHalf)z }; return rg::Vector<RgHalf, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Vector&lt;float,4&gt;

_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 4> rgVec4h(RgHalf x, RgHalf y, RgHalf z, RgHalf w) { RgHalf v[4] = { x,y,z,w }; return rg::Vector<RgHalf, 4>(v); }
_DEV_HOST_DEVICE_ rg::Vector<RgHalf, 4> rgVec4h(float x, float y, float z, float w) { RgHalf v[4] = { (RgHalf)x,(RgHalf)y,(RgHalf)z,(RgHalf)w }; return rg::Vector<RgHalf, 4>(v); }

#endif


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vectors the given x coordinate
///
/// @param	x	A T to process.
///
/// @return	A rg::Vector&lt;T,1&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 1> rgVec(T x) { return rg::Vector<T, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vecs
///
/// @param	x	A T to process.
/// @param	y	A T to process.
///
/// @return	A rg::Vector&lt;T,2&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 2> rgVec(T x, T y) { T v[2] = { x,y }; return rg::Vector<T, 2>(v); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vecs
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
///
/// @return	A rg::Vector&lt;T,3&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 3> rgVec(T x, T y, T z) { T v[3] = { x,y,z };	return rg::Vector<T, 3>(v); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vecs
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
/// @param	w	A T to process.
///
/// @return	A rg::Vector&lt;T,4&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 4> rgVec(T x, T y, T z, T w) { T v[4] = { x,y,z,w }; return rg::Vector<T, 4>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 1i
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Vector&lt;int,1&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 1> rgVector1i(int x) { return rg::Vector<int, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 2i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Vector&lt;int,2&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 2> rgVector2i(int x, int y) { int v[2] = { x,y }; return rg::Vector<int, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 3i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Vector&lt;int,3&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 3> rgVector3i(int x, int y, int z) { int v[3] = { x,y,z }; return rg::Vector<int, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4i
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Vector&lt;int,4&gt;

_DEV_HOST_DEVICE_ rg::Vector<int, 4> rgVector4i(int x, int y, int z, int w) { int v[4] = { x,y,z,w }; return rg::Vector<int, 4>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 1f
///
/// @param	x	The x coordinate.
///
/// @return	A rg::Vector&lt;float,1&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 1> rgVector1f(float x) { return rg::Vector<float, 1>(&x); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 2f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
///
/// @return	A rg::Vector&lt;float,2&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 2> rgVector2f(float x, float y) { float v[2] = { x,y }; return rg::Vector<float, 2>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 3f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
///
/// @return	A rg::Vector&lt;float,3&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 3> rgVector3f(float x, float y, float z) { float v[3] = { x,y,z }; return rg::Vector<float, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector 4f
///
/// @param	x	The x coordinate.
/// @param	y	The y coordinate.
/// @param	z	The z coordinate.
/// @param	w	The width.
///
/// @return	A rg::Vector&lt;float,4&gt;

_DEV_HOST_DEVICE_ rg::Vector<float, 4> rgVector4f(float x, float y, float z, float w) { float v[4] = { x,y,z,w }; return rg::Vector<float, 4>(v); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vectors the given x coordinate
///
/// @param	x	A T to process.
///
/// @return	A rg::Vector&lt;T,1&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 1> rgVector(T x) { return rg::Vector<T, 1>(&x); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vectors
///
/// @param	x	A T to process.
/// @param	y	A T to process.
///
/// @return	A rg::Vector&lt;T,2&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 2> rgVector(T x, T y) { T v[2] = { x,y }; return rg::Vector<T, 2>(v); }



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vectors
///
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
///
/// @return	A rg::Vector&lt;T,3&gt;
template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 3> rgVector(T x, T y, T z) { T v[3] = { x,y,z };	return rg::Vector<T, 3>(v); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vectors
///
/// @tparam	T	Generic type parameter.
/// @param	x	A T to process.
/// @param	y	A T to process.
/// @param	z	A T to process.
/// @param	w	A T to process.
///
/// @return	A rg::Vector&lt;T,4&gt;

template <typename T>
_DEV_HOST_DEVICE_ rg::Vector<T, 4> rgVector(T x, T y, T z, T w) { T v[4] = { x,y,z,w }; return rg::Vector<T, 4>(v); }

#endif

