#pragma once


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A draw plate offline geometry calibration phantom parameter.
		struct DrawPlateOfflineGeoCalPhantomParam
		{
			GeometryTypeConstants gtype;
			RgMemType memType;
			ImageInfo<3>::Pointer volInfo;
			OfflineGeoCalibrationPhantomPtr phantom;
			float beadAttenuationCoefficient;
			float beadRadius;
			std::vector<RgBox3f> plates;
			float plateAttenuationCoefficient;
			RgMatrix4x4f transform;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A DrawPlateOfflineGeoCalPhantom api.
		class RIGELRAD_API DrawPlateOfflineGeoCalPhantom
		{
		public:
			static RgImage3fPtr execute(const DrawPlateOfflineGeoCalPhantomParam& param);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw plate offline geometry calibrationr phantom
///
/// @param	param	The parameter.
///
/// @return	A RgImage3fPtr.

inline RgImage3fPtr rgDrawPlateOfflineGeoCalPhantom(const rg::rad::DrawPlateOfflineGeoCalPhantomParam& param)
{
	return rg::rad::DrawPlateOfflineGeoCalPhantom::execute(param);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw plate offline geometry calibration phantom
///
/// @param	gtype					   	The gtype.
/// @param	memType					   	Type of the memory.
/// @param	volInfo					   	Information describing the volume.
/// @param	phantom					   	The phantom.
/// @param	BeadAttenuationCoefficient 	The bead attenuation coefficient.
/// @param	BeadRadius				   	The bead radius.
/// @param	plates					   	The plates.
/// @param	plateAttenuationCoefficient	The plate attenuation coefficient.
/// @param	transform				   	(Optional) The transform.
///
/// @return	A RgImage3fPtr.

inline RgImage3fPtr rgDrawPlateOfflineGeoCalPhantom(
	rg::rad::GeometryTypeConstants gtype,
	RgMemType memType,
	const rg::ImageInfo<3>::Pointer volInfo,
	rg::rad::OfflineGeoCalibrationPhantomPtr phantom,
	float BeadAttenuationCoefficient,
	float BeadRadius,
	std::vector<RgBox3f> plates,
	float plateAttenuationCoefficient,
	RgMatrix4x4f transform = RgMatrix4x4f())
{
	rg::rad::DrawPlateOfflineGeoCalPhantomParam param;
	param.gtype = gtype;
	param.memType = memType;
	param.volInfo = volInfo;
	param.phantom = phantom;
	param.beadAttenuationCoefficient = BeadAttenuationCoefficient;
	param.beadRadius = BeadRadius;
	param.plates = plates;
	param.plateAttenuationCoefficient = plateAttenuationCoefficient;
	param.transform = transform;
	return rg::rad::DrawPlateOfflineGeoCalPhantom::execute(param);
}