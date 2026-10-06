///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgRotatedBox.hpp

#pragma once
#include "RgBox.hpp"
#include "RgMath.hpp"

#ifndef RIGELCORE_API
#define RIGELCORE_API
#define __RIGEL_ROTATED_BOX_DEFINED_RIGELCORE_API__
#endif






namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A class representing 2 dimensional rotated box.
	/// 		
	struct RotatedBox
	{
		static const uint Dim = 2;  ///< The dim

		using Self = RotatedBox;	///< The self

		using PointType = rg::Point<float, Dim>; ///< Type of the point

		using SizeType = rg::Size<float, Dim>;   ///< Type of the size

		using VectorType = rg::Vector<float, Dim>;   ///< Type of the vector

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ RotatedBox() : m_angle(float()){}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor that takes center, size, and angle as parameters.
		/// 		
		/// @image html "core_rotated_box_constructor.png"
		/// @image latex "core_rotated_box_constructor.png" width=0.6\textwidth
		///
		/// @param	center		 	The center of the box.
		/// @param	size		 	The size of the box.
		/// @param	angleInDegree	The rotated angle of the box (in degree).
		/// 						
		/// @remark Note that the angle is a unit of degree, and if the pixel coordinate system is used in image processing, 
		/// 		the rotation direction must be opposite to the picture above.

		_DEV_HOST_DEVICE_ RotatedBox(const PointType &center, const SizeType &size, float angleInDegree)
			: m_center(center)
			, m_size(size)
			, m_angle(angleInDegree)
		{
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor for non-rotated box
		///
		/// @param	p1	The first point of the box.
		/// @param	p2	The second point of the box.

		_DEV_HOST_DEVICE_ RotatedBox(const PointType& p1, const PointType& p2)
		{
			m_angle = float();
			for (uint d = 0; d < Dim; d++){
				m_center[d] = (p1[d] + p2[d]) / 2.0f;
				m_size[d] = (p2[d] > p1[d]) ? (p2[d] - p1[d]) : (p1[d] - p2[d]);
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Construct from non-rotated box
		///
		/// @param	box	The box.

		_DEV_HOST_DEVICE_ RotatedBox(const Box<float, Dim>& box)
		{
			m_angle = float();
			m_center = box.getCenter();
			m_size = box.getSize();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_ RotatedBox(const RotatedBox& rhs) 
			: m_center(rhs.m_center), m_size(rhs.m_size), m_angle(rhs.m_angle) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ RotatedBox& operator=(const RotatedBox& rhs)
		{
			if (this == &rhs)
				return *this;
			m_center = (rhs.m_center);
			m_size = (rhs.m_size);
			m_angle = (rhs.m_angle);
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the center
		///
		/// @return	The center.

		_DEV_HOST_DEVICE_ PointType getCenter() const { return m_center; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a center
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setCenter(const PointType& val)	{	m_center = val;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ SizeType getSize() const{	return m_size;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setSize(const SizeType& val){	m_size = val;	}




		_DEV_HOST_DEVICE_ float getWidth() const { return m_size[0]; }

		_DEV_HOST_DEVICE_ float getHeight() const { return m_size[1]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets angle in degree
		///
		/// @return	The angle in degree.

		_DEV_HOST_DEVICE_ float getAngleInDegree() const			{	return m_angle;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets angle in degree
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setAngleInDegree(const float& val)	{	m_angle = val;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets angle in radian
		///
		/// @return	The angle in radian.

		_DEV_HOST_DEVICE_ float getAngleInRadian() const { return rg::toRadian(m_angle); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets angle in radian
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void setAngleInRadian(const float& val) { m_angle = rg::toDegree(val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the 4 vertices of the RotatedBox.
		/// 		Point index follows the order
		/// 		
		/// @image html "core_rotated_box_point_order.png"
		/// @image latex "core_rotated_box_point_order.png"
		///
		/// @param	out	the 4 vertices of the RotatedBox.

		_DEV_HOST_DEVICE_ void points(rg::Point<float, Dim> out[]) const
		{
			float angle = rg::toRadian(m_angle);
			float b = cosf(angle) * 0.5f;
			float a = sinf(angle) * 0.5f;
			out[0][0] = m_center[0] - a*m_size[1] - b*m_size[0];
			out[0][1] = m_center[1] + b*m_size[1] - a*m_size[0];
			out[1][0] = m_center[0] + a*m_size[1] - b*m_size[0];
			out[1][1] = m_center[1] - b*m_size[1] - a*m_size[0];
			out[2][0] = 2 * m_center[0] - out[0][0];
			out[2][1] = 2 * m_center[1] - out[0][1];
			out[3][0] = 2 * m_center[0] - out[1][0];
			out[3][1] = 2 * m_center[1] - out[1][1];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Bounding box
		///
		/// @image html "core_rotated_box_bounding_box.png"
		/// @image latex "core_rotated_box_bounding_box.png" width=0.4\textwidth
		/// 
		/// @return	A Box&lt;float,Dim&gt;

		Box<float, Dim> boundingBox() const
		{
			rg::Point<float, Dim> pt[4];
			points(pt);
			float X1 = ((std::min)((std::min)((std::min)(pt[0][0], pt[1][0]), pt[2][0]), pt[3][0]));
			float Y1 = ((std::min)((std::min)((std::min)(pt[0][1], pt[1][1]), pt[2][1]), pt[3][1]));
			float X2 = ((std::max)((std::max)((std::max)(pt[0][0], pt[1][0]), pt[2][0]), pt[3][0]));
			float Y2 = ((std::max)((std::max)((std::max)(pt[0][1], pt[1][1]), pt[2][1]), pt[3][1]));
			return rgBox2f(X1, Y1, X2, Y2);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given point.
		///
		/// @param	pt	The point to test for containment.
		///
		/// @return	True if the point is inside or on the boundary.

		_DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
		{
			const float angle = getAngleInRadian();
			const float c = cosf(angle);
			const float s = sinf(angle);
			const float dx = pt[0] - m_center[0];
			const float dy = pt[1] - m_center[1];
			const float localX = c * dx + s * dy;
			const float localY = -s * dx + c * dy;
			return fabsf(localX) <= m_size[0] * 0.5f && fabsf(localY) <= m_size[1] * 0.5f;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is empty
		///
		/// @return	True if empty, false if not.

		_DEV_HOST_DEVICE_ bool isEmpty() const
		{
			if (float() != m_angle)
				return false;

			for (uint i = 0; i < Dim; i++) {
				if (m_center[i] != float() || m_size[i] != float())
					return false;
			}
			return true;
		}

		/// @brief	Makes the empty
		_DEV_HOST_DEVICE_ void makeEmpty()
		{
			for (uint i = 0; i < Dim; i++)	{
				m_center[i] = 0.0f;
				m_size[i] = 0.0f;
			}
			m_angle = float();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object has volume
		///
		/// @return	True if volume, false if not.

		_DEV_HOST_DEVICE_ bool hasVolume() const {
			return (0 != m_size.getArea());
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void move(const VectorType& val)
		{
			m_center += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void move(const SizeType& val)
		{
			for(uint i =0 ; i < Dim ; i++)
				m_center[i] += val[i];			
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const PointType& val)
		{
			m_center += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator+=(const VectorType& val)
		{
			m_center += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const PointType& val)
		{
			m_center -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator-=(const VectorType& val)
		{
			m_center -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RotatedBox operator+(const PointType& val)  const
		{
			return RotatedBox(m_center + val, m_size, m_angle);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RotatedBox operator+(const VectorType& val)  const
		{
			return RotatedBox(m_center + val, m_size, m_angle);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RotatedBox operator-(const PointType& val) const
		{
			return RotatedBox(m_center - val, m_size, m_angle);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		/// 		Moves the coordinates of the center by a given value.
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ RotatedBox operator-(const VectorType& val) const
		{
			return RotatedBox(m_center - val, m_size, m_angle);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inflates the size of box by a given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void inflate(const SizeType& val)
		{
			for (uint i = 0; i < Dim; i++)
			{
				m_size[i] += 2 * val[i];
				if (m_size[i] < 0)
					m_size[i] = 0.0f;
			}	
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inflates the size of box by a given value
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void inflate(const VectorType& val)
		{
			for (uint i = 0; i < Dim; i++)
			{
				m_size[i] += 2 * val[i];
				if (m_size[i] < 0)
					m_size[i] = 0.0f;
			}
		}


#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @tparam	Archive	Type of the archive.
		/// @param [in,out]	archive	The archive.

		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("center", m_center));
			archive(rgMakeNvp2("size", m_size));
			archive(rgMakeNvp2("angle", m_angle));
		}
#endif
		PointType m_center;		///< The center
		SizeType m_size;		///< The size
		float m_angle;			///< The angle
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	_DEV_HOST_DEVICE_ bool operator==(const RotatedBox& lhs, const RotatedBox& rhs)	{	return (lhs.m_center == (rhs.m_center) && lhs.m_size == (rhs.m_size) && lhs.m_angle == (rhs.m_angle));	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.

	_DEV_HOST_DEVICE_ bool operator!=(const RotatedBox& lhs, const RotatedBox& rhs)	{	return (lhs.m_center != (rhs.m_center) || lhs.m_size != (rhs.m_size) || lhs.m_angle != (rhs.m_angle));	}


#if !defined(__CUDACC__)
	inline std::ostream & operator<<(std::ostream & os, const rg::RotatedBox & val) 
	{
		os << "Center : " << val.getCenter() << " / Size : " << val.getSize() << " / Angle : " << val.getAngleInDegree();
		return os;
	}

	inline std::wostream & operator<<(std::wostream & os, const rg::RotatedBox& val)	
	{
		os << L"Center : " << val.getCenter() << L" / Size : " << val.getSize() << L" / Angle : " << val.getAngleInDegree();
		return os;
	}
#endif
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create Rotated box.
/// 		
/// @param	x	  	The x coordinate.
/// @param	y	  	The y coordinate.
/// @param	size_x	The size x.
/// @param	size_y	The size y.
/// @param	angle 	The rotated angle of the box.
///
/// @return	A rg::RotatedBox.

RIGELCORE_API rg::RotatedBox rgRotatedBox(float x, float y, float size_x, float size_y, float angle);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create Rotated box using three points. The order of the points is irrelevant as long as the following relationship is satisfied.
/// 		
/// 		<p>The two sides connecting (p2,p1) and (p2,p3) must be perpendicular to each other.</p>
/// 		
/// @param	p1	The first point.
/// @param	p2	The second point.
/// @param	p3	The third point.
///
/// @return	A rg::RotatedBox.

RIGELCORE_API rg::RotatedBox rgRotatedBox(const rg::RotatedBox::PointType& p1, const rg::RotatedBox::PointType& p2, const rg::RotatedBox::PointType& p3);

#ifdef __RIGEL_ROTATED_BOX_DEFINED_RIGELCORE_API__
#undef RIGELCORE_API
#undef __RIGEL_ROTATED_BOX_DEFINED_RIGELCORE_API__
#endif
