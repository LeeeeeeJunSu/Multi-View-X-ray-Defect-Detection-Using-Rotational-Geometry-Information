#pragma once
#include "RgGpuDevice.h"




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A GpuDeviceCollection api.
	class RIGELCORE_API GpuDeviceCollection
	{
	public:
		using Self = GpuDeviceCollection;   ///< The self

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(GpuDeviceCollection);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.

		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Empties this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool empty() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Ats
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	A reference to a const GpuDevice.

		const GpuDevice& at(int idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		const GpuDevice& operator[](int idx) const;


	public:
		/// @brief	Internal Use !!!!!
		/// 		Clears this object to its blank/initial state
		/// 		This function is automatically called by the Library, so that the user does not call it.
		void clear();
		
	};


	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const GpuDeviceCollection& val);
	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const GpuDeviceCollection& val);


}
