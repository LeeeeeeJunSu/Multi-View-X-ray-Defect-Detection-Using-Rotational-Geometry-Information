#pragma once
#include "RgCollection.hpp"




namespace rg
{

	rgPointerDeclaration(FileInfo);
	rgPointerDeclaration(DirectoryInfo);

	/// @ingroup CoreTypedef
	/// @brief	Collection of file informations
	using FileInfoCollection = Collection<FileInfoPtr>;

	/// @ingroup CoreTypedef
	/// @brief	The file information collection pointer
	using FileInfoCollectionPtr = std::shared_ptr<FileInfoCollection>; 
	
	/// @ingroup CoreClass
	/// @brief	A FileInfo api.
	class RIGELCORE_API FileInfo
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	News the given file
		///
		/// @param	fileName	Filename of the file.
		///
		/// @return	A FileInfoPtr.

		static FileInfoPtr New(const rg::String& fileName);
	public:
		/// @brief	Destructor
		~FileInfo();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the directory
		///
		/// @return	The directory.

		DirectoryInfoPtr getDirectory();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets directory name
		///
		/// @return	The directory name.

		rg::String	getDirectoryName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Exists this object
		///
		/// @return	True if it succeeds, false if it fails.

		BOOL exists() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the length
		///
		/// @return	The length.

		size_t	getLength() const;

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
		/// @brief	Gets extent name
		///
		/// @return	The extent name.

		rg::String	getExtName() const;
		/// @brief	Removes this object
		void remove();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Splits
		///
		/// @param        	drvName 	Name of the driver.
		/// @param        	dirName 	Pathname of the directory.
		/// @param        	filename	Filename of the file.
		/// @param        	extName 	Name of the extent.

		void split(String& drvName, String& dirName, String& filename, String& extName) const;

	private:
		/// @brief	Default constructor
		FileInfo() = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	fileName	Filename of the file.

		FileInfo(const rg::String& fileName);

	private:
		rg::String m_filename;  ///< Filename of the file
		rg::String m_directory; ///< Pathname of the directory
		rg::String m_extName;   ///< Name of the extent
	};
}
