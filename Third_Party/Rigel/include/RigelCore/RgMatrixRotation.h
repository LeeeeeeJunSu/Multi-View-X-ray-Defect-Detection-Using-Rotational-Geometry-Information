///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixRotation.h

#pragma once
#include "RgMatrix.hpp"



namespace rg
{
	/// @ingroup CoreEnum
	/// @brief The order of rotation in three-dimensional space
	enum RotationOrder
	{
		RotationXYZ,		///< Rx Ry Rz
		RotationXZY,		///< Rx Rz Ry
		RotationYXZ,		///< Ry Rx Rz`
		RotationYZX,		///< Ry Rz Rx
		RotationZXY,		///< Rz Rx Ry
		RotationZYX,		///< Rz Ry Rx
	};


	/// @ingroup CoreClass
	/// @brief	A MatrixRotation api.
	template <typename T>
	class RIGELCORE_API MatrixRotationT
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes the 2D rotation operation
		///
		/// @param	angleInRad	angle to ratate
		///
		/// @return	A RgMatrix2x2f.

		static Matrix<T, 2, 2> execute2D(T angleInRad);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get 3-by-3 homogeneous matrix representing 2-D rotation
		///
		/// @param	angleInRad	The angle in radians.
		///
		/// @return	A RgMatrix3x3f.

		static Matrix<T, 3, 3> execute2DHomogeneous(T angleInRad);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get a 3-by-3 matrix representing rotation about the X-axis in 3-D space.
		///
		/// @param	angleInRad	The angle in radians.
		///
		/// @return	A RgMatrix3x3f.

		static Matrix<T, 3, 3> execute3DX(T angleInRad);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get a 3-by-3 matrix representing rotation about the Y-axis in 3-D space.
		///
		/// @param	angleInRad	The angle in radians.
		///
		/// @return	A RgMatrix3x3f.

		static Matrix<T, 3, 3> execute3DY(T angleInRad);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get a 3-by-3 matrix representing rotation about the Z-axis in 3-D space.
		///
		/// @param	angleInRad	The angle in radians.
		///
		/// @return	A RgMatrix3x3f.

		static Matrix<T, 3, 3> execute3DZ(T angleInRad);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get a 3-by-3 matrix representing rotation about the X,Y,Z axes in 3-D space.
		///
		/// @param	x	 	The x coordinate.
		/// @param	y	 	The y coordinate.
		/// @param	z	 	The z coordinate.
		/// @param	order	The order of rotation.
		///
		/// @return	A RgMatrix3x3f.

		static Matrix<T, 3, 3> execute3D(T x, T y, T z, RotationOrder order);

		///-------------------------------------------------------------------------------------------------
		/// @brief	get a 4-by-4 homogeneous matrix representing rotation about the X,Y,Z axes in 3-D space.
		///
		/// @param	x	 	The x coordinate.
		/// @param	y	 	The y coordinate.
		/// @param	z	 	The z coordinate.
		/// @param	order	The order.
		///
		/// @return	A RgMatrix4x4f.

		static Matrix<T, 4, 4> execute3DHomogeneous(T x, T y, T z, RotationOrder order);
	};

	using MatrixRotation = MatrixRotationT<float>;
	using MatrixRotationd = MatrixRotationT<double>;
}



