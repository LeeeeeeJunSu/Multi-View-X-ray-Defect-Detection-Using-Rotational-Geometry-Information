///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageVectorOperation.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the vector image (1D to 1D)
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input	The input.
	/// @param          c1   	The image for first channel

	template <uint Dim>
	RIGELCORE_API void add(Image<RgVec2f, Dim>* src1, Image<RgVec2f, Dim>* src2, Image<RgVec2f, Dim>* dst);


	template <uint Dim>
	RIGELCORE_API void sub(Image<RgVec2f, Dim>* src1, Image<RgVec2f, Dim>* src2, Image<RgVec2f, Dim>* dst);



	template <uint Dim>
	RIGELCORE_API void add(Image<RgVec3f, Dim>* src1, Image<RgVec3f, Dim>* src2, Image<RgVec3f, Dim>* dst);


	template <uint Dim>
	RIGELCORE_API void sub(Image<RgVec3f, Dim>* src1, Image<RgVec3f, Dim>* src2, Image<RgVec3f, Dim>* dst);






	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the vector image (1D to 1D)
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input	The input.
	/// @param          c1   	The image for first channel

	template <uint Dim>
	RIGELCORE_API void split(Image<RgVec1f, Dim>* input, Image<float, Dim>* c1);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the vector image (2D to 1D)
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input	The input.
	/// @param          c1   	The image for first channel
	/// @param          c2   	The image for second channel

	template <uint Dim>
	RIGELCORE_API void split(Image<RgVec2f, Dim>* input, Image<float, Dim>* c1, Image<float, Dim>* c2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the vector image (3D to 1D)
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input	The input.
	/// @param          c1   	The image for first channel
	/// @param          c2   	The image for second channel
	/// @param          c3   	The image for third channe

	template <uint Dim>
	RIGELCORE_API void split(Image<RgVec3f, Dim>* input, Image<float, Dim>* c1, Image<float, Dim>* c2, Image<float, Dim>* c3);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits the vector image (4D to 1D)
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input	The input.
	/// @param          c1   	The image for first channel
	/// @param          c2   	The image for second channel
	/// @param          c3   	The image for third channel
	/// @param          c4   	The image for fourth channel

	template <uint Dim>
	RIGELCORE_API void split(Image<RgVec4f, Dim>* input, Image<float, Dim>* c1, Image<float, Dim>* c2, Image<float, Dim>* c3, Image<float, Dim>* c4);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges multiple images to one vector image
	///
	/// @tparam	Dim	Dimension of image
	/// @param          c1	  	The image for first channel
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void merge(Image<float, Dim>* c1, Image<RgVec1f, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges multiple images to one vector image
	///
	/// @tparam	Dim	Dimension of image
	/// @param          c1	  	The image for first channel
	/// @param          c2	  	The image for second channel
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void merge(Image<float, Dim>* c1, Image<float, Dim>* c2, Image<RgVec2f, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges multiple images to one vector image
	///
	/// @tparam	Dim	Dimension of image
	/// @param          c1	  	The image for first channel
	/// @param          c2	  	The image for second channel
	/// @param          c3	  	The image for third channel
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void merge(Image<float, Dim>* c1, Image<float, Dim>* c2, Image<float, Dim>* c3, Image<RgVec3f, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Merges multiple images to one vector image
	///
	/// @tparam	Dim	Dimension of image
	/// @param          c1	  	The image for first channel
	/// @param          c2	  	The image for second channel
	/// @param          c3	  	The image for third channel
	/// @param          c4	  	The image for fourth channel
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void merge(Image<float, Dim>* c1, Image<float, Dim>* c2, Image<float, Dim>* c3, Image<float, Dim>* c4, Image<RgVec4f, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector image
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @tparam	Dim	Dimension of image
	/// @param          input 	The input.
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void magnitude(Image<Vector<float, Dim>, Dim>* input, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector images
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @param          dx	  	The dx.
	/// @param          dy	  	The dy.
	/// @param          output	The output.

	RIGELCORE_API void magnitude(Image<float, 2>* dx, Image<float, 2>* dy, Image<float, 2>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector images
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @param          dx	  	The dx.
	/// @param          dy	  	The dy.
	/// @param          dz	  	The dz.
	/// @param          output	The output.

	RIGELCORE_API void magnitude(Image<float, 3>* dx, Image<float, 3>* dy, Image<float, 3>* dz, Image<float, 3>* output);


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector images
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @tparam		Dim		Dimension of image
	/// @param      input	The input.
	///
	/// @return	A RgImage2fPtr.

	template <uint Dim>
	inline RgImage2fPtr magnitude(Image<Vector<float, Dim>, Dim>* input)
	{
		RgImage2fPtr output = RgImage2f::New(input->MemType, input->Size, input->DeviceID);
		magnitude(input, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector images
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @param          dx	The dx.
	/// @param          dy	The dy.
	///
	/// @return	A RgImage2fPtr.

	inline RgImage2fPtr magnitude(Image<float, 2>* dx, Image<float, 2>* dy)
	{
		RgImage2fPtr output = dx->copy(RgCopyNoPixels);
		magnitude(dx, dy, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get magnitude of vector images
	/// 		For every pixel, each magnitude is calculated and stored in the output image
	///
	/// @param          dx	The dx.
	/// @param          dy	The dy.
	/// @param          dz	The dz.
	///
	/// @return	A RgImage3fPtr.

	inline RgImage3fPtr magnitude(Image<float, 3>* dx, Image<float, 3>* dy, Image<float, 3>* dz)
	{
		RgImage3fPtr output = dx->copy(RgCopyNoPixels);
		magnitude(dx, dy, dz, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Calculate the phase of the vector image.
	///
	/// @param          input		 	The input.
	/// @param 		   	angleInDegree	True to angle in degree.
	/// @param          output		 	The output.

	RIGELCORE_API void phase(Image<RgVec2f, 2>* input, bool angleInDegree, Image<float, 2>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Calculate the phase of the vector image.
	///
	/// @param          dx			 	The dx.
	/// @param          dy			 	The dy.
	/// @param 		   	angleInDegree	True to angle in degree.
	/// @param          output		 	The output.

	RIGELCORE_API void phase(Image<float, 2>* dx, Image<float, 2>* dy, bool angleInDegree, Image<float, 2>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Calculate the phase of the vector image.
	///
	/// @param          input		 	The input.
	/// @param 		   	angleInDegree	True to angle in degree.
	///
	/// @return	A RgImage2fPtr.

	inline RgImage2fPtr phase(Image<RgVec2f, 2>* input, bool angleInDegree)
	{
		RgImage2fPtr output = RgImage2f::New(input->MemType, input->Size, input->DeviceID);
		phase(input, angleInDegree, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Calculate the phase of the vector image.
	///
	/// @param          dx			 	The dx.
	/// @param          dy			 	The dy.
	/// @param 		   	angleInDegree	True to angle in degree.
	///
	/// @return	A RgImage2fPtr.

	inline RgImage2fPtr phase(Image<float, 2>* dx, Image<float, 2>* dy, bool angleInDegree)
	{
		RgImage2fPtr output = dx->copy(RgCopyNoPixels);
		phase(dx, dy, angleInDegree, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Compute the p-norm of the vector.
	/// @image html "ip_p-norm.png"
	/// @image latex "ip_p-norm.png" width=0.3\textwidth
	/// 	   
	/// @tparam	Dim	Dimension of image
	/// @param          dx	  	The dx.
	/// @param          dy	  	The dy.
	/// @param 		   	order 	The order.
	/// @param          output	The output.
	

	template <uint Dim>
	RIGELCORE_API void norm(Image<float, Dim>* dx, Image<float, Dim>* dy, uint order, Image<float, Dim>* output);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Compute the p-norm of the vector.
	/// @image html "ip_p-norm.png"
	/// @image latex "ip_p-norm.png" width=0.3\textwidth
	///
	/// @tparam	Dim	Dimension of image
	/// @param          dx	  	The dx.
	/// @param          dy	  	The dy.
	/// @param          dz	  	The dz.
	/// @param 		   	order 	The order.
	/// @param          output	The output.

	template <uint Dim>
	RIGELCORE_API void norm(Image<float, Dim>* dx, Image<float, Dim>* dy, Image<float, Dim>* dz, uint order, Image<float, Dim>* output);



	

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Compute the p-norm of the vector.
	/// @image html "ip_p-norm.png"
	/// @image latex "ip_p-norm.png" width=0.3\textwidth
	///
	/// @tparam	Dim	Dimension of image
	/// @param          dx   	The dx.
	/// @param          dy   	The dy.
	/// @param 		   	order	The order.
	///
	/// @return	An rg::Image&lt;float,Dim&gt; object pointer.
	template <uint Dim>
	inline typename Image<float, Dim>::Pointer norm(Image<float, Dim>* dx, Image<float, Dim>* dy, uint order)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(dx->MemType, dx->Size, dx->DeviceID);
		norm(dx, dy, order, output.get());
		return output;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Compute the p-norm of the vector.
	/// @image html "ip_p-norm.png"
	/// @image latex "ip_p-norm.png" width=0.3\textwidth
	///  		
	/// @tparam	Dim	Dimension of image
	/// @param          dx   	The dx.
	/// @param          dy   	The dy.
	/// @param          dz   	The dz.
	/// @param 		   	order	The order.
	///
	/// @return	An Image&lt;float,Dim&gt; object pointer.

	template <uint Dim>
	inline typename Image<float, Dim>::Pointer norm(Image<float, Dim>* dx, Image<float, Dim>* dy, Image<float, Dim>* dz, uint order)
	{
		typename Image<float, Dim>::Pointer output = Image<float, Dim>::New(dx->MemType, dx->Size, dx->DeviceID);
		norm(dx, dy, dz, order, output.get());
		return output;
	}
}




