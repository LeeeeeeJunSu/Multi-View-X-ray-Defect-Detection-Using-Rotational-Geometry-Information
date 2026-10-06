///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixOperations.h

#pragma once
#include "RgMatrixIdentity.h"
#include "RgMatrixInverse.h"
#include "RgMatrixRotation.h"
#include "RgMatrixScaling.h"
#include "RgMatrixTranslation.h"
#include "RgMatrixDeterminant.h"

//--------------------------------------------
//			create Identity matrix
//--------------------------------------------


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 2x2 identity matrix
///
/// @return	A 2x2 identity matrix

RIGELCORE_API RgMatrix2x2f rgMatrixIdentity2x2();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 3x3 identity matrix
///
/// @return	A 3x3 identity matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixIdentity3x3();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 4x4 identity matrix
///
/// @return	A 4x4 identity matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixIdentity4x4();





//--------------------------------------------
//			create Translation matrix
//--------------------------------------------



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create NxN translation matrix
///
/// @tparam	Dim	Type of the dim.
/// @param	scale	The scale.
///
/// @return	A rg::Matrix&lt;float,Dim + 1,Dim + 1&gt;

template <uint Dim>
rg::Matrix<float, Dim + 1, Dim + 1> rgMatrixTranslation(const rg::Vector<float, Dim>& scale)
{return std::move(rg::MatrixTranslation<Dim>::executeHomogeneous(scale));}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 1 dimensional homogeneous translation matrix
///
/// @param	x	Translation in X direction.
///
/// @return	A 2x2 homogeneous translation matrix.

RIGELCORE_API RgMatrix2x2f rgMatrixTranslation(float x);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	 Create 2 dimensional homogeneous translation matrix.
///
/// @param	x	Translation in X direction.
/// @param	y	Translation in Y direction.
///
/// @return	A 3x3 homogeneous translation matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixTranslation(float x, float y);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 3 dimensional homogeneous translation matrix.
///
/// @param	x	Translation in X direction.
/// @param	y	Translation in Y direction.
/// @param	z	Translation in Z direction.
///
/// @return	A 4x4 homogeneous translation matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixTranslation(float x, float y, float z);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 1 dimensional affine translation matrix
///
/// @param	x	Translation in X direction.
///
/// @return	A 1x2 homogeneous translation matrix.

RIGELCORE_API RgMatrix1x2f rgMatrixTranslation1x2(float x);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	 Create 2 dimensional affine translation matrix.
///
/// @param	x	Translation in X direction.
/// @param	y	Translation in Y direction.
///
/// @return	A 2x3 homogeneous translation matrix.
RIGELCORE_API RgMatrix2x3f rgMatrixTranslation2x3(float x, float y);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create 3 dimensional affine translation matrix.
///
/// @param	x	Translation in X direction.
/// @param	y	Translation in Y direction.
/// @param	z	Translation in Z direction.
///
/// @return	A 3x4 homogeneous translation matrix.

RIGELCORE_API RgMatrix3x4f rgMatrixTranslation3x4(float x, float y, float z);








//--------------------------------------------
//			create Scaling matrix
//--------------------------------------------



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a N dimensional homogeneous scaling matrix.
///
/// @tparam	Dim	Type of the dim.
/// @param	scale	The scale.
///
/// @return	A rg::Matrix&lt;float,Dim + 1,Dim + 1&gt;

template <uint Dim>
rg::Matrix<float, Dim + 1, Dim + 1> rgMatrixScaling(const rg::Vector<float, Dim>& scale)
{return std::move(rg::MatrixScaling<Dim>::executeHomogeneous(scale));}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 1 dimensional homogeneous scaling matrix.
///
/// @param	x	The x scale.
///
/// @return	A 2x2 homogeneous matrix.

RIGELCORE_API RgMatrix2x2f rgMatrixScaling(float x);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 2 dimensional homogeneous scaling matrix.
///
/// @param	x	The x scale.
/// @param	y	The y scale.
///
/// @return	A 3x3 homogeneous matrix

RIGELCORE_API RgMatrix3x3f rgMatrixScaling(float x, float y);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional homogeneous scaling matrix.
///
/// @param	x	The x scale.
/// @param	y	The y scale.
/// @param	z	The z scale.
///
/// @return	A 4x4 homogeneous matrix

RIGELCORE_API RgMatrix4x4f rgMatrixScaling(float x, float y, float z);









