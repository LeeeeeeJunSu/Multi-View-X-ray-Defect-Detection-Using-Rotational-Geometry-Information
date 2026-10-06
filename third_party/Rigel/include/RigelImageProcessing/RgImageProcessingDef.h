///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageProcessingDef.h

#ifndef __RG_IMAGE_PROCESSING_DEF__
#define __RG_IMAGE_PROCESSING_DEF__



/// @ingroup IPEnum
/// @brief RgConvolveBorderConstant
enum RgConvolveBorderConstant	
{
	RgBorderConstant,		///<	iiiiii|abcdefgh|iiiiiii 
	RgBorderReplicate,		///<	aaaaaa|abcdefgh|hhhhhhh
	RgBorderWrap,			///<	cdefgh|abcdefgh|abcdefg
	RgBorderReflect,		///<	fedcba|abcdefgh|hgfedcb
};
using RgBorderPaddingMode = RgConvolveBorderConstant;


/// @ingroup IPEnum
/// @brief Numerical Differentiation Method
/// @image html "ip_DiscreteDifferenceMethod.png"
/// @image latex "ip_DiscreteDifferenceMethod.png" width=0.5\textwidth
enum RgFiniteDifferenceMethod
{
	ForwardDifference,	///< Forward Difference
	BackwardDifference,	///< Backward Difference
	CenteredDifference,	///< Centered Difference
	AdjointOfForwardDifference,	///< Divergence-only boundary: exact -adjoint of the forward-difference gradient (satisfies &lt;grad x, y&gt; = -&lt;x, div y&gt;). Do NOT use with gradient filters — rgImageGradient rejects it with InvalidArgument.
};


/// @ingroup IPEnum
/// @brief Point Sampling Method (interpolation)
enum class RgPointSamplingMethod
{
	Point,	///< No interpolated sampling
	Linear,	///< Linear interpolated sampling
};

namespace rg
{
	/// --------------------------------------
	/// @ingroup IPEnum
	/// @brief InterpolationMethod
	enum class InterpolationMethod {
		NearestNeighbor,	///< Nearest-Neighbor interpolation
		Linear				///< Linear interpolation
	};
}

#endif
