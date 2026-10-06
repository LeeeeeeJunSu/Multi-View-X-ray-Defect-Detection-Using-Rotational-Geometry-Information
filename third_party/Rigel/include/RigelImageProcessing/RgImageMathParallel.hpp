#ifndef __RIGEL_IMAGE_MATH_PARALLEL_FUNCTIONS_HPP__
#define __RIGEL_IMAGE_MATH_PARALLEL_FUNCTIONS_HPP__



namespace rg
{

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageMathParallel
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	dst = src + val
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	src 	If non-null, source for the.
		/// @param 		   	val 	The value.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void add(rg::Image<T, 3>* src, rg::Image<T, 3>* dst, const T& val, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	 dst = op1 + op2
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	op1 	The first operation.
		/// @param        	op2 	The second operation.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void add(rg::Image<T, 3>* op1, rg::Image<T, 3>* op2, rg::Image<T, 3>* dst, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);


		///-------------------------------------------------------------------------------------------------
		/// @brief	dst = src - val
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	src 	If non-null, source for the.
		/// @param 		   	val 	The value.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void sub(rg::Image<T, 3>* src, rg::Image<T, 3>* dst, const T& val, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	 dst = op1 - op2
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	op1 	The first operation.
		/// @param        	op2 	The second operation.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void sub(rg::Image<T, 3>* op1, rg::Image<T, 3>* op2, rg::Image<T, 3>* dst, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);



		///-------------------------------------------------------------------------------------------------
		/// @brief	 dst = op1 / op2
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	op1 	The first operation.
		/// @param        	op2 	The second operation.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void div(rg::Image<T, 3>* op1, rg::Image<T, 3>* op2, T replaceNanTo, rg::Image<T, 3>* dst, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);



		///-------------------------------------------------------------------------------------------------
		/// @brief	dst = src * val
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	src 	If non-null, source for the.
		/// @param 		   	val 	The value.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void mul(rg::Image<T, 3>* src, rg::Image<T, 3>* dst, const float& val, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	 dst = op1 * op2
		///
		/// @tparam	T  	Generic type parameter.
		/// @param        	op1 	The first operation.
		/// @param        	op2 	The second operation.
		/// @param        	dst 	If non-null, destination for the.
		/// @param        	mask	(Optional) The mask.
		/// @param			devs	A pointer to the computation devices to be used for the operation
		static void mul(rg::Image<T, 3>* op1, rg::Image<T, 3>* op2, rg::Image<T, 3>* dst, rg::MaskImage<3>* mask, ComputationDevicesPtr devs);

	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	dst = src + val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void addParallel(Image<T, 3>* src, const T& val, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr) 
	{ 
		rg::ImageMathParallel<T>::add(src, dst, val, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return src + val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source image object
	/// @param 		   	val 	The constant value.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer addParallel(Image<T, 3>* src, const T& val, MaskImage<3>* mask = nullptr) 
	{ 
		auto dst = src->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::add(src, dst.get(), val, mask, devs);
		return dst;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 dst = op1 + op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void addParallel(Image<T, 3>* op1, Image<T, 3>* op2, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr) 
	{ 
		rg::ImageMathParallel<T>::add(op1, op2, dst, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return op1 + op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer addParallel(Image<T, 3>* op1, Image<T, 3>* op2, MaskImage<3>* mask = nullptr)
	{
		auto dst = src->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::add(op1, op2, dst.get(), mask, devs);
		return dst;
	}





	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	dst = src - val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void subParallel(Image<T, 3>* src, const T& val, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr)
	{
		rg::ImageMathParallel<T>::sub(src, dst, val, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return src - val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source image object
	/// @param 		   	val 	The constant value.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer subParallel(Image<T, 3>* src, const T& val, MaskImage<3>* mask = nullptr)
	{
		auto dst = src->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::sub(src, dst.get(), val, mask, devs);
		return dst;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 dst = op1 - op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void subParallel(Image<T, 3>* op1, Image<T, 3>* op2, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr)
	{
		rg::ImageMathParallel<T>::sub(op1, op2, dst, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return op1 - op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer subParallel(Image<T, 3>* op1, Image<T, 3>* op2, MaskImage<3>* mask = nullptr)
	{
		auto dst = op1->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::sub(op1, op2, dst.get(), mask, devs);
		return dst;
	}





	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 dst = op1 / op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void divParallel(Image<T, 3>* op1, Image<T, 3>* op2, T replaceNanTo, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr)
	{
		rg::ImageMathParallel<T>::div(op1, op2, replaceNanTo, dst, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return op1 / op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer divParallel(Image<T, 3>* op1, Image<T, 3>* op2, T replaceNanTo, MaskImage<3>* mask = nullptr)
	{
		auto dst = op1->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::div(op1, op2, replaceNanTo, dst.get(), mask, devs);
		return dst;
	}







	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	dst = src * val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void mulParallel(Image<T, 3>* src, const float& val, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr)
	{
		rg::ImageMathParallel<T>::mul(src, dst, val, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return src * val
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	src 	If non-null, source image object
	/// @param 		   	val 	The constant value.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer mulParallel(Image<T, 3>* src, const float& val, MaskImage<3>* mask = nullptr)
	{
		auto dst = src->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::mul(src, dst.get(), val, mask, devs);
		return dst;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 dst = op1 * op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	template <typename T>	void mulParallel(Image<T, 3>* op1, Image<T, 3>* op2, Image<T, 3>* dst, MaskImage<3>* mask = nullptr, ComputationDevicesPtr devs = nullptr)
	{
		rg::ImageMathParallel<T>::mul(op1, op2, dst, mask, devs);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return op1 * op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	/// @param			devs	A pointer to the computation devices to be used for the operation
	///
	/// @return	An Image&lt;T,3&gt; object pointer.

	template <typename T>	typename Image<T, 3>::Pointer mulParallel(Image<T, 3>* op1, Image<T, 3>* op2, MaskImage<3>* mask = nullptr)
	{
		auto dst = op1->copy(RgCopyNoPixels);
		rg::ImageMathParallel<T>::mul(op1, op2, dst.get(), mask, devs);
		return dst;
	}


}
#endif