//--------------------------------------------
//			create Rotation matrix
//--------------------------------------------


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 2 dimensional homogeneous rotation matrix.
///
/// @param	r	A angle of rotation in radians.
///
/// @return	A 3x3 homogeneous rotation matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixRotation(float r);		// 2차원 회전
RIGELCORE_API RgMatrix3x3d rgMatrixRotationd(double r);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional homogeneous rotation matrix.
///
/// @param	x	 	Angle of rotation of X direction in radians.
/// @param	y	 	Angle of rotation of Y direction in radians.
/// @param	z	 	Angle of rotation of Z direction in radians.
/// @param	order	The order of rotation.
///
/// @return	A 4x4 homogeneous rotation matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixRotation(float x, float y, float z, rg::RotationOrder order);
RIGELCORE_API RgMatrix4x4d rgMatrixRotationd(double x, double y, double z, rg::RotationOrder order);


RIGELCORE_API RgMatrix4x4f rgMatrixRotationX(float r);		
RIGELCORE_API RgMatrix4x4d rgMatrixRotationXd(double r);

RIGELCORE_API RgMatrix4x4f rgMatrixRotationY(float r);		
RIGELCORE_API RgMatrix4x4d rgMatrixRotationYd(double r);

RIGELCORE_API RgMatrix4x4f rgMatrixRotationZ(float r);		
RIGELCORE_API RgMatrix4x4d rgMatrixRotationZd(double r);


RIGELCORE_API RgMatrix3x3f rgMatrixRotationX3x3(float r);
RIGELCORE_API RgMatrix3x3d rgMatrixRotationX3x3d(double r);

RIGELCORE_API RgMatrix3x3f rgMatrixRotationY3x3(float r);
RIGELCORE_API RgMatrix3x3d rgMatrixRotationY3x3d(double r);

RIGELCORE_API RgMatrix3x3f rgMatrixRotationZ3x3(float r);
RIGELCORE_API RgMatrix3x3d rgMatrixRotationZ3x3d(double r);



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional homogeneous rotation matrix.
/// 		This function rotates around a specific vector.
///
/// @param	rads	A angle of rotation in radians.
/// @param	x   	The X component of the vector representing the axis of rotation
/// @param	y   	The Y component of the vector representing the axis of rotation
/// @param	z   	The Z component of the vector representing the axis of rotation
///
/// @return	A 4x4 homogeneous rotation matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixRotation(float rads, float x, float y, float z);
RIGELCORE_API RgMatrix4x4d rgMatrixRotationd(double rads, double x, double y, double z);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional homogeneous rotation matrix.
/// 		This function rotates around a specific vector.
///
/// @param	rads	A angle of rotation in radians.
/// @param	axis	The axis of rotation.
///
/// @return	A 4x4 homogeneous rotation matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixRotation(float rads, const RgVec3f& axis);
RIGELCORE_API RgMatrix4x4d rgMatrixRotationd(double rads, const RgVec3d& axis);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 2 dimensional rotation matrix.
///
/// @param	r	A angle of rotation in radians.
///
/// @return	A 2x2 rotation matrix.

RIGELCORE_API RgMatrix2x2f rgMatrixRotation2x2(float r);
RIGELCORE_API RgMatrix2x2d rgMatrixRotation2x2d(double r);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional rotation matrix.
///
/// @param	x	 	Angle of rotation of X direction in radians.
/// @param	y	 	Angle of rotation of Y direction in radians.
/// @param	z	 	Angle of rotation of Z direction in radians.
/// @param	order	The order of rotation.
///
/// @return	A 3x3 rotation matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixRotation3x3(float x, float y, float z, rg::RotationOrder order);
RIGELCORE_API RgMatrix3x3d rgMatrixRotation3x3d(double x, double y, double z, rg::RotationOrder order);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional rotation matrix.
/// 		This function rotates around a specific vector.
///
/// @param	rads	The angle to rotate in radian.
/// @param	x   	The X component of the vector representing the axis of rotation
/// @param	y   	The Y component of the vector representing the axis of rotation
/// @param	z   	The Z component of the vector representing the axis of rotation
///
/// @return	A 3x3 rotation matrix..

RIGELCORE_API RgMatrix3x3f rgMatrixRotation3x3(float rads, float x, float y, float z);
RIGELCORE_API RgMatrix3x3d rgMatrixRotation3x3d(double rads, double x, double y, double z);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Create a 3 dimensional rotation matrix.
/// 		This function rotates around a specific vector.
///
/// @param	rads	The angle to rotate in radian.
/// @param	axis	The axis of rotation.
///
/// @return	A 3x3 rotation matrix..

RIGELCORE_API RgMatrix3x3f rgMatrixRotation3x3(float rads, const RgVec3f& axis);
RIGELCORE_API RgMatrix3x3d rgMatrixRotation3x3d(double rads, const RgVec3d& axis);







