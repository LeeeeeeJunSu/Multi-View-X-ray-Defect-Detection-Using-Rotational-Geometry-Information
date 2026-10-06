#pragma once

namespace rg { namespace rad {
	class ThreeDGeometry;

	///---------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	Analytic (ray-traced) forward projection of the FORBILD head phantom.
	///
	/// The phantom is defined in physical mm at the world origin, so the projection geometry must use
	/// the origin as isocenter. Priority (REPLACE) combination is used, matching the voxel phantom.
	/// The output image's image index selects the projection.
	template <typename T> class RIGELRAD_API ForbildHeadForwardProjection
	{
	public:
		static void execute(ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection);
	};
}}

RIGELRAD_API void rgForbildHeadForwardProjection(rg::rad::ThreeDGeometry* geometry, RgImage2f* outputProjection);
RIGELRAD_API void rgForbildHeadForwardProjection(rg::rad::ThreeDGeometry* geometry, RgImage2h* outputProjection);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Analytic forward projection of a FORBILD phantom loaded from a data file (thorax/abdomen).
///
/// Host and GPU: although the phantom has many objects, a single ray intersects only a few (~23 max
/// for the abdomen), which fits the GPU per-ray limit. Priority (REPLACE) combination, phantom
/// centered at the world origin (isocenter).
///
/// @param	geometry  	Projection geometry (isocenter = origin).
/// @param	projection	Output projection (host or GPU); its image index selects the view.
/// @param	dataFile  	Path to the FORBILD phantom data file.

RIGELRAD_API void rgForbildForwardProjectionFromFile(rg::rad::ThreeDGeometry* geometry, RgImage2f* projection, const wchar_t* dataFile);
