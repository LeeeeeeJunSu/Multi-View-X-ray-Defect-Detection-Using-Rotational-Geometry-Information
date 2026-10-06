///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageStatistics.h

#ifndef __INTERNAL_IMAGE_STATITICS_HPP__
#define __INTERNAL_IMAGE_STATITICS_HPP__



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculate sum image image.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceSum
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A double.

		static double execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};




	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceNorm
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A double.

		static double execute(rg::Image<T, Dim>* img, uint p, rg::Image<uchar, Dim>* mask);
	};







	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Finds and returns the smallest value among image pixels.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMin
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A smallest value among image pixels.

		static T execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Finds and returns the largest value among image pixels.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMax
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A largest value among image pixels.

		static T execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Finds and returns the smallest and largest values among image pixels.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMinMax
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img   	The input image
		/// @param  [out]	minVal	A smallest value among image pixels.
		/// @param  [out]	maxVal	A largest value among image pixels.
		/// @param         	mask  	If non-null, the mask image.

		static void execute(rg::Image<T, Dim>* img, T *minVal, T *maxVal, rg::Image<uchar, Dim>* mask);
	};

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API SampledReduceMinMax
	{
	public:
		static void execute(rg::Image<T, Dim>* img, T *minVal, T *maxVal, uint sampleStride, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculates the mean of image pixel values..
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMean
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A mean of the image.

		static double execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculates the standard deviation of image pixel values.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceStddev
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	A standard deviation of the image.

		static double execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculates the mean and standard deviation of image pixel values.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMeanStddev
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	It returns a value of type double2, and the x element of this value stores the mean / y element stores the standard deviation.

		static rg::double2 execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Calculates the total variation of image pixel values.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceTotalVariation
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	Total variation of image

		static double execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Find and returns the value and location of the pixel with the smallest value among image pixel values.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMinLoc
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return	Returns a value of type pair of value and position. The value of the first element represents the minimum detected pixel value, and the second element represents the location of the corresponding pixel.

		static std::pair<T, rg::Index<uint, Dim>> execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Find and returns the value and location of the pixel with the largest value among image pixel values.
	///
	/// @tparam	T  	Generic type parameter of image.
	/// @tparam	Dim	Dimension of image

	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceMaxLoc
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	The input image
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return			Returns a value of type pair of value and position. The value of the first element represents the maximum detected pixel value, and the second element represents the location of the corresponding pixel.

		static std::pair<T, rg::Index<uint, Dim>> execute(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask);
	};









	template <typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ReduceDotProduct
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes
		///
		/// @param         	img 	Dot product of two scalar typed images (vector)
		/// @param         	mask	If non-null, the mask image.
		///
		/// @return			Returns a value of type pair of value and position. The value of the first element represents the maximum detected pixel value, and the second element represents the location of the corresponding pixel.

		static double execute(rg::Image<T, Dim>* img1, rg::Image<T, Dim>* img2, rg::Image<uchar, Dim>* mask);
	};


}





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculate sum image image.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	A maximum value of image.

template <typename T, uint Dim>	double rgReduceSum(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceSum<T, Dim>::execute(img, mask); }




template <typename T, uint Dim>	double rgReduceNorm(rg::Image<T, Dim>* img, uint p = 2, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceNorm<T, Dim>::execute(img, p, mask); }





///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Finds and returns the smallest value among image pixels.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	A minimum value of image.

template <typename T, uint Dim>	T rgReduceMin(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMin<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Finds and returns the largest value among image pixels.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	A T.

template <typename T, uint Dim>	T rgReduceMax(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMax<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Finds and returns the smallest and largest values among image pixels.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img   	The input image
/// @param  [out]	minVal	A smallest value among image pixels.
/// @param  [out]	maxVal	A largest value among image pixels.
/// @param         	mask  	(Optional) If non-null, the mask image.

template <typename T, uint Dim>	void rgReduceMinMax(rg::Image<T, Dim>* img, T *minVal, T *maxVal, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMinMax<T, Dim>::execute(img, minVal, maxVal, mask); }

template <typename T, uint Dim>	void rgSampledReduceMinMax(rg::Image<T, Dim>* img, T *minVal, T *maxVal, uint sampleStride, rg::Image<uchar, Dim>* mask = nullptr) { return rg::SampledReduceMinMax<T, Dim>::execute(img, minVal, maxVal, sampleStride, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculates the mean of image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	A mean of image

template <typename T, uint Dim>	double rgReduceMean(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMean<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculates the standard deviation of image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	A standard deviation of image.

template <typename T, uint Dim>	double rgReduceStddev(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceStddev<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculates the mean and standard deviation of image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	It returns a value of type double2, and the x element of this value stores the mean / y element stores the standard deviation.

template <typename T, uint Dim>	rg::double2 rgReduceMeanStddev(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMeanStddev<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Calculates the total variation of image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	Total variation of image

template <typename T, uint Dim>	double rgReduceTotalVariation(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceTotalVariation<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Find and returns the value and location of the pixel with the smallest value among image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	Returns a value of type pair of value and position. The value of the first element represents the minimum detected pixel value, and the second element represents the location of the corresponding pixel.

template <typename T, uint Dim>	std::pair<T, rg::Index<uint, Dim>> rgReduceMinLoc(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMinLoc<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Find and returns the value and location of the pixel with the largest value among image pixel values.
///
/// @tparam	T  	Generic type parameter of image.
/// @tparam	Dim	Dimension of image
/// 			
/// @param         	img 	The input image
/// @param         	mask	(Optional) If non-null, the mask image.
///
/// @return	Returns a value of type pair of value and position. The value of the first element represents the maximum detected pixel value, and the second element represents the location of the corresponding pixel.

template <typename T, uint Dim>	std::pair<T, rg::Index<uint, Dim>> rgReduceMaxLoc(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMaxLoc<T, Dim>::execute(img, mask); }


///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageSum
/// @deprecated
template <typename T, uint Dim>	double rgImageSum(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceSum<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageMin
/// @deprecated
template <typename T, uint Dim>	T rgImageMin(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMin<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageMax
/// @deprecated
template <typename T, uint Dim>	T rgImageMax(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMax<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageMinMax
/// @deprecated
template <typename T, uint Dim>	void rgImageMinMax(rg::Image<T, Dim>* img, T *minVal, T *maxVal, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMinMax<T, Dim>::execute(img, minVal, maxVal, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageMean
/// @deprecated
template <typename T, uint Dim>	double rgImageMean(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMean<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageStddev
/// @deprecated
template <typename T, uint Dim>	double rgImageStddev(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceStddev<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageMeanStddev
/// @deprecated
template <typename T, uint Dim>	rg::double2 rgImageMeanStddev(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceMeanStddev<T, Dim>::execute(img, mask); }

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	rgImageTotalVariation
/// @deprecated
template <typename T, uint Dim>	double rgImageTotalVariation(rg::Image<T, Dim>* img, rg::Image<uchar, Dim>* mask = nullptr) { return rg::ReduceTotalVariation<T, Dim>::execute(img, mask); }


#endif
