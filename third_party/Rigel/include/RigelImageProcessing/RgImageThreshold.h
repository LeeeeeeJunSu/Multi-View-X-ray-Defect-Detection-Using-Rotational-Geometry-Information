///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageThreshold.h

#pragma once




namespace rg
{
	class Stream;
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Applies a fixed threshold to each image pixel.
	///
	/// @tparam	T1 	Generic type parameter of image.
	/// @tparam	T2 	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image

	template <typename T1, typename T2, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageThresholdBinary
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to get a binary image out of a gray-scale image.
		/// 		
		/// 		src > Threshold ? HighVal : LowVal
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	LowVal   	The low value.
		/// @param 		   	HighVal  	The high value.

		static void executeBinary(rg::Image<T1, Dim>* img, rg::Image<T2, Dim>* dst, float Threshold, float LowVal, float HighVal, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);

		static void executeBinary(rg::Image<T1, Dim>* img, rg::Image<T2, Dim>* dst, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVAl, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);
	};




	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Applies a fixed threshold to each image pixel.
	/// 		There are several types of thresholding supported by the ImageThreshold class
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageThreshold
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		///
		/// 		src > Threshold ? ResetVal : src
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	ResetVal 	The reset value.
		/// @param         	mask	 	The mask.

		static void executeTruncate(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);



		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		///
		/// 		src > Threshold ? src : ResetVal
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	ResetVal 	The reset value.
		/// @param         	mask	 	The mask.

		static void executeTruncateInv(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);


		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too small values.
		/// 		
		/// 		src > Threshold ? src : 0
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param         	mask	 	The mask.

		static void executeToZero(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		/// 		
		/// 		src > Threshold ? 0 : src
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param         	mask	 	The mask.

		static void executeToZeroInv(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, rg::MaskImage<Dim>* mask, rg::Stream* s = nullptr);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.

template <typename T1, typename T2, uint Dim>
void rgImageThresholdBinary(rg::Image<T1, Dim>* img, rg::Image<T2, Dim>* dst, float Threshold, float LowVal = 0, float HighVal = 1, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThresholdBinary<T1, T2, Dim>::executeBinary(img, dst, Threshold, LowVal, HighVal, mask, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 			(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.

template <typename T1, typename T2, uint Dim>
void rgImageThresholdBinary(rg::Image<T1, Dim>* img, rg::Image<T2, Dim>* dst, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThresholdBinary<T1, T2, Dim>::executeBinary(img, dst, lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdBinary(rg::Image<T, Dim>* img, float Threshold, float LowVal = 0, float HighVal = 1, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdBinary<T, T, Dim>::executeBinary(img, dst.get(), Threshold, LowVal, HighVal, mask, s);
	return dst;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a ranged threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 		The input image.
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.




template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdBinary(rg::Image<T, Dim>* img, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdBinary<T, T, Dim>::executeBinary(img, dst.get(), lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, s);
	return dst;
}






///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too large values.
///
///			src > Threshold ? ResetVal : src
///			
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.

template <typename T, uint Dim>
void rgImageThresholdTruncate(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThreshold<T, Dim>::executeTruncate(img, dst, Threshold, ResetVal, mask, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? ResetVal : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdTruncate(rg::Image<T, Dim>* img, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T, Dim>::executeTruncate(img, dst.get(), Threshold, ResetVal, mask);
	return dst;
}









///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too small values.
///
///			src > Threshold ? src : ResetVal
///			
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.

template <typename T, uint Dim>
void rgImageThresholdTruncateInv(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThreshold<T, Dim>::executeTruncateInv(img, dst, Threshold, ResetVal, mask, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too small values.
/// 		
/// 		src > Threshold ? ResetVal : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdTruncateInv(rg::Image<T, Dim>* img, float Threshold, float ResetVal, rg::MaskImage<Dim>* mask = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T, Dim>::executeTruncateInv(img, dst.get(), Threshold, ResetVal, mask);
	return dst;
}







///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too small values.
/// 		
/// 		(src > Threshold) ? src : 0
/// 		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.

template <typename T, uint Dim>
void rgImageThresholdToZero(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThreshold<T, Dim>::executeToZero(img, dst, Threshold, mask, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too small values.
/// 		
/// 		src > Threshold ? src : 0
/// 		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdToZero(rg::Image<T, Dim>* img, float Threshold, rg::MaskImage<Dim>* mask = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T, Dim>::executeToZero(img, dst.get(), Threshold, mask);
	return dst;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? 0 : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.

template <typename T, uint Dim>
void rgImageThresholdToZeroInv(rg::Image<T, Dim>* img, rg::Image<T, Dim>* dst, float Threshold, rg::MaskImage<Dim>* mask = nullptr, rg::Stream* s = nullptr)
{
	rg::ImageThreshold<T, Dim>::executeToZeroInv(img, dst, Threshold, mask, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? 0 : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The image image.
/// @param 		   	Threshold	The threshold value.
/// @param         	mask	 	(Optional) The mask image.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgImageThresholdToZeroInv(rg::Image<T, Dim>* img, float Threshold, rg::MaskImage<Dim>* mask = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T, Dim>::executeToZeroInv(img, dst.get(), Threshold, mask);
	return dst;
}






namespace rg
{

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Applies a fixed threshold to each image pixel.
	///
	/// @tparam	T1 	Generic type parameter of image.
	/// @tparam	T2 	Generic type parameter of image.
	/// @tparam	Dim	Dimension of the image

	template <typename T1, typename T2>
	class RIGELIMAGEPROCESSING_API ImageThresholdBinaryParallel
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to get a binary image out of a gray-scale image.
		/// 		
		/// 		src > Threshold ? HighVal : LowVal
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	LowVal   	The low value.
		/// @param 		   	HighVal  	The high value.

		static void executeBinary(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float Threshold, float LowVal, float HighVal, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

		static void executeBinary(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVAl, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);
	};




	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageThresholdParallel
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		///
		/// 		src > Threshold ? ResetVal : src
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	ResetVal 	The reset value.
		/// @param         	mask	 	The mask.

		static void executeTruncate(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, float ResetVal, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);



		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		///
		/// 		src > Threshold ? src : ResetVal
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param 		   	ResetVal 	The reset value.
		/// @param         	mask	 	The mask.

		static void executeTruncateInv(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, float ResetVal, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);


		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too small values.
		/// 		
		/// 		src > Threshold ? src : 0
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param         	mask	 	The mask.

		static void executeToZero(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	The function is used to filter out pixels with too large values.
		/// 		
		/// 		src > Threshold ? 0 : src
		///
		/// @param         	img		 	The input image.
		/// @param         	dst		 	The output image
		/// @param 		   	Threshold	The threshold.
		/// @param         	mask	 	The mask.

		static void executeToZeroInv(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);
	};
}



///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.

template <typename T1, typename T2>
void rgImageThresholdBinaryParallel(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float Threshold, float LowVal = 0, float HighVal = 1, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdBinaryParallel<T1, T2>::executeBinary(img, dst, Threshold, LowVal, HighVal, mask, devs);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 			(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.

template <typename T1, typename T2>
void rgImageThresholdBinaryParallel(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdBinaryParallel<T1, T2>::executeBinary(img, dst, lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T, uint Dim>
typename rg::Image<T, 3>::Pointer rgImageThresholdBinaryParallel(rg::Image<T, 3>* img, float Threshold, float LowVal = 0, float HighVal = 1, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdBinaryParallel<T, T>::executeBinary(img, dst.get(), Threshold, LowVal, HighVal, mask, devs);
	return dst;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a ranged threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 		The input image.
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.




template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdBinaryParallel(rg::Image<T, 3>* img, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdBinaryParallel<T, T>::executeBinary(img, dst.get(), lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, devs);
	return dst;
}





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.

template <typename T1, typename T2>
void rgImageThresholdParallelBinary(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float Threshold, float LowVal, float HighVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdBinaryParallel<T1, T2>::executeBinary(img, dst, Threshold, LowVal, HighVal, mask, devs);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 			(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T1 	Generic type parameter of image.
/// @tparam	T2 	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.

template <typename T1, typename T2>
void rgImageThresholdParallelBinary(rg::Image<T1, 3>* img, rg::Image<T2, 3>* dst, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdBinaryParallel<T1, T2>::executeBinary(img, dst, lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		src > Threshold ? HighVal : LowVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	LowVal   	(Optional) The low value.
/// @param 		   	HighVal  	(Optional) The high value.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelBinary(rg::Image<T, 3>* img, float Threshold, float LowVal, float HighVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdParallel<T, T>::executeBinary(img, dst.get(), Threshold, LowVal, HighVal, mask, devs);
	return dst;
}


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a ranged threshold to each image pixel.
/// 		The ImageThreshold is used to get a binary image out of a gray-scale image.
/// 		
/// 		(src > lowThreshold&& src <= highThreshold) ? inRangeVal : outOfRangeVal
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 		The input image.
/// @param 		   	lowThreshold   	The low threshold.
/// @param 		   	highThreshold  	The high threshold.
/// @param 		   	inRangeVal		The value assigned if the value is within the specified range.
/// @param 		   	outOfRangeVal	The value assigned if the value is outside the specified range.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.




template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelBinary(rg::Image<T, 3>* img, float lowThreshold, float highThreshold, float inRangeVal, float outOfRangeVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdParallel<T, T>::executeBinary(img, dst.get(), lowThreshold, highThreshold, inRangeVal, outOfRangeVal, mask, devs);
	return dst;
}






///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too large values.
///
///			src > Threshold ? ResetVal : src
///			
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.

template <typename T>
void rgImageThresholdParallelTruncate(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, float ResetVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdParallel<T>::executeTruncate(img, dst, Threshold, ResetVal, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? ResetVal : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelTruncate(rg::Image<T, 3>* img, float Threshold, float ResetVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdParallel<T>::executeTruncate(img, dst.get(), Threshold, ResetVal, mask, devs);
	return dst;
}









///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too small values.
///
///			src > Threshold ? src : ResetVal
///			
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.

template <typename T>
void rgImageThresholdParallelTruncateInv(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, float ResetVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThresholdParallel<T>::executeTruncateInv(img, dst, Threshold, ResetVal, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
/// 		The function is used to filter out pixels with too small values.
/// 		
/// 		src > Threshold ? ResetVal : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param 		   	ResetVal 	The reset value.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelTruncateInv(rg::Image<T, 3>* img, float Threshold, float ResetVal, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThresholdParallel<T>::executeTruncateInv(img, dst.get(), Threshold, ResetVal, mask, devs);
	return dst;
}







///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too small values.
/// 		
/// 		(src > Threshold) ? src : 0
/// 		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.

template <typename T>
void rgImageThresholdParallelToZero(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThreshold<T>::executeToZero(img, dst, Threshold, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too small values.
/// 		
/// 		src > Threshold ? src : 0
/// 		
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelToZero(rg::Image<T, 3>* img, float Threshold, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T>::executeToZero(img, dst.get(), Threshold, mask, devs);
	return dst;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? 0 : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The input image.
/// @param         	dst		 	The output image
/// @param 		   	Threshold	The threshold.
/// @param         	mask	 	(Optional) The mask.

template <typename T>
void rgImageThresholdParallelToZeroInv(rg::Image<T, 3>* img, rg::Image<T, 3>* dst, float Threshold, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	rg::ImageThreshold<T>::executeToZeroInv(img, dst, Threshold, mask, devs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies a fixed threshold to each image pixel.
///			The function is used to filter out pixels with too large values.
/// 		
/// 		src > Threshold ? 0 : src
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of the image
/// 			
/// @param         	img		 	The image image.
/// @param 		   	Threshold	The threshold value.
/// @param         	mask	 	(Optional) The mask image.
///
/// @return	A rg::Image&lt;T,Dim&gt;::Pointer.

template <typename T>
typename rg::Image<T, 3>::Pointer rgImageThresholdParallelToZeroInv(rg::Image<T, 3>* img, float Threshold, rg::MaskImage<3>* mask = nullptr, rg::ComputationDevicesPtr devs = nullptr)
{
	auto dst = img->copy(RgCopyNoPixels);
	rg::ImageThreshold<T>::executeToZeroInv(img, dst.get(), Threshold, mask, devs);
	return dst;
}