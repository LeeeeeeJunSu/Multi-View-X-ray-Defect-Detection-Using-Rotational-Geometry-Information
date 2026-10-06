#ifndef __RG_FILE_PATH__
#define __RG_FILE_PATH__
#include "RgString.h"



namespace rg
{
	/// --------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A FilePath api.
	class RIGELCORE_API FilePath
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets file extent
		///
		/// @param	filename	Filename of the file.
		///
		/// @return	The file extent.

		static std::wstring getFileExt(const std::wstring& filename);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes the extent described by filename
		///
		/// @param	filename	Filename of the file.
		///
		/// @return	A std::wstring.

		static std::wstring removeExt(const std::wstring& filename);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds a leading slash
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	A std::wstring.

		static std::wstring addLeadingSlash(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds a trailing slash
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	A std::wstring.

		static std::wstring addTrailingSlash(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes the trailing slash described by path
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	A std::wstring.

		static std::wstring removeTrailingSlash(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets path for directory
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	The path for directory.

		static std::wstring getPathForDirectory(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets absolute path
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	The absolute path.

		static std::wstring getAbsolutePath(const std::wstring& path, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'path' is absolute
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	True if absolute, false if not.

		static bool isAbsolute(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets file name
		///
		/// @param	filePath	   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	The file name.

		static std::wstring getFileName(const std::wstring& filePath, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets base name
		///
		/// @param	filePath	Full pathname of the file.
		///
		/// @return	The base name.

		static std::wstring getBaseName(const std::wstring& filePath); // filename without extension

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets enclosing directory
		///
		/// @param	filePath	   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	The enclosing directory.

		static std::wstring getEnclosingDirectory(const std::wstring& filePath, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates enclosing directory
		///
		/// @param	filePath	   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	bRecursive	   	(Optional) True to process recursively, false to process locally only.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool createEnclosingDirectory(const std::wstring& filePath, bool bRelativeToData = false, bool bRecursive = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets current working directory
		///
		/// @return	The current working directory.

		static std::wstring getCurrentWorkingDirectory();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Joins the given file
		///
		/// @param	path1	The first path.
		/// @param	path2	The second path.
		///
		/// @return	A std::wstring.

		static std::wstring join(const std::wstring& path1, const std::wstring& path2);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets current executable path
		///
		/// @return	The current executable path.

		static std::wstring getCurrentExePath();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets current executable dir
		///
		/// @return	The current executable dir.

		static std::wstring getCurrentExeDir();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets user home dir
		///
		/// @return	The user home dir.

		static std::wstring getUserHomeDir();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Makes a relative
		///
		/// @param	from	Source for the.
		/// @param	to  	to.
		///
		/// @return	A std::wstring.

		static std::wstring makeRelative(const std::wstring & from, const std::wstring & to);
	};
}

#endif