#ifndef __RIGEL_IMAGE_MATH_FUNCTIONS_HPP__
#define __RIGEL_IMAGE_MATH_FUNCTIONS_HPP__
#include "RigelCore/RgFunctional.hpp"
#include "RgImageTransform.h"
#include "RgImageStatistics.h"
#include "RgImageMaskOperation.h"
#include <type_traits>







namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Absolute  dst = ||src||
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void abs(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Abs<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Abs  - return ||src||
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	abs(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr)	{	return transform(src, Abs<T>(), mask);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	dst = || op1 - op2 ||
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void absDiff(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, AbsDiff<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return || op1 - op2 ||
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer absDiff(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, AbsDiff<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	dst = src + val
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void add(Image<T, Dim>* src, const T& val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)	{	transform(src, AddConstant<T>(val), dst, mask, stream);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return src + val
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source image object
	/// @param 		   	val 	The constant value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer add(Image<T, Dim>* src, const T& val, MaskImage<Dim>* mask = nullptr)	{		return transform(src, AddConstant<T>(val), mask);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	 dst = op1 + op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void add(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) 	{ transform(op1, op2, Add<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	return op1 + op2
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer add(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) 	{ return transform(op1, op2, Add<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Computes a logical AND between two mask images.
	///
	/// Every non-zero input pixel is treated as true. The output pixel is 255 when both inputs are
	/// non-zero, otherwise 0. This overload set accepts either raw uchar images or MaskImage wrappers,
	/// and supports both caller-provided output and returned-output forms.
	///
	/// Example:
	/// @code
	/// rg::maskAnd(maskA.get(), maskB.get(), outputMask.get());       // output = A & B
	/// auto overlap = rg::maskAnd(maskA.get(), maskB.get());          // returns a new MaskImage
	/// auto overlapImage = rg::maskAnd(imageA.get(), imageB.get());   // returns a new Image<uchar, Dim>
	/// @endcode
	///
	/// @tparam	Dim	Dimension of the mask image.
	/// @param	op1	The first mask. Non-zero pixels are true.
	/// @param	op2	The second mask. Non-zero pixels are true.
	/// @param	dst	The output mask. True pixels are written as 255.
	/// @return	A new mask image for overloads without dst.
	template <uint Dim>	void maskAnd(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2, Image<uchar, Dim>* dst) { ImageMaskOperation<Dim>::executeAnd(op1, op2, dst); }
	template <uint Dim>	typename Image<uchar, Dim>::Pointer maskAnd(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2) { auto dst = op1->copy(RgCopyNoPixels); ImageMaskOperation<Dim>::executeAnd(op1, op2, dst.get()); return dst; }
	template <uint Dim>	void maskAnd(MaskImage<Dim>* op1, MaskImage<Dim>* op2, MaskImage<Dim>* dst) { ImageMaskOperation<Dim>::executeAnd(op1->getImage().get(), op2->getImage().get(), dst->getImage().get()); }
	template <uint Dim>	typename MaskImage<Dim>::Pointer maskAnd(MaskImage<Dim>* op1, MaskImage<Dim>* op2) { return MaskImage<Dim>::New(maskAnd(op1->getImage().get(), op2->getImage().get())); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Computes a logical OR between two mask images.
	///
	/// Every non-zero input pixel is treated as true. The output pixel is 255 when either input is
	/// non-zero, otherwise 0.
	///
	/// Example:
	/// @code
	/// rg::maskOr(maskA.get(), maskB.get(), outputMask.get());      // output = A | B
	/// auto combined = rg::maskOr(maskA.get(), maskB.get());        // returns a new MaskImage
	/// @endcode
	///
	/// @tparam	Dim	Dimension of the mask image.
	/// @param	op1	The first mask. Non-zero pixels are true.
	/// @param	op2	The second mask. Non-zero pixels are true.
	/// @param	dst	The output mask. True pixels are written as 255.
	/// @return	A new mask image for overloads without dst.
	template <uint Dim>	void maskOr(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2, Image<uchar, Dim>* dst) { ImageMaskOperation<Dim>::executeOr(op1, op2, dst); }
	template <uint Dim>	typename Image<uchar, Dim>::Pointer maskOr(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2) { auto dst = op1->copy(RgCopyNoPixels); ImageMaskOperation<Dim>::executeOr(op1, op2, dst.get()); return dst; }
	template <uint Dim>	void maskOr(MaskImage<Dim>* op1, MaskImage<Dim>* op2, MaskImage<Dim>* dst) { ImageMaskOperation<Dim>::executeOr(op1->getImage().get(), op2->getImage().get(), dst->getImage().get()); }
	template <uint Dim>	typename MaskImage<Dim>::Pointer maskOr(MaskImage<Dim>* op1, MaskImage<Dim>* op2) { return MaskImage<Dim>::New(maskOr(op1->getImage().get(), op2->getImage().get())); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Computes the logical inverse of a mask image.
	///
	/// Every zero input pixel becomes 255, and every non-zero input pixel becomes 0.
	///
	/// Example:
	/// @code
	/// rg::maskNot(inputMask.get(), outputMask.get());   // output = !input
	/// auto background = rg::maskNot(foreground.get());  // returns a new MaskImage
	/// @endcode
	///
	/// @tparam	Dim	Dimension of the mask image.
	/// @param	input	The input mask. Non-zero pixels are true.
	/// @param	dst		The output mask. Inverted true pixels are written as 255.
	/// @return	A new mask image for overloads without dst.
	template <uint Dim>	void maskNot(Image<uchar, Dim>* input, Image<uchar, Dim>* dst) { ImageMaskOperation<Dim>::executeNot(input, dst); }
	template <uint Dim>	typename Image<uchar, Dim>::Pointer maskNot(Image<uchar, Dim>* input) { auto dst = input->copy(RgCopyNoPixels); ImageMaskOperation<Dim>::executeNot(input, dst.get()); return dst; }
	template <uint Dim>	void maskNot(MaskImage<Dim>* input, MaskImage<Dim>* dst) { ImageMaskOperation<Dim>::executeNot(input->getImage().get(), dst->getImage().get()); }
	template <uint Dim>	typename MaskImage<Dim>::Pointer maskNot(MaskImage<Dim>* input) { return MaskImage<Dim>::New(maskNot(input->getImage().get())); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Subtracts one mask from another.
	///
	/// This computes A & !B. The output pixel is 255 only when op1 is non-zero and op2 is zero.
	/// This is useful for removing an exclusion region from an existing mask.
	///
	/// Example:
	/// @code
	/// rg::maskSubtract(bodyMask.get(), metalMask.get(), cleanMask.get()); // clean = body & !metal
	/// auto clean = rg::maskSubtract(bodyMask.get(), metalMask.get());     // returns a new MaskImage
	/// @endcode
	///
	/// @tparam	Dim	Dimension of the mask image.
	/// @param	op1	The mask to keep. Non-zero pixels are true.
	/// @param	op2	The mask to remove. Non-zero pixels are excluded.
	/// @param	dst	The output mask. True pixels are written as 255.
	/// @return	A new mask image for overloads without dst.
	template <uint Dim>	void maskSubtract(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2, Image<uchar, Dim>* dst) { ImageMaskOperation<Dim>::executeSubtract(op1, op2, dst); }
	template <uint Dim>	typename Image<uchar, Dim>::Pointer maskSubtract(Image<uchar, Dim>* op1, Image<uchar, Dim>* op2) { auto dst = op1->copy(RgCopyNoPixels); ImageMaskOperation<Dim>::executeSubtract(op1, op2, dst.get()); return dst; }
	template <uint Dim>	void maskSubtract(MaskImage<Dim>* op1, MaskImage<Dim>* op2, MaskImage<Dim>* dst) { ImageMaskOperation<Dim>::executeSubtract(op1->getImage().get(), op2->getImage().get(), dst->getImage().get()); }
	template <uint Dim>	typename MaskImage<Dim>::Pointer maskSubtract(MaskImage<Dim>* op1, MaskImage<Dim>* op2) { return MaskImage<Dim>::New(maskSubtract(op1->getImage().get(), op2->getImage().get())); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationAdd(Image<T, Dim>* src, const T& val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(src, SaturationAddConstant<T>(val, min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationAdd(Image<T, Dim>* src, const T& val, MaskImage<Dim>* mask = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(src, SaturationAddConstant<T>(val, min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationAdd(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(op1, op2, SaturationAdd<T>(min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add  : return  op1 + op2
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationAdd(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(op1, op2, SaturationAdd<T>(min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add  : dst = src + val
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///		
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationAdd(Image<T, Dim>* src, const T& val, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		transform(src, SaturationAddConstant<T>(val, minVal, maxVal), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationAdd(Image<T, Dim>* src, const T& val, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr) {
		return transform(src, SaturationAddConstant<T>(val, minVal, maxVal), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationAdd(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		transform(op1, op2, SaturationAdd<T>(minVal, maxVal), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation add
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationAdd(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr) {
		return transform(op1, op2, SaturationAdd<T>(minVal, maxVal), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Subtraction
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void sub(Image<T, Dim>* src, const T& val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, SubConstant<T>(val), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Subs
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer sub(Image<T, Dim>* src, const T& val, MaskImage<Dim>* mask = nullptr) { return transform(src, SubConstant<T>(val), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Subs
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void sub(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, Sub<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Subs
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer sub(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, Sub<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationSub(Image<T, Dim>* src, float val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
	{
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(src, SaturationSubConstant<T>(val, min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationSub(Image<T, Dim>* src, float val, MaskImage<Dim>* mask = nullptr)
	{
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(src, SaturationSubConstant<T>(val, min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationSub(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(op1, op2, SaturationSub<T>(min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationSub(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(op1, op2, SaturationSub<T>(min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationSub(Image<T, Dim>* src, float val, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
	{
		transform(src, SaturationSubConstant<T>(val, minVal, maxVal), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationSub(Image<T, Dim>* src, float val, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr)
	{
		return transform(src, SaturationSubConstant<T>(val, minVal, maxVal), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationSub(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		transform(op1, op2, SaturationSub<T>(minVal, maxVal), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation sub
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationSub(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr) {
		return transform(op1, op2, SaturationSub<T>(minVal, maxVal), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	multiplication
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void mul(Image<T, Dim>* src, float val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, MulConstant<T>(val), dst, mask, stream); }

	template <typename T, uint Dim>
	void mul(
		Image<T, Dim>* src,
		const typename std::enable_if<!std::is_same<T, float>::value, T>::type& val,
		Image<T, Dim>* dst,
		MaskImage<Dim>* mask = nullptr,
		rg::Stream* stream = nullptr)
	{
		transform(src, MulConstantT<T>(val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	multiplication
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer mul(Image<T, Dim>* src, float val, MaskImage<Dim>* mask = nullptr) { return transform(src, MulConstant<T>(val), mask); }

	template <typename T, uint Dim>
	typename Image<T, Dim>::Pointer mul(
		Image<T, Dim>* src,
		const typename std::enable_if<!std::is_same<T, float>::value, T>::type& val,
		MaskImage<Dim>* mask = nullptr)
	{
		return transform(src, MulConstantT<T>(val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	multiplication
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void mul(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, Mul<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	multiplication
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer mul(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, Mul<T>(), mask); }




	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationMul(Image<T, Dim>* src, float val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)
	{ 
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(src, SaturationMulConstant<T>(val, min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	val 	The value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationMul(Image<T, Dim>* src, float val, MaskImage<Dim>* mask = nullptr)
	{ 
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(src, SaturationMulConstant<T>(val, min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void saturationMul(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		transform(op1, op2, SaturationMul<T>(min_val, max_val), dst, mask, stream);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationMul(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) {
		T min_val = (std::numeric_limits<T>::lowest)();
		T max_val = (std::numeric_limits<T>::max)();
		return transform(op1, op2, SaturationMul<T>(min_val, max_val), mask);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationMul(Image<T, Dim>* src, float val, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr)	{	transform(src, SaturationMulConstant<T>(val, minVal, maxVal), dst, mask, stream);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src   	If non-null, source for the.
	/// @param 		   	val   	The value.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationMul(Image<T, Dim>* src, float val, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr)	{		return transform(src, SaturationMulConstant<T>(val, minVal, maxVal), mask);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	dst   	If non-null, destination for the.
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void saturationMul(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {	transform(op1, op2, SaturationMul<T>(minVal, maxVal), dst, mask, stream);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Saturation multiplication
	/// 		If the result of an operation is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum. The name comes from how the value becomes "saturated" once it reaches the extreme values
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param        	op2   	The second operation.
	/// @param 		   	minVal	The minimum value.
	/// @param 		   	maxVal	The maximum value.
	/// @param        	mask  	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer saturationMul(Image<T, Dim>* op1, Image<T, Dim>* op2, const T& minVal, const T& maxVal, MaskImage<Dim>* mask = nullptr) {	return transform(op1, op2, SaturationMul<T>(minVal, maxVal), mask);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	division
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1				The first operation.
	/// @param        	op2				The second operation.
	/// @param 		   	replaceNanTo	The replace NaN to.
	/// @param        	dst				If non-null, destination for the.
	/// @param        	mask			(Optional) The mask.

	template <typename T, uint Dim>	void div(Image<T, Dim>* op1, Image<T, Dim>* op2, T replaceNanTo, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, Div<T>(replaceNanTo), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	division
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1				The first operation.
	/// @param        	op2				The second operation.
	/// @param 		   	replaceNanTo	The replace NaN to.
	/// @param        	mask			(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer div(Image<T, Dim>* op1, Image<T, Dim>* op2, T replaceNanTo, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, Div<T>(replaceNanTo), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Weighted Addition
	/// 		dst = (op1 * w1) + (op2 * w2)
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param 		   	w1  	The first w value.
	/// @param        	op2 	The second operation.
	/// @param 		   	w2  	The second w value.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void weightedAdd(Image<T, Dim>* op1, float w1, Image<T, Dim>* op2, float w2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, WeightedAdd<T>(w1, w2), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Weighted add
	/// 		return (op1 * w1) + (op2 * w2)
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param 		   	w1  	The first w value.
	/// @param        	op2 	The second operation.
	/// @param 		   	w2  	The second w value.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer weightedAdd(Image<T, Dim>* op1, float w1, Image<T, Dim>* op2, float w2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, WeightedAdd<T>(w1, w2), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	clamp
	/// 		If the pixel of image is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1	   	The first operation.
	/// @param 		   	min_val	The minimum value.
	/// @param 		   	max_val	The maximum value.
	/// @param        	dst	   	If non-null, destination for the.
	/// @param        	mask   	(Optional) The mask.

	template <typename T, uint Dim>	void clamp(Image<T, Dim>* op1, T min_val, T max_val, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, ClampConstantT<T>(min_val, max_val), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Clamps
	/// 		If the pixel of image is greater than the maximum, it is set ("clamped") to the maximum; if it is below the minimum, it is clamped to the minimum.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1	   	The first operation.
	/// @param 		   	min_val	The minimum value.
	/// @param 		   	max_val	The maximum value.
	/// @param        	mask   	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer clamp(Image<T, Dim>* op1, T min_val, T max_val, MaskImage<Dim>* mask = nullptr) { return transform(op1, ClampConstantT<T>(min_val, max_val), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	replace values
	///			Change the value of a pixel with a value of "from" to "to"
	///			
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input
	/// @param 		   	from  	from 
	/// @param 		   	to	  	to.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void replaceVal(Image<T, Dim>* input, const T& from, const T& to, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) {	rg::transform(input, Replace<T>(from, to), output, mask, stream);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace value
	/// 		Change the value of a pixel with a value of "from" to "to"
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input
	/// @param 		   	from 	from
	/// @param 		   	to   	to.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	replaceVal(rg::Image<T, Dim>* input, const T& from, const T& to, MaskImage<Dim>* mask = nullptr) {return rg::transform(input, Replace<T>(from, to), mask);	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace NaN to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input
	/// @param 		   	to	  	to.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void replaceNanTo(Image<T, Dim>* input, const T& to, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(input, ReplaceNanTo<T>(to), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace NaN to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input
	/// @param 		   	to   	to.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	replaceNanTo(rg::Image<T, Dim>* input, const T& to, MaskImage<Dim>* mask = nullptr) { return rg::transform(input, ReplaceNanTo<T>(to), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace inf to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input
	/// @param 		   	to	  	to.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void replaceInfTo(Image<T, Dim>* input, const T& to, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(input, ReplaceInfTo<T>(to), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace inf to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input
	/// @param 		   	to   	to.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	replaceInfTo(rg::Image<T, Dim>* input, const T& to, MaskImage<Dim>* mask = nullptr) { return rg::transform(input, ReplaceInfTo<T>(to), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace special (inf or nan) to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input
	/// @param 		   	to	  	to.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void replaceSpecialTo(Image<T, Dim>* input, const T& to, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(input, ReplaceSpecialTo<T>(to), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Replace special (inf or nan) to
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	The input
	/// @param 		   	to   	to.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	replaceSpecialTo(rg::Image<T, Dim>* input, const T& to, MaskImage<Dim>* mask = nullptr) { return rg::transform(input, ReplaceSpecialTo<T>(to), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	pixelwise min
	/// 		By comparing the pixel value of the image with the constant (op2) value given as a factor, the smaller value is set as the pixel value of the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param 		   	op2   	The second operation.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void pixelwise_min(Image<T, Dim>* op1, const T& op2, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(op1, MinConstantT<T>(op2), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise minimum
	/// 		By comparing the pixel value of the image with the constant (op2) value given as a factor, the smaller value is set as the pixel value of the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param 		   	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	pixelwise_min(rg::Image<T, Dim>* op1, const T& op2, MaskImage<Dim>* mask = nullptr) { return rg::transform(op1, MinConstantT<T>(op2), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise minimum
	/// 		Compare the pixels of the two images and set the minimum value to the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void pixelwise_min(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, Min<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise minimum
	/// 		Compare the pixels of the two images and set the minimum value to the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer pixelwise_min(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, Min<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	pixelwise max
	/// 		Compare the pixel value of the image with the constant (op2) value given as a factor, and set the larger value as the pixel value of the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1   	The first operation.
	/// @param 		   	op2   	The second operation.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void pixelwise_max(Image<T, Dim>* op1, const T& op2, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(op1, MaxConstantT<T>(op2), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise maximum
	/// 		Compare the pixel value of the image with the constant (op2) value given as a factor, and set the larger value as the pixel value of the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param 		   	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	pixelwise_max(rg::Image<T, Dim>* op1, const T& op2, MaskImage<Dim>* mask = nullptr) { return rg::transform(op1, MaxConstantT<T>(op2), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise maximum
	/// 		Compare the pixels of the two images and set the maximum value to the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void pixelwise_max(Image<T, Dim>* op1, Image<T, Dim>* op2, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(op1, op2, Max<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pixelwise maximum
	/// 		Compare the pixels of the two images and set the maximum value to the resulting image.
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	op1 	The first operation.
	/// @param        	op2 	The second operation.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer pixelwise_max(Image<T, Dim>* op1, Image<T, Dim>* op2, MaskImage<Dim>* mask = nullptr) { return transform(op1, op2, Max<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pows
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	base  	The base.
	/// @param 		   	power 	The power.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void pow(Image<T, Dim>* base, float power, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(base, rg::PowX<T>(power), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pows
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	base 	The base.
	/// @param 		   	power	The power.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	pow(rg::Image<T, Dim>* base, float power, MaskImage<Dim>* mask = nullptr) { return rg::transform(base, rg::PowX<T>(power), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pows
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param 		   	base  	The base.
	/// @param        	power 	The power.
	/// @param        	output	The output
	/// @param        	mask  	(Optional) The mask.

	template <typename T, uint Dim>	void pow(float base, Image<T, Dim>* power, Image<T, Dim>* output, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { rg::transform(power, rg::PowY<T>(base), output, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Pows
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param 		   	base 	The base.
	/// @param        	power	The power.
	/// @param        	mask 	(Optional) The mask.
	///
	/// @return	A rg::Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename rg::Image<T, Dim>::Pointer	pow(float base, rg::Image<T, Dim>* power, MaskImage<Dim>* mask = nullptr) { return rg::transform(power, rg::PowY<T>(base), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Exponential
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void exp(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Exp<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Exponential
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	exp(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr) { return transform(src, Exp<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Natural logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void log(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Log<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Natural logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	log(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr) { return transform(src, Log<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	binary logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void log2(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Log2<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	binary logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	log2(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr) { return transform(src, Log2<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	common logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void log10(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Log10<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	common logarithm
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	log10(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr) { return transform(src, Log10<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Sqrts
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void sqrt(Image<T, Dim>* src, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Sqrt<T>(), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Sqrts
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	sqrt(Image<T, Dim>* src, MaskImage<Dim>* mask = nullptr) { return transform(src, Sqrt<T>(), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void polynomial(Image<T, Dim>* src, float c2, float c1, float c0, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Polynomial2<T>(c0, c1, c2), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	polynomial(Image<T, Dim>* src, float c2, float c1, float c0, MaskImage<Dim>* mask = nullptr) { return transform(src, Polynomial2<T>(c0, c1, c2), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c3  	The third float.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void polynomial(Image<T, Dim>* src, float c3, float c2, float c1, float c0, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Polynomial3<T>(c0, c1, c2, c3), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c3  	The third float.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	polynomial(Image<T, Dim>* src, float c3, float c2, float c1, float c0, MaskImage<Dim>* mask = nullptr) { return transform(src, Polynomial3<T>(c0, c1, c2, c3), mask); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c4  	The fourth float.
	/// @param 		   	c3  	The third float.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	dst 	If non-null, destination for the.
	/// @param        	mask	(Optional) The mask.

	template <typename T, uint Dim>	void polynomial(Image<T, Dim>* src, float c4, float c3, float c2, float c1, float c0, Image<T, Dim>* dst, MaskImage<Dim>* mask = nullptr, rg::Stream* stream = nullptr) { transform(src, Polynomial4<T>(c0, c1, c2, c3, c4), dst, mask, stream); }

	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPFunction
	/// @brief	Polynomials
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image.
	/// @param        	src 	If non-null, source for the.
	/// @param 		   	c4  	The fourth float.
	/// @param 		   	c3  	The third float.
	/// @param 		   	c2  	The second float.
	/// @param 		   	c1  	The first float.
	/// @param 		   	c0  	The c 0.
	/// @param        	mask	(Optional) The mask.
	///
	/// @return	An Image&lt;T,Dim&gt; object pointer.

	template <typename T, uint Dim>	typename Image<T, Dim>::Pointer	polynomial(Image<T, Dim>* src, float c4, float c3, float c2, float c1, float c0, MaskImage<Dim>* mask = nullptr) { return transform(src, Polynomial4<T>(c0, c1, c2, c3, c4), mask); }




	template <typename T, uint Dim>	double sum(rg::Image<T, Dim>* img, rg::MaskImage<Dim>* mask = nullptr) { return rgReduceSum(img, MASK(mask)); }

	template <typename T, uint Dim>	double mean(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceMean<T, Dim>::execute(img, MASK(mask)); }

	template <typename T, uint Dim>	double stddev(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceStddev<T, Dim>::execute(img, MASK(mask)); }

	template <typename T, uint Dim>	double2 mean_stddev(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceMeanStddev<T, Dim>::execute(img, MASK(mask)); }

	template <typename T, uint Dim>	T minimum(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceMin<T, Dim>::execute(img, MASK(mask)); }

	template <typename T, uint Dim>	T maximum(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceMax<T, Dim>::execute(img, MASK(mask)); }

	template <typename T, uint Dim>	RgXY<T> minmax(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) {
		rg::RgXY<T> ret;
		rg::ReduceMinMax<T, Dim>::execute(img,&ret.x, &ret.y, MASK(mask));
		return ret;
	}

	template <typename T, uint Dim>	double norm(Image<T, Dim>* img, uint p = 2, MaskImage<Dim>* mask = nullptr) { return rgReduceNorm(img, p, MASK(mask)); }

	template <typename T, uint Dim>	double dot(Image<T, Dim>* img1, Image<T, Dim>* img2, MaskImage<Dim>* mask = nullptr) { return rg::ReduceDotProduct<T, Dim>::execute(img1, img2, MASK(mask)); }

	template <typename T, uint Dim>	double tv(Image<T, Dim>* img, MaskImage<Dim>* mask = nullptr) { return rg::ReduceTotalVariation<T, Dim>::execute(img, MASK(mask)); }
}
#endif
