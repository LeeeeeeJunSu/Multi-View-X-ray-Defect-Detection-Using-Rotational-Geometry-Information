///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageWarp.h

#pragma once




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Write the value from one part of the source image to another part of the output image.
	/// 		To accomplish the mapping process, it might be necessary to do some interpolation for non-integer pixel locations, 
	/// 		since there will not always be a one-to-one-pixel correspondence between source and output images.
	/// 		We can express the remap for every pixel location (x,y) as:  <p>g(x, y) = f(h(x, y))</p>
	///			where g() is the remapped image, f() the source image and h(x, y) is the mapping function that operates on(x, y).
	///			Backward Mapping Table is used to express an arbitrary mapping relationship. Mapping Table and Source image are used 
	///			to determine pixel values of output image. In the figure below, in order to determine the pixel value of output(0,0), 
	///			the value of MappingTable(0,0) is read, and the value of SourceImage(2,0) is read using the value of (2, 0), which is the value of that position, 
	///			and Dest write to (0,0). The same procedure is performed for all remaining pixels.
	///			
	///	@image html "ip_ImageWarp.png"
	/// @image latex "ip_ImageWarp.png" width=0.8\textwidth
	///			
	/// 		
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageWarp
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Write the value from one part of the source image to another part of the output image.
		/// 		Backward Mapping Table is used to express an arbitrary mapping relationship. Mapping Table and Source image are used
		///
		/// @param         	image	The image.
		/// @param         	map  	The mapping table. 
		/// @param         	dst  	The output image.

		static void execute(Image<T, Dim>* image, Image<Point<float,Dim>, Dim>* map, Image<T, Dim>* dst);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Write the value from one part of the source image to another part of the output image.
/// 		Backward Mapping Table is used to express an arbitrary mapping relationship. Mapping Table and Source image are used
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	image	The image.
/// @param         	map  	The mapping table.
/// @param         	dst  	The output image.
/// 				
/// @sa ImageWarp

template <typename T, uint Dim>
void rgImageWarp(rg::Image<T, Dim>* image, rg::Image<rg::Point<float, Dim>, Dim>* map, rg::Image<T, Dim>* dst)
{rg::ImageWarp<T, Dim>::execute(image, map, dst);}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Write the value from one part of the source image to another part of the output image.
/// 		Backward Mapping Table is used to express an arbitrary mapping relationship. Mapping Table and Source image are used
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image.
/// 			
/// @param         	image	The image.
/// @param         	map  	The mapping table.
///
/// @return	A rg::Image&lt;T,Dim&gt; object pointer of the output image.
/// 		
/// @sa ImageWarp

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageWarp(rg::Image<T, Dim>* image, rg::Image<rg::Point<float, Dim>, Dim>* map)
{
	typename rg::Image<T, Dim>::Pointer dst = image->copy(RgCopyNoPixels);
	rg::ImageWarp<T, Dim>::execute(image, map, dst.get());
	return dst;
}
