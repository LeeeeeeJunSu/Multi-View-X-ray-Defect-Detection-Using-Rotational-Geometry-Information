#pragma once


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A DrawSheppLoganPhantom api.
		template <typename T>
		class RIGELRAD_API DrawSheppLoganPhantom
		{
		public:
			static void execute(rg::Image<T, 3>* volume);

			static void execute(rg::Image<T, 2>* slice);
		};
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param        volume	The volume.

RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage3f* volume);
RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage3h* volume);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param	volume	The volume.

RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage3fPtr volume);
RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage3hPtr volume);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param	memType	Type of the memory.
/// @param	size   	The size.
/// @param	devID  	(Optional) Identifier for the device.
///
/// @return	A RgImage3fPtr.

RIGELRAD_API RgImage3fPtr rgDrawSheppLoganPhantom(RgMemType memType, const RgSize3u size, int devID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param        slice	The slice.

RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage2f* slice);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param	slice	The slice.

RIGELRAD_API void rgDrawSheppLoganPhantom(RgImage2fPtr slice);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Draw Shepp-Logan head phantom
///
/// @param	memType	Type of the memory.
/// @param	size   	The size.
/// @param	devID  	(Optional) Identifier for the device.
///
/// @return	A RgImage2fPtr.

RIGELRAD_API RgImage2fPtr rgDrawSheppLoganPhantom(RgMemType memType, const RgSize2u size, int devID = 0);