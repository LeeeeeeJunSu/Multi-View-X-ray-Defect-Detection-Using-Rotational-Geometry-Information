///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageComplexOperation.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	real part of complex image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void real(Image<RgComplex, Dim>* input, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Imaginary part of complex image
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void imag(Image<RgComplex, Dim>* input, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Absolute value or Complex magnitude
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void abs(Image<RgComplex, Dim>* input, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	phase angle
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void angle(Image<RgComplex, Dim>* input, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Store the complex conjugate of the input complex number in output .
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void conj(Image<RgComplex, Dim>* input, Image<RgComplex, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	complex - real multiplication
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param        	input2	The second input.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void mul(Image<RgComplex, Dim>* input, Image<float, Dim>* input2, Image<RgComplex, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	complex - complex multiplication
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input	  	The input.
	/// @param        	input2	  	The second input.
	/// @param 		   	conjInput2	True to conj input 2.
	/// @param        	output	  	The output.

	template <uint Dim>
	RIGELCORE_API void mul(Image<RgComplex, Dim>* input, Image<RgComplex, Dim>* input2, bool conjInput2, Image<RgComplex, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Unit-magnitude normalization of a complex image: output = input / (|input| + eps).
	/// 		The phase (argument) of each element is preserved while the magnitude is scaled to
	/// 		approximately 1. This is the whitening step of phase correlation. The eps term keeps
	/// 		near-zero elements finite; it is an absolute threshold on the magnitude scale.
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input 	The input.
	/// @param 		   	eps   	The magnitude stabilizer added to the denominator. Must not be negative.
	/// @param        	output	The output.

	template <uint Dim>
	RIGELCORE_API void normalize(Image<RgComplex, Dim>* input, float eps, Image<RgComplex, Dim>* output);




	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Reals the given input
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of rg::Image&lt;float,Dim&gt;.

	template <uint Dim>
	typename Image<float, Dim>::Pointer real(Image<RgComplex, Dim>* input)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		real(input, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Imags the given input
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of rg::Image&lt;float,Dim&gt;.
	template <uint Dim>
	typename rg::Image<float, Dim>::Pointer imag(Image<RgComplex, Dim>* input)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		imag(input, output.get());
		return output;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Abs the given input
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of rg::Image&lt;float,Dim&gt;
	template <uint Dim>
	typename rg::Image<float, Dim>::Pointer abs(Image<RgComplex, Dim>* input)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		abs(input, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Angles the given input
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of rg::Image&lt;float,Dim&gt;
	template <uint Dim>
	typename rg::Image<float, Dim>::Pointer angle(Image<RgComplex, Dim>* input)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(input->getMemType(), input->getSize(), input->getDeviceID());
		angle(input, output.get());
		return output;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Conjugate the given input
	///
	/// @param        	input	The input.
	///
	/// @return	A pointer of rg::Image&lt;complex,Dim&gt;
	template <uint Dim>
	typename rg::Image<RgComplex, Dim>::Pointer conj(Image<RgComplex, Dim>* input)
	{
		typename Image<RgComplex, Dim>::Pointer output = input->copy(RgCopyNoPixels);
		conj(input, output.get());
		return output;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	complex and scalar image Multiplication
	///
	/// @param        	input1	The first input.
	/// @param        	input2	The second input.
	///
	/// @return	A pointer of rg::Image&lt;complex,Dim&gt;
	template <uint Dim>
	typename rg::Image<RgComplex, Dim>::Pointer mul(Image<RgComplex, Dim>* input1, Image<float, Dim>* input2)
	{
		typename Image<RgComplex, Dim>::Pointer output = input1->copy(RgCopyNoPixels);
		mul(input1, input2, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	complex and complex image Multiplication
	///
	/// @tparam	Dim	Dimension of image.
	/// @param        	input1	  	The first input.
	/// @param        	input2	  	The second input.
	/// @param 		   	conjInput2	True to conj input 2.
	///
	/// @return	A pointer of rg::Image&lt;complex,Dim&gt;

	template <uint Dim>
	typename rg::Image<RgComplex, Dim>::Pointer mul(Image<RgComplex, Dim>* input1, Image<RgComplex, Dim>* input2, bool conjInput2)
	{
		typename Image<RgComplex, Dim>::Pointer output = input1->copy(RgCopyNoPixels);
		mul(input1, input2, conjInput2, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Unit-magnitude normalization of a complex image: output = input / (|input| + eps).
	///
	/// @param        	input	The input.
	/// @param 		   	eps  	The magnitude stabilizer added to the denominator.
	///
	/// @return	A pointer of rg::Image&lt;complex,Dim&gt;.

	template <uint Dim>
	typename rg::Image<RgComplex, Dim>::Pointer normalize(Image<RgComplex, Dim>* input, float eps)
	{
		typename Image<RgComplex, Dim>::Pointer output = input->copy(RgCopyNoPixels);
		normalize(input, eps, output.get());
		return output;
	}
}
