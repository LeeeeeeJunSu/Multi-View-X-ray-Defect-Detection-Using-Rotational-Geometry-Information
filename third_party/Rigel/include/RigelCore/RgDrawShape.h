///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgDrawShape.h

#pragma once
#include "RgSphere.hpp"
#include "RgCylinder.h"
#include "RgEllipsoid.hpp"





namespace rg
{
	/// @ingroup CoreEnum
	/// @brief DrawMethod enum type
	enum class DrawMethod 
	{
		Replace,	///< replace pixel value with new value.
		Add			///< add a new pixel value to an existing value.
	};


	/// @ingroup CoreClass
	/// @brief	A DrawShape2D api.
	template <typename T, typename Shape>
	class RIGELCORE_API DrawShape2D
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	target   	The image object on which the Shape will be drawn.
		/// @param 		   	shape	 	The shape to be drawn.
		/// @param 		   	val		 	The value inside shape.
		/// @param 		   	drawtype 	The drawtype. If there is an existing value of the drawn object, whether to replace or add. 
		/// @param 		   	transform	The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

		static void execute(Image<T, 2>* target, const Shape& shape, T val, DrawMethod drawtype, const RgMatrix3x3f& transform);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	target   	The image object on which the Shape will be drawn.
		/// @param 		   	shape	 	The shape to be drawn.
		/// @param 		   	val		 	The value inside shape.
		/// @param 		   	drawtype 	The drawtype. If there is an existing value of the drawn object, whether to replace or add.
		/// @param 		   	transform	The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

		static void execute(Image<T, 2>* target, const std::vector<Shape>& shape, std::vector<T> val, DrawMethod drawtype, const RgMatrix3x3f& transform);
	};

	/// @ingroup CoreClass
	/// @brief	A DrawShape3D api.
	/// 		You can draw shapes such as boxes, cylinders, ellipsoids and spheres in 3D space.
	template <typename T, typename Shape>
	class RIGELCORE_API DrawShape3D
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	target   	The image object on which the Shape will be drawn.
		/// @param 		   	shape	 	The shape to be drawn.
		/// @param 		   	val		 	The value inside shape.
		/// @param 		   	drawtype 	The drawtype. If there is an existing value of the drawn object, whether to replace or add.
		/// @param 		   	transform	The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

		static void execute(Image<T, 3>* target, const Shape& shape, T val, DrawMethod drawtype, const RgMatrix4x4f& transform);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param        	target   	The image object on which the Shape will be drawn.
		/// @param 		   	shape	 	The shape to be drawn.
		/// @param 		   	val		 	The value inside shape.
		/// @param 		   	drawtype 	The drawtype. If there is an existing value of the drawn object, whether to replace or add.
		/// @param 		   	transform	The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

		static void execute(Image<T, 3>* target, const std::vector<Shape>& shape, const std::vector<T>& val, DrawMethod drawtype, const RgMatrix4x4f& transform);
	};



}





///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw box
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawBox(rg::Image<T, 2>* target, const RgBox2f& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f())
{	rg::DrawShape2D<T, RgBox2f>::execute(target, shape, val, drawtype, transform);	}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw boxes
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param        	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawBoxes(rg::Image<T, 2>* target, const std::vector<RgBox2f>& shape, std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f()) 
{	rg::DrawShape2D<T, RgBox2f>::execute(target, shape, val, drawtype, transform);	}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw box
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

template <typename T>
void rgDrawBox(rg::Image<T, 3>* target, const RgBox3f& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f())
{	rg::DrawShape3D<T, RgBox3f>::execute(target, shape, val, drawtype, transform);}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw boxes
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param        	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawBoxes(rg::Image<T, 3>* target, const std::vector<RgBox3f>& shape, std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f()) 
{ rg::DrawShape3D<T, RgBox3f>::execute(target, shape, val, drawtype, transform); }




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw circle
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.

template <typename T>
void rgDrawCircle(rg::Image<T, 2>* target, const RgSphere2f& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f()) 
{ rg::DrawShape2D<T, RgSphere2f>::execute(target, shape, val, drawtype, transform); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw circles
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawCircles(rg::Image<T, 2>* target, const std::vector<RgSphere2f>& shape, const std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f()) 
{ rg::DrawShape2D<T, RgSphere2f>::execute(target, shape, val, drawtype, transform); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw sphere
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawSphere(rg::Image<T, 3>* target, const RgSphere3f& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f())	
{	rg::DrawShape3D<T, RgSphere3f>::execute(target, shape, val, drawtype, transform);}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw spheres
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawSpheres(rg::Image<T, 3>* target, const std::vector<RgSphere3f>& shape, const std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f()) 
{ rg::DrawShape3D<T, RgSphere3f>::execute(target, shape, val, drawtype, transform); }




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw cylinder
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawCylinder(rg::Image<T, 3>* target, const rg::Cylinder& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f())		
{	rg::DrawShape3D<T, rg::Cylinder>::execute(target, shape, val, drawtype, transform);}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw cylinders
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawCylinders(rg::Image<T, 3>* target, const std::vector<rg::Cylinder>& shape, const std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f()) 
{ rg::DrawShape3D<T, rg::Cylinder>::execute(target, shape, val, drawtype, transform); }




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw ellipse
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawEllipse(rg::Image<T, 2>* target, const rg::Ellipsoid<2>& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f())	
{	rg::DrawShape2D<T, rg::Ellipsoid<2> >::execute(target, shape, val, drawtype, transform);}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw ellipses
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawEllipses(rg::Image<T, 2>* target, const std::vector<rg::Ellipsoid<2>>& shape, const std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix3x3f& transform = RgMatrix3x3f()) 
{ rg::DrawShape2D<T, rg::Ellipsoid<2> >::execute(target, shape, val, drawtype, transform); }



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw ellipsoid
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawEllipsoid(rg::Image<T, 3>* target, const rg::Ellipsoid<3>& shape, T val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f())	
{	rg::DrawShape3D<T, rg::Ellipsoid<3> >::execute(target, shape, val, drawtype, transform);}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Draw ellipsoids
///
/// @param        	target   	The image object on which the Shape will be drawn.
/// @param 		   	shape	 	The shape to be drawn.
/// @param 		   	val		 	The value inside shape.
/// @param 		   	drawtype 	(Optional) The drawtype. If there is an existing value of the drawn object, whether to replace or add.
/// @param 		   	transform	(Optional) The transform. When it is necessary to apply a position transformation to an object of a shape, a transformation matrix is passed as an argument.
template <typename T>
void rgDrawEllipsoids(rg::Image<T, 3>* target, const std::vector<rg::Ellipsoid<3>>& shape, const std::vector<T>& val, rg::DrawMethod drawtype = rg::DrawMethod::Replace, const RgMatrix4x4f& transform = RgMatrix4x4f())
{ rg::DrawShape3D<T, rg::Ellipsoid<3> >::execute(target, shape, val, drawtype, transform); }