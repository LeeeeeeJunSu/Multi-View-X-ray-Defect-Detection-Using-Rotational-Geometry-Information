#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Draws the FORBILD head phantom (voxelized).
		///
		/// Ported from LEAP (MIT). Objects use REPLACE (priority) combination: for each voxel, the last
		/// object in list order that contains it wins. Values are absolute linear attenuation coefficients
		/// (LEAP scales by 0.02, the LAC of water at ~60 keV). The phantom is defined in physical mm with a
		/// bounding box of 192 x 240 x 250 mm centered at the origin.
		template <typename T>
		class RIGELRAD_API DrawForbildPhantom
		{
		public:
			static void execute(rg::Image<T, 3>* volume);

			static void execute(rg::Image<T, 2>* slice);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw the FORBILD head phantom, centered in the given volume.
///
/// The phantom (192 x 240 x 250 mm) is placed at the center of the volume using the volume's own
/// spacing and size; the volume origin is adjusted so the phantom is centered. Any space beyond the
/// phantom bounding box is left as background (0), i.e. margin. If the volume is smaller than the
/// phantom the phantom is cropped to the volume.
///
/// @param	volume	The volume (spacing/size define resolution and margin).

RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage3f* volume);
RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage3h* volume);

RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage3fPtr volume);
RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage3hPtr volume);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Create a volume of the given voxel size that exactly spans the FORBILD head FOV
/// 		(192 x 240 x 250 mm) and draw the phantom into it (no margin).
///
/// @param	memType	Type of the memory.
/// @param	size   	The volume size in voxels (spacing = FOV / size).
/// @param	devID  	(Optional) Identifier for the device.

RIGELRAD_API RgImage3fPtr rgDrawForbildHeadPhantom(RgMemType memType, const RgSize3u size, int devID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Create the smallest volume (given the voxel spacing) that spans the FORBILD head FOV and
/// 		draw the phantom into it. Pass an isotropic spacing (e.g. rgVec3f(0.5f)) for cubic voxels.
///
/// @param	memType	Type of the memory.
/// @param	spacing	The voxel spacing in mm; the volume size is ceil(FOV / spacing) per axis.
/// @param	devID  	(Optional) Identifier for the device.

RIGELRAD_API RgImage3fPtr rgDrawForbildHeadPhantom(RgMemType memType, const RgVec3f& spacing, int devID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw the central (z = 0) axial slice of the FORBILD head phantom, centered in the slice.
///
/// @param	slice	The slice.

RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage2f* slice);
RIGELRAD_API void rgDrawForbildHeadPhantom(RgImage2fPtr slice);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Create a slice of the given size that spans the FORBILD head FOV (192 x 240 mm) and draw
/// 		the central slice into it.

RIGELRAD_API RgImage2fPtr rgDrawForbildHeadPhantom(RgMemType memType, const RgSize2u size, int devID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Create the smallest slice (given the pixel spacing) that spans the FORBILD head FOV and
/// 		draw the central slice into it.

RIGELRAD_API RgImage2fPtr rgDrawForbildHeadPhantom(RgMemType memType, const RgVec2f& spacing, int devID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw a FORBILD geometric phantom loaded from a converted data file (e.g. the thorax or
/// 		abdomen tables produced by convert_pha.py), centered in the given volume.
///
/// Values are absolute LAC (tissue density x 0.02); combination is REPLACE (priority). The phantom
/// is centered in the volume using the volume's spacing/size (margin auto), as for the head.
///
/// @param	volume  	The volume (spacing/size define resolution and margin).
/// @param	dataFile	Path to the FORBILD phantom data file.

RIGELRAD_API void rgDrawForbildPhantomFromFile(RgImage3f* volume, const wchar_t* dataFile);
RIGELRAD_API void rgDrawForbildPhantomFromFile(RgImage3h* volume, const wchar_t* dataFile);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Create the smallest volume (given the voxel spacing) that spans the loaded phantom's
/// 		bounding box and draw it. Pass an isotropic spacing for cubic voxels.
///
/// @param	memType 	Type of the memory.
/// @param	spacing 	The voxel spacing in mm.
/// @param	dataFile	Path to the FORBILD phantom data file.
/// @param	devID   	(Optional) Identifier for the device.

RIGELRAD_API RgImage3fPtr rgDrawForbildPhantomFromFile(RgMemType memType, const RgVec3f& spacing, const wchar_t* dataFile, int devID = 0);
