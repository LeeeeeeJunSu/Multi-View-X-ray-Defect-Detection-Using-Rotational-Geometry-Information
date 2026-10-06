#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A ExtractSinogram api.
		///
		/// @tparam	T	Generic type parameter.

		template <typename T>
		class RIGELRAD_API ExtractSinogram
		{
		public:
			static void execute(rg::Image<T, 3>* projection_stack, uint idx, rg::Image<T, 2>* sinogram);
		};
	}
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Extracts the sinogram
///
/// @tparam		T	Generic type parameter.
/// @param      projection_stack	 stack of projections.
/// @param 		idx					Zero-based index of the.
/// @param      sinogram			The sinogram.

template <typename T>
void rgExtractSinogram(rg::Image<T, 3>* projection_stack, uint idx, rg::Image<T, 2>* sinogram)
{
	rg::rad::ExtractSinogram<T>::execute(projection_stack, idx, sinogram);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Extracts the sinogram
///
/// @tparam		T					Generic type parameter.
/// @param      projection_stack	 stack of projections.
/// @param 		idx					Zero-based index of the.
///
/// @return	The extracted sinogram.

template <typename T>
typename rg::Image<T, 2>::Pointer rgExtractSinogram(rg::Image<T, 3>* projection_stack, uint idx)
{	
	typename rg::Image<T, 2>::Pointer sinogram = rg::Image<T,2>::New(projection_stack->MemType, rgSize2u(projection_stack->Size[0], projection_stack->Size[2]), projection_stack->DeviceID);
	rgExtractSinogram(projection_stack, idx, sinogram.get());
	return sinogram;
}