///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageProfile.h

#pragma once





namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Get the Pixel Value profile for a selected area in an image.
	/// @image html "ip_image_profile_example.png"
	/// @image latex "ip_image_profile_example.png" width=1.0\textwidth
	///
	/// @tparam	T  	Generic type parameter of input image
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageProfile
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The profile of the image pixel value on the line segment connecting the two points p1 and p2 is obtained.
		///
		/// @param         	input  	The input image.
		/// @param 		   	p1	   	The first point
		/// @param 		   	p2	   	The second point
		/// @param         	profile	The image for profile vector.

		static void execute(Image<T, Dim>* input, const Point<float, Dim>& p1, const Point<float, Dim>& p2, Image<T, 1>* profile);

		///-------------------------------------------------------------------------------------------------
		/// @brief	An image profile is obtained in the area represented by org, direction vector, and thickness vector.
		/// @image html "ip_image_profile.png"
		/// @image latex "ip_image_profile.png" width=0.7\textwidth
		///
		/// @param         	input			The input image.
		/// @param 		   	org				The origin point.
		/// @param 		   	dirVec			The direction vector.
		/// @param 		   	thicknessVec	The thickness vector.
		/// @param         	profile			The image for profile vector.

		static void execute(Image<T, Dim>* input, const Point<float, Dim>& org, const Vector<float, Dim>& dirVec, const Vector<float, Dim>& thicknessVec, Image<T, 1>* profile);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The profile of the image pixel value on the line segment connecting the two points p1 and p2 is obtained.
///
/// @tparam	T  	Generic type parameter of input image
/// @tparam	Dim	Dimension of image
/// @param         	input  	The input image.
/// @param 		   	p1	   	The first point
/// @param 		   	p2	   	The second point
/// @param         	profile	The image for profile vector.

template <typename T, uint Dim>
inline void rgImageProfile(rg::Image<T, Dim>* input, const rg::Point<float, Dim>& p1, const rg::Point<float, Dim>& p2, rg::Image<T, 1>* profile)
{
	rg::ImageProfile<T, Dim>::execute(input, p1, p2, profile);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The profile of the image pixel value on the line segment connecting the two points p1 and p2 is obtained.
///
/// @tparam	T  	Generic type parameter of input image
/// @tparam	Dim	Dimension of image
/// @param         	input	The input image.
/// @param 		   	p1   	The first point
/// @param 		   	p2   	The second point
///
/// @return	The image for profile vector.

template <typename T, uint Dim>
inline typename rg::Image<T, 1>::Pointer rgImageProfile(rg::Image<T, Dim>* input, const rg::Point<float, Dim>& p1, const rg::Point<float, Dim>& p2)
{
	typename rg::Image<T, 1>::Pointer profile = rg::Image<T, 1>::New(input->getMemType(), input->getDeviceID());
	rgImageProfile(input, p1, p2, profile.get());
	return profile;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	An image profile is obtained in the area represented by org, direction vector, and thickness vector.
/// @image html "ip_image_profile.png"
/// @image latex "ip_image_profile.png" width=0.7\textwidth
/// @tparam	T  	Generic type parameter of input image
/// @tparam	Dim	Dimension of image
/// @param         	input			The input image.
/// @param 		   	org				The origin point..
/// @param 		   	dirVec			The direction vector.
/// @param 		   	thicknessVec	The thickness vector.
/// @param         	profile			The image for profile vector.

template <typename T, uint Dim>
inline void rgImageProfile(rg::Image<T, Dim>* input, const rg::Point<float, Dim>& org, const rg::Vector<float, Dim>& dirVec, const rg::Vector<float, Dim>& thicknessVec, rg::Image<T, 1>* profile)
{
	rg::ImageProfile<T, Dim>::execute(input, org, dirVec, thicknessVec, profile);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	An image profile is obtained in the area represented by org, direction vector, and thickness vector.
/// @image html "ip_image_profile.png"
/// @image latex "ip_image_profile.png" width=0.7\textwidth
/// @tparam	T  	Generic type parameter of input image
/// @tparam	Dim	Dimension of image
/// @param         	input			The input image.
/// @param 		   	org				The origin point..
/// @param 		   	dirVec			The direction vector.
/// @param 		   	thicknessVec	The thickness vector.
///
/// @return	The image for profile vector..

template <typename T, uint Dim>
inline typename rg::Image<T, 1>::Pointer rgImageProfile(rg::Image<T, Dim>* input, const rg::Point<float, Dim>& org, const rg::Vector<float, Dim>& dirVec, const rg::Vector<float, Dim>& thicknessVec)
{
	typename rg::Image<T, 1>::Pointer profile = rg::Image<T, 1>::New(input->getMemType(), input->getDeviceID());
	rgImageProfile(input, org, dirVec, thicknessVec, profile.get());
	return profile;
}