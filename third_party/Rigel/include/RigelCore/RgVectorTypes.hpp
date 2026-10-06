///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgVectorTypes.hpp

#ifndef __RG_VECTOR_TYPES__
#define __RG_VECTOR_TYPES__





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	An xy.
	///
	/// @tparam	T	Generic type parameter of vector elements.

	template <typename T>
	struct RgXY
	{
		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the y coordinate
		///
		/// @return	The y coordinate.

		T x, y;

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ RgXY() { x = y = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXY(T val) { x = y = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.

		_DEV_HOST_DEVICE_ RgXY(T x_, T y_) : x(x_), y(y_) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXY(const RgXY& rhs) : x(rhs.x), y(rhs.y) {}

		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXY(U val) { x = y = (T)val; }
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.

		_DEV_HOST_DEVICE_ RgXY(U x_, U y_) : x((T)x_), y((T)y_) {}
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXY(const RgXY<U>& rhs) : x((T)rhs.x), y((T)rhs.y) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXY& operator=(const RgXY& rhs) { x = rhs.x;	y = rhs.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXY& operator=(T rhs) { x = y = rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const RgXY& rhs) const { return x == rhs.x && y == rhs.y; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const RgXY& rhs) const { return x != rhs.x || y != rhs.y; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator-() const { return RgXY(-x, -y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator+(const RgXY& val) const { return RgXY(x + val.x, y + val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator+(T val) const { return RgXY(x + val, y + val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator+=(const RgXY& val) { x += val.x, y += val.y;  return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator+=(T val) { x += val; y += val; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator-(const RgXY& val) const { return RgXY(x - val.x, y - val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator-(T val) const { return RgXY(x - val, y - val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator-=(const RgXY& val) { x -= val.x, y -= val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator-=(T val) { x -= val; y -= val; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator*(const RgXY& val) const { return RgXY(x * val.x, y * val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator*(T val) const { return RgXY(x * val, y * val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator*=(const RgXY& val) { x *= val.x, y *= val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator*=(T val) { x *= val; y *= val; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator/(const RgXY& val) const { return RgXY(x / val.x, y / val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY operator/(T val) const { return RgXY(x / val, y / val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator/=(const RgXY& val) { x /= val.x, y /= val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXY& operator/=(T val) { x /= val; y /= val; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator=(U rhs) { x = y = (T)rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator+(U val) const { return RgXY(x + (T)val, y + (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator+=(U val) { x += (T)val;	y += (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator-(U val) const { return RgXY(x - (T)val, y - (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator-=(U val) { x -= (T)val;	y -= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator*(U val) const { return RgXY(x * (T)val, y * (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator*=(U val) { x *= (T)val;	y *= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator/(U val) const { return RgXY(x / (T)val, y / (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator/=(U val) { x /= (T)val;	y /= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator=(const RgXY<U>& rhs) { x = (T)rhs.x; y = (T)rhs.y; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator+(const RgXY<U>& val) const { return RgXY(x + (T)val.x, y + (T)val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator+=(const RgXY<U>& val) { x += (T)val.x;	y += (T)val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator-(const RgXY<U>& val) const { return RgXY(x - (T)val.x, y - (T)val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator-=(const RgXY<U>& val) { x -= (T)val.x;	y -= (T)val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator*(const RgXY<U>& val) const { return RgXY(x * (T)val.x, y * (T)val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator*=(const RgXY<U>& val) { x *= (T)val.x;	y *= (T)val.y;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY operator/(const RgXY<U>& val) const { return RgXY(x / (T)val.x, y / (T)val.y); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXY& operator/=(const RgXY<U>& val) { x /= (T)val.x;	y /= (T)val.y;	return *this; }
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	An xyz.
	///
	/// @tparam	T	Generic type parameter of vector elements.

	template <typename T>
	struct RgXYZ
	{
		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the z coordinate
		///
		/// @return	The z coordinate.

		T x, y, z;

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ RgXYZ() { x = y = z = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXYZ(T val) { x = y = z = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.
		/// @param	z_	The z coordinate.

		_DEV_HOST_DEVICE_ RgXYZ(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXYZ(const RgXYZ& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXYZ(U val) { x = y = z = (T)val; }
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.
		/// @param	z_	The z coordinate.

		_DEV_HOST_DEVICE_ RgXYZ(U x_, U y_, U z_) : x((T)x_), y((T)y_), z((T)z_) {}
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXYZ(const RgXYZ<U>& rhs) : x((T)rhs.x), y((T)rhs.y), z((T)rhs.z) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXYZ& operator=(const RgXYZ& rhs) { x = rhs.x;	y = rhs.y;	z = rhs.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXYZ& operator=(T rhs) { x = y = z = rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const RgXYZ& rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const RgXYZ& rhs) const { return x != rhs.x || y != rhs.y || z != rhs.z; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator-() const { return RgXYZ(-x, -y, -z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator+(const RgXYZ& val) const { return RgXYZ(x + val.x, y + val.y, z + val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator+(T val) const { return RgXYZ(x + val, y + val, z + val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator+=(const RgXYZ& val) { x += val.x, y += val.y, z += val.z;  return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator+=(T val) { x += val; y += val; z += val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator-(const RgXYZ& val) const { return RgXYZ(x - val.x, y - val.y, z - val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator-(T val) const { return RgXYZ(x - val, y - val, z - val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator-=(const RgXYZ& val) { x -= val.x, y -= val.y, z -= val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator-=(T val) { x -= val; y -= val; z -= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator*(const RgXYZ& val) const { return RgXYZ(x * val.x, y * val.y, z * val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator*(T val) const { return RgXYZ(x * val, y * val, z * val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator*=(const RgXYZ& val) { x *= val.x, y *= val.y, z *= val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator*=(T val) { x *= val; y *= val; z *= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator/(const RgXYZ& val) const { return RgXYZ(x / val.x, y / val.y, z / val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ operator/(T val) const { return RgXYZ(x / val, y / val, z / val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator/=(const RgXYZ& val) { x /= val.x, y /= val.y, z /= val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZ& operator/=(T val) { x /= val; y /= val; z /= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator=(U rhs) { x = y = z = (T)rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator+(U val) const { return RgXYZ(x + (T)val, y + (T)val, z + (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator+=(U val) { x += (T)val;	y += (T)val;	z += (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator-(U val) const { return RgXYZ(x - (T)val, y - (T)val, z - (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator-=(U val) { x -= (T)val;	y -= (T)val;	z -= (T)val; return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator*(U val) const { return RgXYZ(x * (T)val, y * (T)val, z * (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator*=(U val) { x *= (T)val;	y *= (T)val;	z *= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator/(U val) const { return RgXYZ(x / (T)val, y / (T)val, z / (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator/=(U val) { x /= (T)val;	y /= (T)val;	z /= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator=(const RgXYZ<U>& rhs) { x = (T)rhs.x; y = (T)rhs.y; z = (T)rhs.z; 	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator+(const RgXYZ<U>& val) const { return RgXYZ(x + (T)val.x, y + (T)val.y, z + (T)val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator+=(const RgXYZ<U>& val) { x += (T)val.x;	y += (T)val.y;	z += (T)val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator-(const RgXYZ<U>& val) const { return RgXYZ(x - (T)val.x, y - (T)val.y, z - (T)val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator-=(const RgXYZ<U>& val) { x -= (T)val.x;	y -= (T)val.y;	z -= (T)val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator*(const RgXYZ<U>& val) const { return RgXYZ(x * (T)val.x, y * (T)val.y, z * (T)val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator*=(const RgXYZ<U>& val) { x *= (T)val.x;	y *= (T)val.y;	z *= (T)val.z;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ operator/(const RgXYZ<U>& val) const { return RgXYZ(x / (T)val.x, y / (T)val.y, z / (T)val.z); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZ& operator/=(const RgXYZ<U>& val) { x /= (T)val.x;	y /= (T)val.y;	z /= (T)val.z;	return *this; }
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	An xyzw.
	///
	/// @tparam	T	Generic type parameter of vector elements.

	template <typename T>
	struct RgXYZW
	{
		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the w
		///
		/// @return	The w.

		T x, y, z, w;

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ RgXYZW() { x = y = z = w = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXYZW(T val) { x = y = z = w = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.
		/// @param	z_	The z coordinate.
		/// @param	w_	The w.

		_DEV_HOST_DEVICE_ RgXYZW(T x_, T y_, T z_, T w_) : x(x_), y(y_), z(z_), w(w_) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXYZW(const RgXYZW& rhs) : x(rhs.x), y(rhs.y), z(rhs.z), w(rhs.w) {}

		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ RgXYZW(U val) { x = y = z = w = (T)val; }
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	x_	The x coordinate.
		/// @param	y_	The y coordinate.
		/// @param	z_	The z coordinate.
		/// @param	w_	The w.

		_DEV_HOST_DEVICE_ RgXYZW(U x_, U y_, U z_, U w_) : x((T)x_), y((T)y_), z((T)z_), w((T)w_) {}
		template <typename U>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RgXYZW(const RgXYZW<U>& rhs) : x((T)rhs.x), y((T)rhs.y), z((T)rhs.z), w((T)rhs.w) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXYZW& operator=(const RgXYZW& rhs) { x = rhs.x;	y = rhs.y;	z = rhs.z;	w = rhs.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RgXYZW& operator=(T rhs) { x = y = z = w = rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const RgXYZW& rhs) const { return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const RgXYZW& rhs) const { return x != rhs.x || y != rhs.y || z != rhs.z || w != rhs.w; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator-() const { return RgXYZW(-x, -y, -z, -w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator+(const RgXYZW& val) const { return RgXYZW(x + val.x, y + val.y, z + val.z, w + val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator+(T val) const { return RgXYZW(x + val, y + val, z + val, w + val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator+=(const RgXYZW& val) { x += val.x, y += val.y, z += val.z, w += val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator+=(T val) { x += val; y += val; z += val;	w += val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator-(const RgXYZW& val) const { return RgXYZW(x - val.x, y - val.y, z - val.z, w - val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator-(T val) const { return RgXYZW(x - val, y - val, z - val, w - val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator-=(const RgXYZW& val) { x -= val.x, y -= val.y, z -= val.z, w -= val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator-=(T val) { x -= val; y -= val; z -= val;	w -= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator*(const RgXYZW& val) const { return RgXYZW(x * val.x, y * val.y, z * val.z, w * val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator*(T val) const { return RgXYZW(x * val, y * val, z * val, w * val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator*=(const RgXYZW& val) { x *= val.x, y *= val.y, z *= val.z, w *= val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator*=(T val) { x *= val; y *= val; z *= val;	w *= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator/(const RgXYZW& val) const { return RgXYZW(x / val.x, y / val.y, z / val.z, w / val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW operator/(T val) const { return RgXYZW(x / val, y / val, z / val, w / val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator/=(const RgXYZW& val) { x /= val.x, y /= val.y, z /= val.z, w /= val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RgXYZW& operator/=(T val) { x /= val; y /= val; z /= val;	w /= val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator=(U rhs) { x = y = z = w = (T)rhs;		return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator+(U val) const { return RgXYZW(x + (T)val, y + (T)val, z + (T)val, w + (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator+=(U val) { x += (T)val;	y += (T)val;	z += (T)val;	w += (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator-(U val) const { return RgXYZW(x - (T)val, y - (T)val, z - (T)val, w - (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator-=(U val) { x -= (T)val;	y -= (T)val;	z -= (T)val;	w -= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator*(U val) const { return RgXYZW(x * (T)val, y * (T)val, z * (T)val, w * (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator*=(U val) { x *= (T)val;	y *= (T)val;	z *= (T)val;	w *= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator/(U val) const { return RgXYZW(x / (T)val, y / (T)val, z / (T)val, w / (T)val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator/=(U val) { x /= (T)val;	y /= (T)val;	z /= (T)val;	w /= (T)val;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator=(const RgXYZW<U>& rhs) { x = (T)rhs.x; y = (T)rhs.y; z = (T)rhs.z; w = (T)rhs.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator+(const RgXYZW<U>& val) const { return RgXYZW(x + (T)val.x, y + (T)val.y, z + (T)val.z, w + (T)val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator+=(const RgXYZW<U>& val) { x += (T)val.x;	y += (T)val.y;	z += (T)val.z;	w += (T)val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator-(const RgXYZW<U>& val) const { return RgXYZW(x - (T)val.x, y - (T)val.y, z - (T)val.z, w - (T)val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator-=(const RgXYZW<U>& val) { x -= (T)val.x;	y -= (T)val.y;	z -= (T)val.z;	w -= (T)val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator*(const RgXYZW<U>& val) const { return RgXYZW(x * (T)val.x, y * (T)val.y, z * (T)val.z, w * (T)val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator*=(const RgXYZW<U>& val) { x *= (T)val.x;	y *= (T)val.y;	z *= (T)val.z;	w *= (T)val.w;	return *this; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW operator/(const RgXYZW<U>& val) const { return RgXYZW(x / (T)val.x, y / (T)val.y, z / (T)val.z, w / (T)val.w); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @tparam	U	Generic type parameter.
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		template <typename U>	_DEV_HOST_DEVICE_ RgXYZW& operator/=(const RgXYZW<U>& val) { x /= (T)val.x;	y /= (T)val.y;	z /= (T)val.z;	w /= (T)val.w;	return *this; }
	};



#ifndef __SUPPORT_GPU__

	template <typename T>
	inline std::ostream & operator<<(std::ostream & os, const rg::RgXY<T>& c)   
	{
		os << "[" << c.x << " , " << c.y << "]";
		return os;
	}

	template <typename T>
	inline std::wostream & operator<<(std::wostream & os, const rg::RgXY<T>& c) 
	{
		os << L"[" << c.x << L" , " << c.y << L"]";
		return os;
	}






	template <typename T>
	inline std::ostream & operator<<(std::ostream & os, const rg::RgXYZ<T>& c)  
	{
		os << "[" << c.x << " , " << c.y << " , " << c.z << "]";
		return os;
	}

	template <typename T>
	inline std::wostream & operator<<(std::wostream & os, const rg::RgXYZ<T>& c)	
	{
		os << L"[" << c.x << L" , " << c.y << L" , " << c.z << L"]";
		return os;
	}




	template <typename T>
	inline std::ostream & operator<<(std::ostream & os, const rg::RgXYZW<T>& c) 
	{
		os << "[" << c.x << " , " << c.y << " , " << c.z << " , " << c.w << "]";
		return os;
	}

	template <typename T>
	inline std::wostream & operator<<(std::wostream & os, const rg::RgXYZW<T>& c)   
	{
		os << L"[" << c.x << L" , " << c.y << L" , " << c.z << L" , " << c.w << L"]";
		return os;
	}
#endif

	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the second short
	using short2 = RgXY<short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the second ushort
	using ushort2 = RgXY<unsigned short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the second int
	using int2 = RgXY<int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the 2
	using uint2 = RgXY<unsigned int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the second float
	using float2 = RgXY<float> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the second double
	using double2 = RgXY<double> ;

	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the third short
	using short3 = RgXYZ<short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the third ushort
	using ushort3 = RgXYZ<unsigned short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the third int
	using int3 = RgXYZ<int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the 3
	using uint3 = RgXYZ<unsigned int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the third float
	using float3 = RgXYZ<float> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the third double
	using double3 = RgXYZ<double> ;

	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the fourth short
	using short4 = RgXYZW<short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the fourth ushort
	using ushort4 = RgXYZW<unsigned short> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the fourth int
	using int4 = RgXYZW<int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the 4
	using uint4 = RgXYZW<unsigned int> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the fourth float
	using float4 = RgXYZW<float> ;
	
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing the fourth double
	using double4 = RgXYZW<double> ;
}



#endif // __RG_VECTOR_TYPES__




