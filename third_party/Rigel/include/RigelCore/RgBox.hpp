#ifndef __RIGEL_BOX_OBJECT__
#define __RIGEL_BOX_OBJECT__

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A geometric shape for N-dimensional box.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the box

	template <typename T, uint Dim>
	struct Box
	{
		static const unsigned int Dimension = Dim;  ///< The dimension

		using Self = Box;							///< The self

		using PointType = rg::Point<T, Dim>;		///< Type of the point

		using SizeType = rg::Size<T, Dim>;			///< Type of the size

		using VectorType = rg::Vector<T, Dim>;		///< Type of the vector

		using IndexType = rg::Index<T, Dim>;		///< Type of the index

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Box() {}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	xy  	The minimum point of the box.
		/// @param	size	The size of the box.

		_DEV_HOST_DEVICE_ Box(const PointType &xy, const SizeType &size)
			: m_min(xy)
		{
			for (uint i = 0; i < Dim; i++)
				m_max[i] = xy[i] + size[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p1	The first point.
		/// @param	p2	The second point.

		_DEV_HOST_DEVICE_ Box(const PointType& p1, const PointType& p2)
		{
			for (uint i = 0; i < Dim; i++)
			{
				if (p1[i] <= p2[i])
				{
					m_min[i] = p1[i];
					m_max[i] = p2[i];
				}
				else
				{
					m_min[i] = p2[i];
					m_max[i] = p1[i];
				}
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	p1	The first point.
		/// @param	p2	The second point.

		_DEV_HOST_DEVICE_ Box(const IndexType& p1, const IndexType& p2)
		{
			for (uint i = 0; i < Dim; i++)
			{
				if (p1[i] <= p2[i])
				{
					m_min[i] = p1[i];
					m_max[i] = p2[i];
				}
				else
				{
					m_min[i] = p2[i];
					m_max[i] = p1[i];
				}
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ Box(const Box& rhs): m_min(rhs.m_min), m_max(rhs.m_max){}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor with different typed box object
		///
		/// @param	rhs	The right hand side.
		template <typename T2>
		_DEV_HOST_DEVICE_ Box(const Box<T2, Dim>& rhs) : m_min(rhs.m_min), m_max(rhs.m_max) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the center of the box
		///
		/// @return	The center.

		_DEV_HOST_DEVICE_ PointType getCenter() const { return (m_min + m_max) / 2; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a center of the box
		///
		/// @param	val	The center value.

		_DEV_HOST_DEVICE_ void setCenter(const PointType& val)
		{
			PointType delta = val - ((m_min + m_max) / 2);
			m_min += delta;
			m_max += delta;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minimum
		///
		/// @return	The calculated minimum.

		_DEV_HOST_DEVICE_ PointType getMin() const { return m_min; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the maximum
		///
		/// @return	The calculated maximum.

		_DEV_HOST_DEVICE_ PointType getMax() const { return m_max; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a minimum
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setMin(const PointType& val) { m_min = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a maximum
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setMax(const PointType& val) { m_max = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Finds the min of the given arguments
		///
		/// @param	dim	The dim.
		///
		/// @return	The calculated minimum.

		_DEV_HOST_DEVICE_ T getMin(uint dim) const { return m_min[dim]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Finds the max of the given arguments
		///
		/// @param	dim	The dim.
		///
		/// @return	The calculated maximum.

		_DEV_HOST_DEVICE_ T getMax(uint dim) const { return m_max[dim]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a minimum. Even if this value is set to a value greater than maximum, it is not checked.
		/// 		To guarantee the min/max relationship, the normalize function must be called.
		///
		/// @param	dim	The dim.
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setMin(uint dim, const T& val) { m_min[dim] = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a maximum. Even if this value is set to a value less than minimum, it is not checked.
		///	 		To guarantee the min/max relationship, the normalize function must be called.
		///
		/// @param	dim	The dim.
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setMax(uint dim, const T& val) { m_max[dim] = val; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size. If the minimum value is greater than the maximum value, the size of the dimension becomes 0.
		/// 		
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ SizeType getSize() const
		{
			Size<T, Dim> sz;
			for (uint i = 0; i < Dim; i++)
			{
				if (m_max[i] < m_min[i])
					sz[i] = 0;
				else
					sz[i] = m_max[i] - m_min[i];
			}
			return sz;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setSize(const SizeType& val)
		{
			for (uint i = 0; i < Dim; i++)
				m_max[i] = m_min[i] + val[i];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size of the dimension as an argument. 
		/// 		If the minimum value is greater than the maximum value, the size of the dimension becomes 0.
		///
		/// @param	dim	The dim.
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ T getSize(uint dim) const
		{
			return (m_max[dim] < m_min[dim]) ? 0 : m_max[dim] - m_min[dim];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size
		///
		/// @param	dim	The dim.
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setSize(uint dim, T val)
		{
			m_max[dim] = m_min[dim] + val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the bounds
		///
		/// @param        	_min	The minimum.
		/// @param        	_max	The maximum.

		_DEV_HOST_DEVICE_ void getBounds(PointType& _min, PointType& _max) const
		{
			_min = m_min;
			_max = m_max;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Set the min/max bounds of the Box.
		///
		/// @param	_min	The minimum.
		/// @param	_max	The maximum.

		_DEV_HOST_DEVICE_ void setBounds(const PointType& _min, const PointType& _max)
		{
			m_min = _min;
			m_max = _max;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const Box &rhs) const {
			return m_min == rhs.m_min && m_max == rhs.m_max;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const Box &rhs) const {
			return m_min != rhs.m_min || m_max != rhs.m_max;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given pt
		///
		/// @param	pt	The const PointType&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
		{
			for (uint i = 0; i < Dim; i++) {
				if (pt[i] < m_min[i] || pt[i] > m_max[i])
					return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given pt
		///
		/// @param	pt	The const IndexType&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		_DEV_HOST_DEVICE_ bool contains(const IndexType& pt) const
		{
			for (uint i = 0; i < Dim; i++) {
				if (pt[i] < m_min[i] || pt[i] > m_max[i])
					return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given bb
		///
		/// @param	bb	The const Box&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		_DEV_HOST_DEVICE_ bool contains(const Box& bb) const
		{
			bool contained = true;
			for (uint i = 0; i < Dim; i++) {
				contained &= bb.m_min[i] >= m_min[i] &&
					bb.m_min[i] <= m_max[i] &&
					bb.m_max[i] <= m_max[i];
			}
			return contained;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object intersects the given b
		///
		/// @param	b	A Box to process.
		///
		/// @return	True if it succeeds, false if it fails.

		_DEV_HOST_DEVICE_ bool intersect(const Box &b) const
		{
			for (uint i = 0; i < Dim; i++) {
				if (m_max[i] <= b.m_min[i] || m_min[i] >= b.m_max[i])
					return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is empty
		///
		/// @return	True if empty, false if not.

		_DEV_HOST_DEVICE_ bool isEmpty() const
		{
			for (uint i = 0; i < Dim; i++) {
				if (m_max[i] != 0.0f || m_min[i] != 0.0f)
					return false;
			}
			return true;
		}

		/// @brief	Makes the box empty
		_DEV_HOST_DEVICE_ void makeEmpty()
		{
			for (uint i = 0; i < Dim; i++)
			{
				m_min[i] = 0.0f;
				m_max[i] = 0.0f;
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object has volume
		///
		/// @return	True if volume, false if not.

		_DEV_HOST_DEVICE_ bool hasVolume() const {
			for (uint i = 0; i < Dim; i++) {
				if (m_max[i] <= m_min[i])
					return false;
			}
			return true;
		}

		/// @brief	Correct the values so that the minimum value is less than or equal to the maximum value in all dimensions.
		_DEV_HOST_DEVICE_ void normalize()
		{
			for (uint i = 0; i < Dim; i++)
			{
				if (m_max[i] < m_min[i])
				{
					T t = m_min[i];
					m_min[i] = m_max[i];
					m_max[i] = t;
				}
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void move(const VectorType& val)
		{
			m_min += val;
			m_max += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void move(const SizeType& val)
		{
			m_min += val;
			m_max += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val)
		{
			m_min += val;
			m_max += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val)
		{
			m_min += val;
			m_max += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val)
		{
			m_min -= val;
			m_max -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the box by the given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val)
		{
			m_min -= val;
			m_max -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a new object that has moved this object by the given value
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Box operator+(const PointType& val)  const
		{
			return Box(PointType(m_min + val), PointType(m_max + val));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a new object that has moved this object by the given value
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Box operator+(const VectorType& val)  const
		{
			return Box(m_min + val, m_max + val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a new object that has moved this object by the given value
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Box operator-(const PointType& val) const
		{
			return Box(PointType(m_min - val), PointType(m_max - val));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a new object that has moved this object by the given value
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Box operator-(const VectorType& val) const
		{
			return Box(m_min - val, m_max - val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Expands the size of the box by the given size.
		/// 		The Min / Max position is set to a position smaller or larger by half the given size.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void inflate(const SizeType& val)
		{
			for (uint i = 0; i < Dim; i++)
			{
				m_min[i] -= val[i];
				m_max[i] += val[i];
				if (m_max[i] < m_min[i])
				{
					T v = (m_min[i] + m_max[i]) / 2;
					m_min[i] = m_max[i] = v;
				}
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Expands the size of the box by the given size.
		/// 		The Min / Max position is set to a position smaller or larger by half the given size.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void inflate(const VectorType& val)
		{
			for (uint i = 0; i < Dim; i++)
			{
				m_min[i] -= val[i];
				m_max[i] += val[i];
				if (m_max[i] < m_min[i])
				{
					T v = (m_min[i] + m_max[i]) / 2;
					m_min[i] = m_max[i] = v;
				}
			}
		}

#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.

		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("min_pt", m_min));
			archive(rgMakeNvp2("max_pt", m_max));
		}
#endif
		
		PointType m_min;	///< The minimum point
		PointType m_max;	///< The maximum point
	};



#ifndef __SUPPORT_GPU__
	template<typename T, uint Dim >
	std::ostream & operator<<(std::ostream & os, const rg::Box<T, Dim> & val)   
	{
		os << "min : " << val.getMin() << " / max : " << val.getMax();
		return os;
	}


	template<typename T, uint Dim >
	std::wostream & operator<<(std::wostream & os, const rg::Box<T, Dim> & val) 
	{
		os << L"min : " << val.getMin() << L" / max : " << val.getMax();
		return os;
	}
#endif
}


/// @ingroup CoreTypedef
/// @brief The box 2 dimension for int
using RgBox2i = rg::Box<int, 2>;	
/// @ingroup CoreTypedef
/// @brief The box 2 dimension for unsigned int
using RgBox2u = rg::Box<uint, 2>;  
/// @ingroup CoreTypedef
/// @brief The box 2 dimension for float
using RgBox2f = rg::Box<float, 2>;  
/// @ingroup CoreTypedef
/// @brief The box 3 dimension for int
using RgBox3i = rg::Box<int, 3>;	
/// @ingroup CoreTypedef
/// @brief The box 3 dimension for unsigned int
using RgBox3u = rg::Box<uint, 3>;   
/// @ingroup CoreTypedef
/// @brief The box 3 dimension for float
using RgBox3f = rg::Box<float, 3>;  

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Box 2i
///
/// @param	minx	The minx.
/// @param	miny	The miny.
/// @param	maxx	The maxx.
/// @param	maxy	The maxy.
///
/// @return	A RgBox2i.

inline RgBox2i rgBox2i(int minx, int miny, int maxx, int maxy) { return RgBox2i(rgPoint2i(minx, miny), rgPoint2i(maxx, maxy)); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Box 3i
///
/// @param	minx	The minx.
/// @param	miny	The miny.
/// @param	minz	The minz.
/// @param	maxx	The maxx.
/// @param	maxy	The maxy.
/// @param	maxz	The maxz.
///
/// @return	A RgBox3i.

inline RgBox3i rgBox3i(int minx, int miny, int minz, int maxx, int maxy, int maxz) { return RgBox3i(rgPoint3i(minx, miny, minz), rgPoint3i(maxx, maxy, maxz)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Box 2f
///
/// @param	minx	The minx.
/// @param	miny	The miny.
/// @param	maxx	The maxx.
/// @param	maxy	The maxy.
///
/// @return	A RgBox2f.

inline RgBox2f rgBox2f(float minx, float miny, float maxx, float maxy) { return RgBox2f(rgPoint2f(minx, miny), rgPoint2f(maxx, maxy)); }

///-------------------------------------------------------------------------------------------------
///  @ingroup CoreFunction
/// @brief	Box 3f
///
/// @param	minx	The minx.
/// @param	miny	The miny.
/// @param	minz	The minz.
/// @param	maxx	The maxx.
/// @param	maxy	The maxy.
/// @param	maxz	The maxz.
///
/// @return	A RgBox3f.

inline RgBox3f rgBox3f(float minx, float miny, float minz, float maxx, float maxy, float maxz) { return RgBox3f(rgPoint3f(minx, miny, minz), rgPoint3f(maxx, maxy, maxz)); }

#endif