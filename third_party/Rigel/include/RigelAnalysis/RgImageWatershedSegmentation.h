#pragma once
#include "RgAnalysisDef.h"
#include "RigelCore/RgMaskImage.h"

namespace rg
{
	// Controls which priority extrema become the watershed (dam) lines.
	enum WatershedFloodMode
	{
		// Labels propagate from higher to lower priority; watershed lines form at
		// priority minima. Use for distance-map priorities (e.g. a distance
		// transform whose basins sit at the maxima). This is the default.
		WatershedFloodFromMaxima = 0,
		// Labels propagate from lower to higher priority; watershed lines form at
		// priority maxima (ridges). Matches the ITK/immersion convention: feed a
		// gradient-magnitude image directly and the line follows the object edge.
		WatershedFloodFromMinima = 1,
	};

	// TLabel is the marker/label integer type: unsigned char (up to 253 markers) or
	// unsigned short (up to 65533 markers). Two label values are reserved for the
	// internal watershed sentinels. priority stays float and mask stays unsigned char.
	template <typename TLabel, uint Dim>
	class RIGELANALYSIS_API ImageMarkerWatershedSegmentation
	{
	public:
		struct Param
		{
			// FourConnected: 2D 4-neighbor / 3D 6-neighbor.
			// EightConnected: 2D 8-neighbor / 3D 26-neighbor.
			PixelConnectivityType connectivity = EightConnected;
			// Direction of the flood / location of the watershed lines.
			WatershedFloodMode floodMode = WatershedFloodFromMaxima;
			// 0 selects the image pixel count as the internal iteration limit.
			uint maxIterations = 0;
		};

		// priorityImage propagates labels from larger/equal priority neighbors to smaller priority pixels.
		// mask marks the region to flood (0 = excluded background).
		// markerImage values 1..N are seed labels; 0 is non-marker.
		static void execute(
			Image<float, Dim>* priorityImage,
			MaskImage<Dim>* mask,
			Image<TLabel, Dim>* markerImage,
			Image<TLabel, Dim>* labelImage,
			const Param& param = Param());
	};

	template <uint Dim>
	class RIGELANALYSIS_API ImageDistanceWatershedSegmentation
	{
	public:
		struct Param
		{
			// FourConnected: 2D 4-neighbor / 3D 6-neighbor.
			// EightConnected: 2D 8-neighbor / 3D 26-neighbor.
			PixelConnectivityType connectivity = EightConnected;
			// Local maxima search radius. This is not a global minimum distance between markers.
			Size<uint, Dim> markerRadius = Size<uint, Dim>(1);
			float markerThreshold = 0.0f;
			// 0 selects the image pixel count as the internal iteration limit.
			uint maxIterations = 0;
			Vector<float, Dim> spacing = Vector<float, Dim>(1.0f);
		};

		static void execute(
			MaskImage<Dim>* mask,
			Image<unsigned char, Dim>* labelImage,
			const Param& param = Param());
	};
}

template <typename TLabel, uint Dim>
inline void rgImageMarkerWatershedSegmentation(
	rg::Image<float, Dim>* priorityImage,
	rg::MaskImage<Dim>* mask,
	rg::Image<TLabel, Dim>* markerImage,
	rg::Image<TLabel, Dim>* labelImage,
	const typename rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::Param& param = typename rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::Param())
{
	rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::execute(priorityImage, mask, markerImage, labelImage, param);
}

template <typename TLabel, uint Dim>
inline typename rg::Image<TLabel, Dim>::Pointer rgImageMarkerWatershedSegmentation(
	rg::Image<float, Dim>* priorityImage,
	rg::MaskImage<Dim>* mask,
	rg::Image<TLabel, Dim>* markerImage,
	const typename rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::Param& param = typename rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::Param())
{
	auto output = rg::Image<TLabel, Dim>::New(priorityImage->getMemType(), priorityImage->getImageInfo(), priorityImage->getDeviceID());
	rg::ImageMarkerWatershedSegmentation<TLabel, Dim>::execute(priorityImage, mask, markerImage, output.get(), param);
	return output;
}

template <uint Dim>
inline void rgImageDistanceWatershedSegmentation(
	rg::MaskImage<Dim>* mask,
	rg::Image<unsigned char, Dim>* labelImage,
	const typename rg::ImageDistanceWatershedSegmentation<Dim>::Param& param = typename rg::ImageDistanceWatershedSegmentation<Dim>::Param())
{
	rg::ImageDistanceWatershedSegmentation<Dim>::execute(mask, labelImage, param);
}

template <uint Dim>
inline typename rg::Image<unsigned char, Dim>::Pointer rgImageDistanceWatershedSegmentation(
	rg::MaskImage<Dim>* mask,
	const typename rg::ImageDistanceWatershedSegmentation<Dim>::Param& param = typename rg::ImageDistanceWatershedSegmentation<Dim>::Param())
{
	rg::Image<unsigned char, Dim>* maskImage = MASK(mask);
	auto output = rg::Image<unsigned char, Dim>::New(maskImage->getMemType(), maskImage->getImageInfo(), maskImage->getDeviceID());
	rg::ImageDistanceWatershedSegmentation<Dim>::execute(mask, output.get(), param);
	return output;
}
