///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageNonLocalMaximaSup.h

#pragma once


namespace rg
{
	/// @ingroup IPClass
	/// @brief	A ImageNonLocalMaximaSup API
	/// 		Local Maximum 탐색을 위한 클래스로 지정된 커널 크기 범위 내에서 Local Maximum 이 아니라면 모두 SuppressVal 값으로 억제한다.
	/// 		Inplace 연산을 지원하지 않는다. input 이미지와 output 이미지는 같은 버퍼를 입력할 수 없다. 

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageNonLocalMaximaSup
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	지정된 커널의 크기내에서 Local Maximum을 탐색하고 Local Maximum 아 아닌 픽셀값을 지정된 픽셀값으로 대체(억제)한다.
		///
		/// @param 	input	   	The input image (must be different from output)
		/// @param 	threshold  	The threshold.
		/// @param  kernelRad  	The kernel radius.
		/// @param 	suppressVal	The suppress value, Local Maxima 가 아닌 픽셀을 이 값으로 대체.
		/// @param  output	   	The output Image.

		static void execute(rg::Image<T, Dim>* input, T threshold, const rg::Size<uint, Dim>& kernelRad, T suppressVal, rg::Image<T, Dim>* output);
	};
}




template <typename T, uint Dim>
void rgImageNonLocalMaximaSup(rg::Image<T, Dim>* input, T threshold, const rg::Size<uint, Dim>& kernelRad, T suppressVal, rg::Image<T, Dim>* output)
{
	rg::ImageNonLocalMaximaSup<T, Dim>::execute(input, threshold, kernelRad, suppressVal, output);
}

template <typename T, uint Dim>
typename rg::Image<T,Dim>::Pointer rgImageNonLocalMaximaSup(rg::Image<T, Dim>* input, T threshold, const rg::Size<uint, Dim>& kernelRad, T suppressVal)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageNonLocalMaximaSup<T, Dim>::execute(input, threshold, kernelRad, suppressVal, output.get());
	return output;
}


template <typename T, uint Dim>
void rgImageNonLocalMaximaSup(rg::Image<T, Dim>* input, T threshold, uint kernelRad, rg::Image<T, Dim>* output)
{
	rg::ImageNonLocalMaximaSup<T, Dim>::execute(input, threshold, rg::Size<uint, Dim>(kernelRad), T(), output);
}

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageNonLocalMaximaSup(rg::Image<T, Dim>* input, T threshold, uint kernelRad)
{
	typename rg::Image<T, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageNonLocalMaximaSup<T, Dim>::execute(input, threshold, rg::Size<uint, Dim>(kernelRad), T(), output.get());
	return output;
}


