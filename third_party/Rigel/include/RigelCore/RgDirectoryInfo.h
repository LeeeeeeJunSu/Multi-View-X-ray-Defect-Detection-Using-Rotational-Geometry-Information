#pragma once
#include "RgFileInfo.h"



namespace rg
{

	rgPointerDeclaration(DirectoryInfo);

	/// @ingroup CoreTypedef
	/// @brief  Collection of directory informations
	using DirectoryInfoCollection = Collection<DirectoryInfoPtr>;   

	/// @ingroup CoreTypedef
	/// @brief  The directory information collection pointer
	using DirectoryInfoCollectionPtr = std::shared_ptr<DirectoryInfoCollection>;	


	/// @ingroup CoreClass
	/// @brief	A DirectoryInfo api.
	class RIGELCORE_API DirectoryInfo
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	create new object with the given file
		///
		/// @param	path Full pathname of the directory.
		///
		/// @return	A DirectoryInfoPtr.

		static DirectoryInfoPtr New(const rg::String& path);

	public:
		/// @brief	Destructor
		~DirectoryInfo();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the name
		///
		/// @return	The name.

		rg::String	getName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets full name
		///
		/// @return	The full name.

		rg::String	getFullName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Exists this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool exists() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the parent of this item
		///
		/// @return	The parent.

		DirectoryInfoPtr getParent() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the parent name
		///
		/// @return	The parent name.

		rg::String	getParentName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the root
		///
		/// @return	The root.

		DirectoryInfoPtr getRoot() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets root name
		///
		/// @return	The root name.

		rg::String	getRootName() const;

	public:
		/// @brief	Creates this object
		void	create() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates sub directory
		///
		/// @param	path	Full pathname of the file.

		void	createSubDirectory(const rg::String path) const;
		/// @brief	Removes this object
		void	remove();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move to
		///
		/// @param	destDirName	Pathname of the destination directory.

		void	moveTo(const rg::String& destDirName);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies to described by destDirName
		///
		/// @param	destDirName	Pathname of the destination directory.

		void	copyTo(const rg::String& destDirName);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Searches for the first match for the given constant rg string&amp;
		///
		/// @param	pattern	Specifies the pattern.
		///
		/// @return	A list of file informations

		FileInfoCollectionPtr search(const rg::String& pattern);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the files
		///
		/// @return	The files in the directory.

		FileInfoCollectionPtr getFiles();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the subdirectories
		///
		/// @return	The subdirectories.

		DirectoryInfoCollectionPtr	getSubdirectories();

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	path	Full pathname of the directory.

		DirectoryInfo(const rg::String& path);

	private:
		rg::String m_dirname; 
		rg::String m_parentName;
	};
}
