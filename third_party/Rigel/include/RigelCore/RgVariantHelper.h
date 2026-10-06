#pragma once
#include "RgImageBase.h"
#include "RgVariant.hpp"

namespace rg
{
	using ImageScalarTypeVariant = rg::Variant<uchar, short, ushort, int, uint, float>;
	using ImageColorTypeVariant = rg::Variant<rg::rgba, rg::rgba>;
	using ImagePixelTypeVariant = rg::Variant<uchar, short, ushort, int, uint, float, rg::rgba, rg::rgb>;
	using ImagePixelTypeVariant2 = rg::Variant<uchar, short, ushort, int, uint, float, rg::rgba, rg::rgb, RgComplex, RgHalf>;
	using ImagePointTypeVariant = rg::Variant<RgPoint1f, RgPoint2f, RgPoint3f>;
	using ImageVectorTypeVariant = rg::Variant<RgVec1f, RgVec2f, RgVec3f, RgVec4f>;
}

RIGELCORE_API rg::ImageScalarTypeVariant rgGetImageScalarTypeVariant(rg::ImageFormat format);

RIGELCORE_API rg::ImageColorTypeVariant rgGetImageColorTypeVariant(rg::ImageFormat format);

RIGELCORE_API rg::ImagePixelTypeVariant rgGetImagePixelTypeVariant(rg::ImageFormat format);

RIGELCORE_API rg::ImagePixelTypeVariant2 rgGetImagePixelTypeVariant2(rg::ImageFormat format);

RIGELCORE_API rg::ImagePointTypeVariant rgGetImagePointTypeVariant(rg::ImageFormat format);

RIGELCORE_API rg::ImageVectorTypeVariant rgGetImageVectorTypeVariant(rg::ImageFormat format);
