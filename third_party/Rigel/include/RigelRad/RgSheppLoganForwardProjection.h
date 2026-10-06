#pragma once

namespace rg { namespace rad {
	class ThreeDGeometry;
	template <typename T> class RIGELRAD_API SheppLoganForwardProjection
	{
	public:
		static void execute(const rg::ImageInfo<3>* volumeInfo, ThreeDGeometry* geometry, rg::Image<T,2>* outputProjection);
	};
}}

RIGELRAD_API void rgSheppLoganForwardProjection(const rg::ImageInfo<3>* volumeInfo, rg::rad::ThreeDGeometry* geometry, RgImage2f* outputProjection);
RIGELRAD_API void rgSheppLoganForwardProjection(const rg::ImageInfo<3>* volumeInfo, rg::rad::ThreeDGeometry* geometry, RgImage2h* outputProjection);
