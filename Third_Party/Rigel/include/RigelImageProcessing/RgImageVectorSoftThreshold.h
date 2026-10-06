///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageVectorSoftThreshold.h

#pragma once


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	Voxel-wise vector soft-threshold (group/block shrinkage) of a vector image.
	///
	/// 		out(v) = max(||in(v)||_2 - kappa, 0) * in(v)/||in(v)||_2, and out(v)=0 when ||in(v)||=0.
	/// 		This is the proximal operator of kappa*||.||_2 applied per voxel, used by the isotropic
	/// 		TV splitting step of ADMM-TV reconstruction.
	///
	/// @tparam	Dim	Dimension of the image (and of the per-voxel vector), 2 or 3.

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageVectorSoftThreshold
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Applies the voxel-wise vector soft-threshold.
		///
		/// @param         	input 	The input vector image.
		/// @param 		   	kappa 	The threshold (kappa >= 0).
		/// @param         	output	The output vector image (may alias input).

		static void execute(Image<Vector<float, Dim>, Dim>* input, float kappa, Image<Vector<float, Dim>, Dim>* output);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies the voxel-wise vector soft-threshold in place into @p output.
///
/// @tparam	Dim	Dimension of the image (and of the per-voxel vector), 2 or 3.
/// @param         	input 	The input vector image.
/// @param 		   	kappa 	The threshold (kappa >= 0).
/// @param         	output	The output vector image (may alias input).

template <uint Dim>
void rgImageVectorSoftThreshold(rg::Image<rg::Vector<float, Dim>, Dim>* input, float kappa, rg::Image<rg::Vector<float, Dim>, Dim>* output)
{
	rg::ImageVectorSoftThreshold<Dim>::execute(input, kappa, output);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	Applies the voxel-wise vector soft-threshold and returns a new image.
///
/// @tparam	Dim	Dimension of the image (and of the per-voxel vector), 2 or 3.
/// @param         	input 	The input vector image.
/// @param 		   	kappa 	The threshold (kappa >= 0).
///
/// @return	A rg::Image&lt;rg::Vector&lt;float,Dim&gt;,Dim&gt; object pointer of the thresholded image.

template <uint Dim>
typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer rgImageVectorSoftThreshold(rg::Image<rg::Vector<float, Dim>, Dim>* input, float kappa)
{
	typename rg::Image<rg::Vector<float, Dim>, Dim>::Pointer output = input->copy(RgCopyNoPixels);
	rg::ImageVectorSoftThreshold<Dim>::execute(input, kappa, output.get());
	return output;
}
