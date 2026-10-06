#ifndef __RIGEL_IMAGE_SHAPE_MASK__
#define __RIGEL_IMAGE_SHAPE_MASK__

#pragma once
#include <vector>
#include "RigelCore/RgEllipsoid.hpp"
#include "RigelCore/RgEllipse2D.hpp"
#include "RigelCore/RgMaskImage.h"
#include "RigelCore/RgRotatedBox.hpp"
#include "RigelCore/RgSphere.hpp"


namespace rg
{
	class PipelineGraphicDataObject;

	enum class ImageShapeMaskWriteMode
	{
		Overwrite,
		PreserveBackground
	};

	enum class ImageShapeMaskDomain
	{
		Physical,
		Image
	};

	template <typename T>
	struct ImageShapeMaskDefaultValue
	{
		static T foreground() { return T(1); }
		static T background() { return T(); }
	};

	template <>
	struct ImageShapeMaskDefaultValue<uchar>
	{
		static uchar foreground() { return uchar(255); }
		static uchar background() { return uchar(); }
	};

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageShapeMask
	{
	public:
		static void execute(
			rg::Image<T, 2>* output,
			const std::vector<RgBox2f>& boxes,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		static void execute(
			rg::Image<T, 2>* output,
			const std::vector<rg::RotatedBox>& boxes,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		static void execute(
			rg::Image<T, 2>* output,
			const std::vector<RgSphere2f>& circles,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		static void execute(
			rg::Image<T, 2>* output,
			const std::vector<rg::Ellipsoid<2>>& ellipses,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		static void execute(
			rg::Image<T, 2>* output,
			const std::vector<rg::Ellipse2D>& ellipses,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		/// @deprecated Use output-first overload.
		static void execute(
			const std::vector<RgBox2f>& boxes,
			rg::Image<T, 2>* output,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		/// @deprecated Use output-first overload.
		static void execute(
			const std::vector<rg::RotatedBox>& boxes,
			rg::Image<T, 2>* output,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		/// @deprecated Use output-first overload.
		static void execute(
			const std::vector<RgSphere2f>& circles,
			rg::Image<T, 2>* output,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		/// @deprecated Use output-first overload.
		static void execute(
			const std::vector<rg::Ellipsoid<2>>& ellipses,
			rg::Image<T, 2>* output,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);

		/// @deprecated Use output-first overload.
		static void execute(
			const std::vector<rg::Ellipse2D>& ellipses,
			rg::Image<T, 2>* output,
			T foreground = ImageShapeMaskDefaultValue<T>::foreground(),
			T background = ImageShapeMaskDefaultValue<T>::background(),
			ImageShapeMaskWriteMode writeMode = ImageShapeMaskWriteMode::Overwrite,
			ImageShapeMaskDomain domain = ImageShapeMaskDomain::Physical);
	};

	RIGELIMAGEPROCESSING_API RgMaskImage2Ptr createPipelineRegionMask(
		const rg::PipelineGraphicDataObject* graphics,
		const rg::ImageInfo<2>* imageInfo,
		RgMemType memType,
		int devID,
		ImageShapeMaskDomain domain = ImageShapeMaskDomain::Image);
}


template <typename T>
inline void rgImageShapeMask(
	rg::Image<T, 2>* output,
	const std::vector<RgBox2f>& boxes,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, boxes, foreground, background, writeMode, domain);
}


template <typename T>
inline void rgImageShapeMask(
	rg::Image<T, 2>* output,
	const std::vector<rg::RotatedBox>& boxes,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, boxes, foreground, background, writeMode, domain);
}


template <typename T>
inline void rgImageShapeMask(
	rg::Image<T, 2>* output,
	const std::vector<RgSphere2f>& circles,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, circles, foreground, background, writeMode, domain);
}


template <typename T>
inline void rgImageShapeMask(
	rg::Image<T, 2>* output,
	const std::vector<rg::Ellipsoid<2>>& ellipses,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, ellipses, foreground, background, writeMode, domain);
}


template <typename T>
inline void rgImageShapeMask(
	rg::Image<T, 2>* output,
	const std::vector<rg::Ellipse2D>& ellipses,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, ellipses, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use output-first overload.
inline void rgImageShapeMask(
	const std::vector<RgBox2f>& boxes,
	rg::Image<T, 2>* output,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, boxes, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use output-first overload.
inline void rgImageShapeMask(
	const std::vector<rg::RotatedBox>& boxes,
	rg::Image<T, 2>* output,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, boxes, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use output-first overload.
inline void rgImageShapeMask(
	const std::vector<RgSphere2f>& circles,
	rg::Image<T, 2>* output,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, circles, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use output-first overload.
inline void rgImageShapeMask(
	const std::vector<rg::Ellipsoid<2>>& ellipses,
	rg::Image<T, 2>* output,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, ellipses, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use output-first overload.
inline void rgImageShapeMask(
	const std::vector<rg::Ellipse2D>& ellipses,
	rg::Image<T, 2>* output,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	rg::ImageShapeMask<T>::execute(output, ellipses, foreground, background, writeMode, domain);
}


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const rg::ImageInfo<2>* imageInfo,
	const std::vector<RgBox2f>& boxes,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(memType, imageInfo, devID, false);
	rg::ImageShapeMask<T>::execute(output.get(), boxes, foreground, background, writeMode, domain);
	return output;
}


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const rg::ImageInfo<2>* imageInfo,
	const std::vector<rg::RotatedBox>& boxes,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(memType, imageInfo, devID, false);
	rg::ImageShapeMask<T>::execute(output.get(), boxes, foreground, background, writeMode, domain);
	return output;
}


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const rg::ImageInfo<2>* imageInfo,
	const std::vector<RgSphere2f>& circles,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(memType, imageInfo, devID, false);
	rg::ImageShapeMask<T>::execute(output.get(), circles, foreground, background, writeMode, domain);
	return output;
}


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const rg::ImageInfo<2>* imageInfo,
	const std::vector<rg::Ellipsoid<2>>& ellipses,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(memType, imageInfo, devID, false);
	rg::ImageShapeMask<T>::execute(output.get(), ellipses, foreground, background, writeMode, domain);
	return output;
}


template <typename T>
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const rg::ImageInfo<2>* imageInfo,
	const std::vector<rg::Ellipse2D>& ellipses,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	typename rg::Image<T, 2>::Pointer output = rg::Image<T, 2>::New(memType, imageInfo, devID, false);
	rg::ImageShapeMask<T>::execute(output.get(), ellipses, foreground, background, writeMode, domain);
	return output;
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use imageInfo-first overload.
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const std::vector<RgBox2f>& boxes,
	const rg::ImageInfo<2>* imageInfo,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	return rgImageShapeMask<T>(imageInfo, boxes, memType, devID, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use imageInfo-first overload.
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const std::vector<rg::RotatedBox>& boxes,
	const rg::ImageInfo<2>* imageInfo,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	return rgImageShapeMask<T>(imageInfo, boxes, memType, devID, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use imageInfo-first overload.
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const std::vector<RgSphere2f>& circles,
	const rg::ImageInfo<2>* imageInfo,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	return rgImageShapeMask<T>(imageInfo, circles, memType, devID, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use imageInfo-first overload.
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const std::vector<rg::Ellipsoid<2>>& ellipses,
	const rg::ImageInfo<2>* imageInfo,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	return rgImageShapeMask<T>(imageInfo, ellipses, memType, devID, foreground, background, writeMode, domain);
}


template <typename T>
/// @ingroup IPFunction
/// @deprecated Use imageInfo-first overload.
inline typename rg::Image<T, 2>::Pointer rgImageShapeMask(
	const std::vector<rg::Ellipse2D>& ellipses,
	const rg::ImageInfo<2>* imageInfo,
	RgMemType memType = RgMemHost,
	int devID = 0,
	T foreground = rg::ImageShapeMaskDefaultValue<T>::foreground(),
	T background = rg::ImageShapeMaskDefaultValue<T>::background(),
	rg::ImageShapeMaskWriteMode writeMode = rg::ImageShapeMaskWriteMode::Overwrite,
	rg::ImageShapeMaskDomain domain = rg::ImageShapeMaskDomain::Physical)
{
	return rgImageShapeMask<T>(imageInfo, ellipses, memType, devID, foreground, background, writeMode, domain);
}


#endif
