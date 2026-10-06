///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageIntegral.h

#pragma once

#include "RgImageProcessingScratchBuffer.h"




namespace rg
{
	///------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	The integral image is calculated using the summed area table.
	/// 		A summed-area table is a data structure and algorithm for quickly and efficiently generating the sum of values in a rectangular subset of a grid.
	/// 		In the image processing domain, it is also known as an integral image
	/// @image html "ip_integral_image.png"
	/// @image latex "ip_integral_image.png" width=0.6\textwidth
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// 			
	/// @remark If the size of the image is large, be careful as it may exceed the range of 32 single precision floating point format.
	/// 		Also, it should be noted that precision may be reduced if it has a large value due to the limitation of floating point.
	/// 		float 출력은 누적 합이 2^24 을 넘는 순간부터 정밀도가 손실된다 (ushort 기준 약 256x256 부터).
	/// 		대용량/고정밀 용도에는 double 출력 오버로드를 사용할 것 — 정수 입력은 총합 2^53 까지 비트 정확하다.

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageIntegral
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculate the integral image
		///
		/// @param         	img   	The image.
		/// @param         	output	The output.
		/// @param         	buffer	The scratch buffer.

		static void execute(Image<T, Dim>* img, Image<float, Dim>* output, rg::ScratchBuffer<float, Dim>* buffer);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculate the integral image with double precision accumulation.
		/// 		정수 입력은 총합 2^53 까지 비트 정확 — 대용량 영상 권장 경로.

		static void execute(Image<T, Dim>* img, Image<double, Dim>* output, rg::ScratchBuffer<double, Dim>* buffer);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The integral image is calculated using the summed area table.
/// 		A summed-area table is a data structure and algorithm for quickly and efficiently generating the sum of values in a rectangular subset of a grid.
/// 		In the image processing domain, it is also known as an integral image
/// @image html "ip_integral_image.png"
/// @image latex "ip_integral_image.png" width=0.6\textwidth	
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param         	img   	The input image.
/// @param         	output	The output.
/// @param         	buffer	(Optional) The scratch  buffer.

template <typename T, uint Dim>
void rgImageIntegral(rg::Image<T, Dim>* img, rg::Image<float, Dim>* output, rg::ScratchBuffer<float, Dim>* buffer = nullptr)
{rg::ImageIntegral<T, Dim>::execute(img, output, buffer);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	The integral image is calculated using the summed area table.
/// 		A summed-area table is a data structure and algorithm for quickly and efficiently generating the sum of values in a rectangular subset of a grid.
/// 		In the image processing domain, it is also known as an integral image
/// @image html "ip_integral_image.png"
/// @image latex "ip_integral_image.png" width=0.6\textwidth
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of the image.
/// 			
/// @param         	img   	The input image.
/// @param         	buffer	(Optional) The scratch buffer.
///
/// @return	A rg::Image&lt;float,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageIntegral(rg::Image<T, Dim>* img, rg::ScratchBuffer<float, Dim>* buffer = nullptr)
{
	typename rg::Image<float, Dim>::Pointer output = rg::Image<float, Dim>::New(img->getMemType(), img->getSize(), img->getDeviceID());
	rg::ImageIntegral<T, Dim>::execute(img, output.get(), buffer);
	return output;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	double 정밀도 적분 영상 (out-parameter 버전).
/// 		정수 입력은 총합 2^53 까지 비트 정확하므로 대용량 영상에 권장한다.

template <typename T, uint Dim>
void rgImageIntegral(rg::Image<T, Dim>* img, rg::Image<double, Dim>* output, rg::ScratchBuffer<double, Dim>* buffer = nullptr)
{
	rg::ImageIntegral<T, Dim>::execute(img, output, buffer);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	double 정밀도 적분 영상 (반환 버전).

template <typename T, uint Dim>
typename rg::Image<double, Dim>::Pointer rgImageIntegralD(rg::Image<T, Dim>* img, rg::ScratchBuffer<double, Dim>* buffer = nullptr)
{
	typename rg::Image<double, Dim>::Pointer output = rg::Image<double, Dim>::New(img->getMemType(), img->getSize(), img->getDeviceID());
	rg::ImageIntegral<T, Dim>::execute(img, output.get(), buffer);
	return output;
}
