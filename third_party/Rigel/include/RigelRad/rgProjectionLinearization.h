#pragma once
#include "RigelCore/RgPolynomial.hpp"
#include "RgProjectionLinearizationFunction.h"





namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A ProjectionLinearization api.
		/// 		Linearize Projection with given function. 
		
		template <typename T>
		class RIGELRAD_API ProjectionLinearization
		{
		public:
			static void execute(Image<T, 2>* projection, const PolynomialFunction<float>& coefficient, Image<T, 2>* correctedProjection, rg::Stream* s = nullptr);
			static void execute(Image<T, 2>* projection, ProjectionLinearizationFunctionPtr function, Image<T, 2>* correctedProjection, rg::Stream* s = nullptr);
		};


	}
}





///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Linearize Projection with given function
///
/// @param      projection		   	The projection.
/// @param 		coefficient		   	The coefficient.
/// @param      correctedProjection	The corrected projection.
template <typename T>
void rgProjectionLinearization(rg::Image<T, 2>* projection, const rg::PolynomialFunction<float>& coefficient, rg::Image<T, 2>* correctedProjection, rg::Stream* s = nullptr)
{
	rg::rad::ProjectionLinearization<T>::execute(projection, coefficient, correctedProjection, s);
}


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Linearize Projection with given function
///
/// @param      projection 	The projection.
/// @param 		coefficient	The coefficient.
///
/// @return		The corrected projection.
template <typename T>
typename rg::Image<T, 2>::Pointer rgProjectionLinearization(rg::Image<T, 2>* projection, const rg::PolynomialFunction<float>& coefficient, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer correctedProjection = projection->copy(RgCopyNoPixels);
	rg::rad::ProjectionLinearization<T>::execute(projection, coefficient, correctedProjection.get(), s);
	return correctedProjection;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Linearize Projection with given function
///
/// @param        projection		   	The projection.
/// @param 		   	func			   	The function.
/// @param        correctedProjection	The corrected projection.
template <typename T>
void rgProjectionLinearization(rg::Image<T, 2>* projection, rg::rad::ProjectionLinearizationFunctionPtr func, rg::Image<T, 2>* correctedProjection, rg::Stream* s = nullptr)
{
	rg::rad::ProjectionLinearization<T>::execute(projection, func, correctedProjection, s);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Linearize Projection with given function
///
/// @param        projection	The projection.
/// @param 		   	func	  	The function.
///
/// @return		The corrected projection.
template <typename T>
typename rg::Image<T, 2>::Pointer rgProjectionLinearization(rg::Image<T, 2>* projection, rg::rad::ProjectionLinearizationFunctionPtr func, rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer correctedProjection = projection->copy(RgCopyNoPixels);
	rg::rad::ProjectionLinearization<T>::execute(projection, func, correctedProjection.get(), s);
	return correctedProjection;
}



inline void rgProjectionLinearization(RgImage2fPtr projection, const rg::PolynomialFunction<float>& coefficient, RgImage2fPtr correctedProjection, rg::Stream* s = nullptr) {rgProjectionLinearization(projection.get(), coefficient, correctedProjection.get(), s);}
inline RgImage2fPtr rgProjectionLinearization(RgImage2fPtr projection, const rg::PolynomialFunction<float>& coefficient, rg::Stream* s = nullptr){	return rgProjectionLinearization(projection.get(), coefficient, s);}
inline void rgProjectionLinearization(RgImage2fPtr projection, rg::rad::ProjectionLinearizationFunctionPtr func, RgImage2fPtr correctedProjection, rg::Stream* s = nullptr){	rgProjectionLinearization(projection.get(), func, correctedProjection.get(), s);}
inline RgImage2fPtr rgProjectionLinearization(RgImage2fPtr projection, rg::rad::ProjectionLinearizationFunctionPtr func, rg::Stream* s = nullptr){	return rgProjectionLinearization(projection.get(), func, s);}


inline void rgProjectionLinearization(RgImage2hPtr projection, const rg::PolynomialFunction<float>& coefficient, RgImage2hPtr correctedProjection, rg::Stream* s = nullptr) { rgProjectionLinearization(projection.get(), coefficient, correctedProjection.get(), s); }
inline RgImage2hPtr rgProjectionLinearization(RgImage2hPtr projection, const rg::PolynomialFunction<float>& coefficient, rg::Stream* s = nullptr) { return rgProjectionLinearization(projection.get(), coefficient, s); }
inline void rgProjectionLinearization(RgImage2hPtr projection, rg::rad::ProjectionLinearizationFunctionPtr func, RgImage2hPtr correctedProjection, rg::Stream* s = nullptr) { rgProjectionLinearization(projection.get(), func, correctedProjection.get(), s); }
inline RgImage2hPtr rgProjectionLinearization(RgImage2hPtr projection, rg::rad::ProjectionLinearizationFunctionPtr func, rg::Stream* s = nullptr) { return rgProjectionLinearization(projection.get(), func, s); }