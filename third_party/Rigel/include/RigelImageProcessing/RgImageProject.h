///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageProject.h

#pragma once


namespace rg
{
	/// @ingroup IPEnum
	/// @brief	Axis on which to project
	enum class ProjectionAxis		{
		ProjectX,	///< Project along with X-axis
		ProjectY,	///< Project along with Y-axis 
		ProjectZ 	///< Project along with Z-axis
	};

	/// @ingroup IPEnum
	/// @brief	When projecting in each direction, it is possible to select which method to use among the maximum value,
	/// 		minimum value, average value, or sum of pixels appearing on the path.
	/// 		
	enum class ProjectionMethod	{ 
		Sum,  ///< Calculate the sum of all pixels on the projection line
		Avg,  ///< Calculate the average of all pixels on the projection line
		Min,  ///< Calculate the minimum of all pixels on the projection line
		Max   ///< Calculate the maximum of all pixels on the projection line
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	It projects in a given direction to produce the resulting image with one dimensionality reduced. 
	/// 		
	class RIGELIMAGEPROCESSING_API ImageProject
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		/// 		In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<uchar, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		/// 		In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<ushort, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		///			In the case of a short input format, int must be used to express accumulated images, so the output image format has an int type.
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<short, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<int, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<uint, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<int, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<int, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<float, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<float, 1>* output, Stream* s = nullptr);


		///-------------------------------------------------------------------------------------------------
		/// @brief	A 1D image is obtained by projecting a 2D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<RgHalf, 2>* input, ProjectionAxis axis, ProjectionMethod method, Image<float, 1>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		///			In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<uchar, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 2>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		/// 		In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<ushort, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 2>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		/// 		In the case of a short input format, int must be used to express accumulated images, so the output image format has an int type.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<short, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<int, 2>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<uint, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<uint, 2>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<int, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<int, 2>* output, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<float, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<float, 2>* output, Stream* s = nullptr);


		///-------------------------------------------------------------------------------------------------
		/// @brief	A 2D image is obtained by projecting a 3D image in a given direction.
		///
		/// @param         	input 	The input image
		/// @param 		   	axis  	The axis to project
		/// @param 		   	method	The projection method. 
		/// @param         	output	The output image with reduced dimensions

		static void execute(Image<RgHalf, 3>* input, ProjectionAxis axis, ProjectionMethod method, Image<float, 2>* output, Stream* s = nullptr);


		static RgSize1u getProjectionSize(const RgSize2u& orgSize, rg::ProjectionAxis axis);
		static RgSize2u getProjectionSize(const RgSize3u& orgSize, rg::ProjectionAxis axis);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
/// 		In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
///
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<uchar, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<uint, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
/// 		In the case of uchar or ushort input format, uint must be used to express cumulative images, so the output image format has uint type.
/// 		
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<ushort, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<uint, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<short, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<int, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<uint, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<uint, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<int, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<int, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<float, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<float, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
/// @param         	output	The output image with reduced dimensions

template <uint Dim>inline void rgImageProject(rg::Image<RgHalf, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Image<float, Dim - 1>* output, rg::Stream* s = nullptr) { rg::ImageProject::execute(input, axis, method, output, s); }





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;uint,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<uint, Dim - 1>::Pointer rgImageProject(rg::Image<uchar, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<uint, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;uint,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<uint, Dim - 1>::Pointer rgImageProject(rg::Image<ushort, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<uint, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;int,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<int, Dim - 1>::Pointer rgImageProject(rg::Image<short, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<int, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;uint,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<uint, Dim - 1>::Pointer rgImageProject(rg::Image<uint, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<uint, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;int,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<int, Dim - 1>::Pointer rgImageProject(rg::Image<int, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<int, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image				
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;float,Dim - 1&gt;::Pointer.

template <uint Dim>
inline typename rg::Image<float, Dim - 1>::Pointer rgImageProject(rg::Image<float, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<float, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	A (Dim-1) Dimensional image is obtained by projecting a (Dim) Dimensional image in a given direction.
///
/// @tparam	Dim	Type of the dim.
/// 			
/// @param         	input 	The input image				
/// @param 		   	axis  	The axis to project
/// @param 		   	method	The projection method. 
///
/// @return	A rg::Image&lt;float,Dim - 1&gt;::Pointer.
template <uint Dim>
inline typename rg::Image<float, Dim - 1>::Pointer rgImageProject(rg::Image<RgHalf, Dim>* input, rg::ProjectionAxis axis, rg::ProjectionMethod method, rg::Stream* s = nullptr)
{
	auto output = rg::Image<float, Dim - 1>::New(input->getMemType(), rg::ImageProject::getProjectionSize(input->Size, axis), input->getDeviceID());
	rg::ImageProject::execute(input, axis, method, output.get(), s);
	return output;
}
