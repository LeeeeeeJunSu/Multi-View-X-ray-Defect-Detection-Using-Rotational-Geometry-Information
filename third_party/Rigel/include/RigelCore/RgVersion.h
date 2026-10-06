///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgVersion.h

#pragma once




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	Represent a version of Rigel Imaging Library
	/// 		
	/// 		
	class RIGELCORE_API Version
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the major version
		/// 		If there is a big change, such as adding a new module, increment the major version.
		/// 		Interface changes may be included.
		/// 		
		///
		/// @return	An int.

		static int major();	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minor version
		/// 		If there is a change such as adding a new function, increase the minor version.
		///
		/// @return	An int.

		static int minor();	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the micro version
		///
		/// @return	An int.

		static int micro();	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the build (Revision) version
		///
		/// @return	An int.

		static int build();	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert this object into a string representation
		///
		/// @return	A String that represents this object.

		static String toString();
	};
}
