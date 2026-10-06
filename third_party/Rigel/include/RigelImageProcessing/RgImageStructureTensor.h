///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageStructureTensor.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	3D structure tensor. 각 voxel 에서 gradient 외적 ∇f∇fᵀ 의 6개 유니크 성분을
	///			두 개의 Vector<float,3> 이미지로 출력한다.
	///			diag    = [gx², gy², gz²],  offDiag = [gxgy, gxgz, gygz].
	///			gradient 는 central difference(경계는 클램프). 관측성/corner 의 patch 누적 입력용.
	///
	/// @tparam	T	Input scalar pixel type.

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageStructureTensor
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	각 voxel 의 structure tensor 6성분을 diag/offDiag 두 Vec3 이미지로 계산한다.
		///
		/// @param	input	The input 3D scalar image.
		/// @param	diag	Output [gx², gy², gz²] (Vector<float,3>).
		/// @param	offDiag	Output [gxgy, gxgz, gygz] (Vector<float,3>).

		static void execute(Image<T, 3>* input, Image<Vector<float, 3>, 3>* diag, Image<Vector<float, 3>, 3>* offDiag);
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup IPFunction
/// @brief	3D structure tensor. diag=[gx²,gy²,gz²], offDiag=[gxgy,gxgz,gygz].
/// @tparam	T	Input scalar pixel type.

template <typename T>
void rgImageStructureTensor(rg::Image<T, 3>* input, rg::Image<rg::Vector<float, 3>, 3>* diag, rg::Image<rg::Vector<float, 3>, 3>* offDiag)
{
	rg::ImageStructureTensor<T>::execute(input, diag, offDiag);
}
