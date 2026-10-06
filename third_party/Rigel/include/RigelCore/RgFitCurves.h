///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgFitCurves.h


#ifndef __RIGEL_CORE_CURVE_FITTING_HEADER__
#define __RIGEL_CORE_CURVE_FITTING_HEADER__
#pragma once




#include "RgLine.hpp"
#include "RgRotatedBox.hpp"
#include "RgPolynomial.hpp"
#include "RgSinusoid.hpp"


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit line
///
/// @param	pts	The points.
///
/// @return	A RgLine2f.
RIGELCORE_API RgLine2f rgFitLine(const std::vector<RgPoint2f>& pts);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit ellipse
///
/// @param	pts	The points.
///
/// @return	A rg::RotatedBox.

RIGELCORE_API rg::RotatedBox rgFitEllipse(const std::vector<RgPoint2f>& pts);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit circle
///
/// @param	pts	The points.
/// 
/// @return	A RgSphere2f.
RIGELCORE_API RgSphere2f rgFitCircle(const std::vector<RgPoint2f>& pts);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit Polynomial
///
/// @param	pts	The points.
///
/// @return	A rg::Polynomial functions.

RIGELCORE_API rg::PolynomialFunction<float> rgFitPolynomial(const std::vector<rg::Point<float, 2>>& pts, uint degree, bool passesThroughOrigin = false);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit Polynomial
///
/// @param	pts	The points.
///
/// @return	A rg::Polynomial functions.

RIGELCORE_API rg::PolynomialFunction<double> rgFitPolynomial(const std::vector<rg::Point<double, 2>>& pts, uint degree, bool passesThroughOrigin = false);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit Polynomial with Ceres Solver
/// 
/// @param	pts					The points.
/// @param	degree				The coefficient degree.
/// @param	passesThroughOrigin	(Optional) true to passes through origin.
/// @param	stdout_progress		(Optional) true to stdout progress.
/// 
/// @return	A rg::Polynomial functions.

RIGELCORE_API rg::PolynomialFunction<float> rgFitPolynomial2(const std::vector<rg::Point<float, 2>>& pts, uint degree, bool passesThroughOrigin = false, bool stdout_progress = false);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit Polynomial with Ceres Solver
/// 
/// @param	pts					The points.
/// @param	degree				The coefficient degree.
/// @param	passesThroughOrigin	(Optional) true to passes through origin.
/// @param	stdout_progress		(Optional) true to stdout progress.
/// 
/// @return	A rg::Polynomial functions.

RIGELCORE_API rg::PolynomialFunction<double> rgFitPolynomial2(const std::vector<rg::Point<double, 2>>& pts, uint degree, bool passesThroughOrigin = false, bool stdout_progress = false);





///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Fit Sinusoid
/// @param	pts	The points.
/// 
/// @return	A rg::Sinusoid structure.

RIGELCORE_API rg::Sinusoid rgFitSinusoid(const std::vector<rg::Point<float, 2>>& pts, bool stdout_progress = false);
RIGELCORE_API rg::Sinusoid rgFitSinusoid(const std::vector<rg::Point<double, 2>>& pts, bool stdout_progress = false);

#endif
