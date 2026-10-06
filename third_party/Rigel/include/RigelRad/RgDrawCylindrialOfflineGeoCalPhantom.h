#pragma once


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A draw cylindrial offline geometry calibration phantom parameter.
		struct DrawCylindrialOfflineGeoCalPhantomParam
		{
			GeometryTypeConstants gtype;
			RgMemType memType;
			ImageInfo<3>::Pointer volInfo;
			OfflineGeoCalibrationPhantomPtr phantom;
			float beadAttenuationCoefficient;
			float beadRadius;
			float cylAttenuationCoefficient;
			float cylOuterRadius;
			float cylHeight;
			float cylWallThickness;
			RgMatrix4x4f transform;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A DrawCylindrialOfflineGeoCalPhantom api.
		class RIGELRAD_API DrawCylindrialOfflineGeoCalPhantom
		{
		public:
			static RgImage3fPtr execute(const DrawCylindrialOfflineGeoCalPhantomParam& param);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw cylindrial offline geometry calibration phantom
///
/// @param	param	The parameter.
///
/// @return	A RgImage3fPtr.

RIGELRAD_API RgImage3fPtr rgDrawCylindrialOfflineGeoCalPhantom(const rg::rad::DrawCylindrialOfflineGeoCalPhantomParam& param);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw cylindrial offline geometry calibration phantom
///
/// @param	gtype					  	The geometry type. 
/// @param	memType					  	Type of the memory.
/// @param	volInfo					  	Information describing the volume.
/// @param	phantom					  	The phantom.
/// @param	BeadAttenuationCoefficient	The attenuation coefficient of metal bead.
/// @param	BeadRadius				  	The metal bead radius.
/// @param	CylAttenuationCoefficient 	The attenuation coefficient of cylinder .
/// @param	CylOuterRadius			  	The cylinder outer radius.
/// @param	CylHeight				  	Height of the cylinder.
/// @param	CylWallThickness		  	(Optional) The cylinder wall thickness.
/// @param	transform				  	(Optional) The transform.
///
/// @return	A RgImage3fPtr.

RIGELRAD_API RgImage3fPtr rgDrawCylindrialOfflineGeoCalPhantom(
	rg::rad::GeometryTypeConstants gtype,
	RgMemType memType,
	const rg::ImageInfo<3>::Pointer volInfo,
	rg::rad::OfflineGeoCalibrationPhantomPtr phantom,
	float BeadAttenuationCoefficient,
	float BeadRadius,
	float CylAttenuationCoefficient,
	float CylOuterRadius,
	float CylHeight,
	float CylWallThickness = 0.0f,
	RgMatrix4x4f transform = RgMatrix4x4f());