///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate inverse matrix of the given square matrix
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimesion of matrix.
/// 			
/// @param	M	A rg::Matrix&lt;T,Dim,Dim&gt; to process.
///
/// @return	An inverse matrix

template <typename T, uint Dim>
rg::Matrix<T, Dim, Dim> rgMatrixInverse(const rg::Matrix<T, Dim, Dim>& M)
{return rg::MatrixInverse<T>::execute(M);}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Creates a matrix that performs 2 dimensional mirroring on a specific axis.
///
/// @param	axis	The axis to mirror.
///
/// @return	A 3x3 homogeneous matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixMirror3x3(int axis);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Creates a matrix that performs 3 dimensional mirroring on a specific axis.
///
/// @param	axis	The axis to mirror.
///
/// @return	A 4x4 homogeneous matrix.

RIGELCORE_API RgMatrix4x4f rgMatrixMirror4x4(int axis);







template <typename T, uint Dim>
inline rg::Matrix<T, Dim + 1, Dim + 1> rgMatrixToHomogeneous(const rg::Matrix<T, Dim, Dim>& M, const rg::Vector<T, Dim>& translation)
{
	rg::Matrix<T, Dim + 1, Dim + 1> hmat;
	hmat.identity();
	for (int r = 0; r < Dim; r++)
	{
		for (int c = 0; c < Dim; c++)
			hmat[r][c] = M[r][c];
		hmat[r][Dim] = translation[r];
	}
	return hmat;
}

template <typename T, uint Dim>
inline void rgMatrixFromHomogeneous(const rg::Matrix<T, Dim + 1, Dim + 1> hmat, rg::Matrix<T, Dim, Dim>& M, rg::Vector<T, Dim>& translation)
{
	for (int r = 0; r < Dim; r++)
	{
		for (int c = 0; c < Dim; c++)
			M[r][c] = hmat[r][c];
		translation[r] = hmat[r][Dim];
	}
}



// Camera & Projection
RIGELCORE_API RgMatrix4x4f rgMatrixPerspective(float fovy, float aspect, float near, float far);
RIGELCORE_API RgMatrix4x4f rgMatrixOrtho(float left, float right, float bottom, float top, float n, float f);
RIGELCORE_API RgMatrix4x4f rgMatrixLookAt(const RgVec3f& eye, const RgVec3f& center, const RgVec3f& up);



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate eigen values of 2x2 matrix
///
/// @param	matrix	The matrix.
///
/// @return	A two Eigen values.

RIGELCORE_API rg::float2 rgMatrixEigenValues(const RgMatrix2x2f& matrix);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate eigen vectors of 2x2 matrix
///
/// @param 		   	matrix			The matrix.
/// @param [out]	eigenvector1	The first eigenvector.
/// @param [out]	eigenvector2	The second eigenvector.

RIGELCORE_API void rgMatrixEigenVector(const RgMatrix2x2f& matrix, RgVec2f& eigenvector1, RgVec2f& eigenvector2);







///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate a affine transform matrix that transforms 3 Source Points into 3 Destination Points.
///
/// @param	srcPts	3 Source points.
/// @param	dstPts	3 Destination points. The order of dst points must be the same with the order of source points.
///
/// @return	A 2x3 Affine transform matrix 
RIGELCORE_API RgMatrix2x3f rgMatrixAffine(const RgPoint2f* srcPts, const RgPoint2f* dstPts);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate a affine transform matrix that transforms 3 Source Points into 3 Destination Points.
///
/// @param	srcPts	3 Source points.
/// @param	dstPts	3 Destination points. The order of dst points must be the same with the order of source points.
///
/// @return	A 2x3 Affine transform matrix 
RIGELCORE_API RgMatrix2x3f rgMatrixAffine(const std::vector<RgPoint2f>& srcPts, const std::vector<RgPoint2f>& dstPts);





///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate a perspective transformation matrix capable of transforming points given as source to points given as destination.
///			At least 4 points are required to perform perspective transformation.
///			
/// @param	srcPts	The source points.
/// @param	dstPts	The destination points. The order of dst points must be the same with the order of source points.
/// @param	numPts	Number of points.
///
/// @return	A 3x3 perspective transform matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixPerspective(const RgPoint2f* srcPts, const RgPoint2f* dstPts, size_t numPts);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Calculate a perspective transformation matrix capable of transforming points given as source to points given as destination.
///			At least 4 points are required to perform perspective transformation.
///
/// @param	srcPts	The source points.
/// @param	dstPts	The destination points. The order of dst points must be the same with the order of source points.
///
/// @return	A 3x3 perspective transform matrix.

RIGELCORE_API RgMatrix3x3f rgMatrixPerspective(const std::vector<RgPoint2f>& srcPts, const std::vector<RgPoint2f>& dstPts);
