///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgRegKey.h

#pragma once
#include "RgString.h"



namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A RegKey api.
	class RIGELCORE_API RegKey
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro

		rgClassNameMacro(RegKey);


		/// @brief	Default constructor
		RegKey() noexcept = default;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Take ownership of the input key handle
		///
		/// @param	hKey	Handle of the key.

		explicit RegKey(HKEY hKey) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Open the given registry key if it exists, else create a new key. Uses default
		/// 		KEY_READ|KEY_WRITE access. For finer grained control, call the create() method
		/// 		overloads. Throw rg::RegistryError on failure.
		///
		/// @param	hKeyParent	Handle of the key parent.
		/// @param	subKey	  	The sub key.

		RegKey(HKEY hKeyParent, const rg::String& subKey);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Open the given registry key if it exists, else create a new key. Allow the caller to
		/// 		specify the desired access to the key (e.g. KEY_READ for read-only access). For finer
		/// 		grained control, call the create() method overloads. Throw rg::RegistryError on
		/// 		failure.
		///
		/// @param	hKeyParent   	Handle of the key parent.
		/// @param	subKey		 	The sub key.
		/// @param	desiredAccess	The desired access.

		RegKey(HKEY hKeyParent, const rg::String& subKey, REGSAM desiredAccess);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Take ownership of the input key handle. The input key handle wrapper is reset to an
		/// 		empty state.
		///
		/// @param        	other	The other.

		RegKey(RegKey&& other) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move-assign from the input key handle. Properly check against self-move-assign (which
		/// 		is safe and does nothing).
		///
		/// @param        	other	The other.
		///
		/// @return	A shallow copy of this object.

		RegKey& operator=(RegKey&& other) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Ban copy
		///
		/// @param	rhs	The right hand side.

		RegKey(const RegKey& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Ban Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		RegKey& operator=(const RegKey& rhs) = delete;


		/// @brief	Safely close the wrapped key handle (if any)
		~RegKey() noexcept;


		//
		// Properties
		// 

		///-------------------------------------------------------------------------------------------------
		/// @brief	Access the wrapped raw HKEY handle
		///
		/// @return	The handle of the registry key.

		HKEY get() const noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Is the wrapped HKEY handle valid?
		///
		/// @return	True if valid, false if not.

		bool isValid() const noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Same as IsValid(), but allow a short "if (regKey)" syntax
		///
		/// @return	The result of the operation.

		explicit operator bool() const noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Is the wrapped handle a predefined handle (e.g.HKEY_CURRENT_USER) ?
		///
		/// @return	True if predefined, false if not.

		bool isPredefined() const noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Close current HKEY handle. If there's no valid handle, do nothing. This method
		/// 		doesn't close predefined HKEY handles (e.g. HKEY_CURRENT_USER).

		void close() noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Transfer ownership of current HKEY to the caller. Note that the caller is responsible
		/// 		for closing the key handle!
		///
		/// @return	The handle of the registry key.

		HKEY detach() noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Take ownership of the input HKEY handle. Safely close any previously open handle.
		/// 		Input key handle can be nullptr.
		///
		/// @param	hKey	Handle of the key.

		void attach(HKEY hKey) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Non-throwing swap;
		/// 		Note: There's also a non-member swap overload
		///
		/// @param        	other	The other.

		void swapWith(RegKey& other) noexcept;


		//
		// Wrappers around Windows Registry APIs.
		// See the official MSDN documentation for these APIs for detailed explanations
		// of the wrapper method parameters.
		// 

		///-------------------------------------------------------------------------------------------------
		/// @brief	Wrapper around RegCreateKeyEx, that allows you to specify desired access
		///
		/// @param	hKeyParent   	Handle of the key parent.
		/// @param	subKey		 	The sub key.
		/// @param	desiredAccess	(Optional) The desired access.

		void create(HKEY hKeyParent, const rg::String& subKey, REGSAM desiredAccess = KEY_READ | KEY_WRITE);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Wrapper around RegCreateKeyEx
		///
		/// @param 		   	hKeyParent		  	Handle of the key parent.
		/// @param 		   	subKey			  	The sub key.
		/// @param 		   	desiredAccess	  	The desired access.
		/// @param 		   	options			  	Options for controlling the operation.
		/// @param        	securityAttributes	The security attributes.
		/// @param        	disposition		  	The disposition.

		void create(HKEY hKeyParent, const rg::String& subKey, REGSAM desiredAccess, DWORD options, SECURITY_ATTRIBUTES* securityAttributes, DWORD* disposition);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Wrapper around RegOpenKeyEx
		///
		/// @param	hKeyParent   	Handle of the key parent.
		/// @param	subKey		 	The sub key.
		/// @param	desiredAccess	(Optional) The desired access.

		void open(HKEY hKeyParent, const rg::String& subKey, REGSAM desiredAccess = KEY_READ | KEY_WRITE);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Registry Value Setters for DWORD
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setDwordValue(const rg::String& valueName, DWORD data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets quad word value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setQwordValue(const rg::String& valueName, const ULONGLONG& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets string value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setStringValue(const rg::String& valueName, const rg::String& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets expand string value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setExpandStringValue(const rg::String& valueName, const rg::String& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets multi string value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setMultiStringValue(const rg::String& valueName, const std::vector<rg::String>& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets binary value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.

		void setBinaryValue(const rg::String& valueName, const std::vector<BYTE>& data);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets binary value
		///
		/// @param	valueName	Name of the value.
		/// @param	data	 	The data.
		/// @param	dataSize 	Size of the data.

		void setBinaryValue(const rg::String& valueName, const void* data, DWORD dataSize);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Registry Value Getters
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The double word value.

		DWORD getDwordValue(const rg::String& valueName) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets quad word value
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The quad word value.

		ULONGLONG getQwordValue(const rg::String& valueName) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets string value
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The string value.

		rg::String getStringValue(const rg::String& valueName) const;

		enum class ExpandStringOption
		{
			DontExpand,
			Expand
		};

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets expand string value
		///
		/// @param	valueName   	Name of the value.
		/// @param	expandOption	(Optional) The expand option.
		///
		/// @return	The expand string value.

		rg::String getExpandStringValue(
			const rg::String& valueName,
			ExpandStringOption expandOption = ExpandStringOption::DontExpand
		) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets multi string value
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The multi string value.

		std::vector<rg::String> getMultiStringValue(const rg::String& valueName) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets binary value
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The binary value.

		std::vector<BYTE> getBinaryValue(const rg::String& valueName) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query Operations
		///
		/// @param        	subKeys		 	The sub keys.
		/// @param        	values		 	The values.
		/// @param        	lastWriteTime	The last write time.

		void queryInfoKey(DWORD& subKeys, DWORD &values, FILETIME& lastWriteTime) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Return the DWORD type ID for the input registry value
		///
		/// @param	valueName	Name of the value.
		///
		/// @return	The value type.

		DWORD QueryValueType(const rg::String& valueName) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Enumerate the subkeys of the registry key, using RegEnumKeyEx
		///
		/// @return	A std::vector&lt;rg::String&gt;

		std::vector<rg::String> enumSubKeys() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Enumerate the values under the registry key, using RegEnumValue. Returns a vector of
		/// 		pairs: In each pair, the wstring is the value name, the DWORD is the value type.
		///
		/// @return	A std::vector&lt;std::pair&lt;rg::String,DWORD&gt;&gt;

		std::vector<std::pair<rg::String, DWORD>> enumValues() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Misc Registry API Wrappers
		///
		/// @param	valueName	Name of the value.

		void deleteValue(const rg::String& valueName);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Deletes the key
		///
		/// @param	subKey		 	The sub key.
		/// @param	desiredAccess	The desired access.

		void deleteKey(const rg::String& subKey, REGSAM desiredAccess);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Deletes the tree described by subKey
		///
		/// @param	subKey	The sub key.

		void deleteTree(const rg::String& subKey);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the tree
		///
		/// @param	sourceSubKey	Source sub key.
		/// @param	destKey			Destination key.

		void copyTree(const rg::String& sourceSubKey, const RegKey& destKey);
		/// @brief	Flushes the key
		void flushKey();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads a key
		///
		/// @param	subKey  	The sub key.
		/// @param	filename	Filename of the file.

		void loadKey(const rg::String& subKey, const rg::String& filename);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves a key
		///
		/// @param 		   	filename		  	Filename of the file.
		/// @param        	securityAttributes	The security attributes.

		void saveKey(const rg::String& filename, SECURITY_ATTRIBUTES* securityAttributes);
		/// @brief	Enables the reflection key
		void enableReflectionKey();
		/// @brief	Disables the reflection key
		void disableReflectionKey();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Queries reflection key
		///
		/// @return	True if it succeeds, false if it fails.

		bool queryReflectionKey();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Connects a registry
		///
		/// @param	machineName   	Name of the machine.
		/// @param	hKeyPredefined	Handle of the key predefined.

		void connectRegistry(const rg::String& machineName, HKEY hKeyPredefined);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Return a string representation of Windows registry types
		///
		/// @param	regType	Type of the register.
		///
		/// @return	A rg::String.

		static rg::String regTypeToString(DWORD regType);


	private:
		HKEY m_hKey{ nullptr };
	};
}
