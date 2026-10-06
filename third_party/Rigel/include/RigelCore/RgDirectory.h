#ifndef __RG_DIRECTORY__
#define __RG_DIRECTORY__
#include "RgFile.h"




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A Directory api.
	class RIGELCORE_API Directory
	{
	public:
		/// @brief	Default constructor
		Directory();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		Directory(const Directory& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	path	Full pathname of the file.

		Directory(const std::wstring& path);


		/// @brief	Destructor
		~Directory();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		Directory& operator=(const Directory& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Opens the given file
		///
		/// @param	path	Full pathname of the file.

		void open(const std::wstring & path);
		/// @brief	Closes this object
		void close();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new bool
		///
		/// @param	recursive	(Optional) True to process recursively, false to process locally only.
		///
		/// @return	True if it succeeds, false if it fails.

		bool create(bool recursive = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Exists this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool exists() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the path
		///
		/// @return	A std::wstring.

		std::wstring path() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets absolute path
		///
		/// @return	The absolute path.

		std::wstring getAbsolutePath() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Determine if we can read
		///
		/// @return	True if we can read, false if not.

		bool canRead() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Determine if we can write
		///
		/// @return	True if we can write, false if not.

		bool canWrite() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Determine if we can execute
		///
		/// @return	True if we can execute, false if not.

		bool canExecute() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is directory
		///
		/// @return	True if directory, false if not.

		bool isDirectory() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a writeable
		///
		/// @param	writeable	(Optional) True if writeable.

		void setWriteable(bool writeable = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets read only
		///
		/// @param	readable	(Optional) True if readable.

		void setReadOnly(bool readable = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an executable
		///
		/// @param	executable	(Optional) True if executable.

		void setExecutable(bool executable = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets show hidden
		///
		/// @param	showHidden	True to show, false to hide the hidden.

		void setShowHidden(bool showHidden);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies to
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		bool copyTo(const std::wstring& path, bool bRelativeToData = false, bool overwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move to
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		bool moveTo(const std::wstring& path, bool bRelativeToData = false, bool overwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Rename to
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		bool renameTo(const std::wstring& path, bool bRelativeToData = false, bool overwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	be careful! this deletes a file or folder :)
		///
		/// @param	recursive	The recursive to remove.
		///
		/// @return	True if it succeeds, false if it fails.

		bool remove(bool recursive);

		///-------------------------------------------------------------------------------------------------
		/// @brief	-------------------
		/// 		 dirList operations
		/// 		-------------------
		///
		/// @param	extension	The extension.

		void allowExt(const std::wstring& extension);

		///-------------------------------------------------------------------------------------------------
		/// @brief	List dir
		///
		/// @param	path	Full pathname of the file.
		///
		/// @return	A std::size_t.

		std::size_t listDir(const std::wstring& path);

		///-------------------------------------------------------------------------------------------------
		/// @brief	List dir
		///
		/// @return	A std::size_t.

		std::size_t listDir();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets original directory
		///
		/// @return	The original directory.

		std::wstring getOriginalDirectory() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a name
		///
		/// @param	position	The position.
		///
		/// @return	The name.

		std::wstring getName(std::size_t position) const; // e.g., "image.png"

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a path
		///
		/// @param	position	The position.
		///
		/// @return	The path.

		std::wstring getPath(std::size_t position) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a file
		///
		/// @param	position	The position.
		/// @param	mode		(Optional) The mode.
		/// @param	binary  	(Optional) True to binary.
		///
		/// @return	The file.

		File getFile(std::size_t position, File::Mode mode = File::Reference, bool binary = false) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the files
		///
		/// @return	The files.

		const std::vector<File> & getFiles() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	position	The position.
		///
		/// @return	The indexed value.

		File operator[](std::size_t position) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets show hidden
		///
		/// @return	True if it succeeds, false if it fails.

		bool getShowHidden() const;

		/// @brief	Resets this object
		void reset(); //equivalent to close, just here for bw compatibility with ofxDirList
		/// @brief	Sorts this object
		void sort();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the sorted
		///
		/// @return	The sorted.

		Directory getSorted();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A std::size_t.

		std::size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	this allows to compare dirs by their paths, also provides sorting and use as key in
		/// 		stl containers
		///
		/// @param	dir	The dir.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const Directory & dir) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	dir	The dir.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const Directory & dir) const;
		bool operator<(const Directory & dir) const;	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than-or-equal comparison operator
		///
		/// @param	dir	The dir.
		///
		/// @return	True if the first parameter is less than or equal to the second.

		bool operator<=(const Directory & dir) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator
		///
		/// @param	dir	The dir.
		///
		/// @return	True if the first parameter is greater than to the second.

		bool operator>(const Directory & dir) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator
		///
		/// @param	dir	The dir.
		///
		/// @return	True if the first parameter is greater than or equal to the second.

		bool operator>=(const Directory & dir) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a wstring
		///
		/// @return	The result of the operation.

		operator std::wstring();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the wstring
		///
		/// @return	A const.

		operator const std::wstring() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	------- static helpers
		/// 		-------
		///
		/// @param	dirPath		   	Pathname of the directory.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	recursive	   	(Optional) True to process recursively, false to process locally only.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool create(const std::wstring& dirPath, bool bRelativeToData = false, bool recursive = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Empties
		///
		/// @param	dirPath		   	Pathname of the directory.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool empty(const std::wstring& dirPath, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Determine if 'dirPath' exists
		///
		/// @param	dirPath		   	Pathname of the directory.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool exists(const std::wstring& dirPath, bool bRelativeToData = false);


		/**
		 * @brief 지정된 경로에 해당하는 디렉터리가 존재하는지 확인하고, 존재하지 않으면 생성을 시도합니다.
		 *
		 * 이 함수는 주어진 디렉터리 경로가 존재하는지 확인하며,
		 * 존재하지 않을 경우 디렉터리를 생성하려고 시도합니다.
		 * 생성에 성공하거나 이미 존재하는 경우 true를 반환하고,
		 * 실패한 경우 false를 반환합니다.
		 *
		 * @param dirPath 확인할 디렉터리의 경로 (유니코드 문자열).
		 * @return true 디렉터리가 존재하거나 생성에 성공한 경우.
		 * @return false 디렉터리가 존재하지 않으며 생성에도 실패한 경우.
		 */
		static bool ensureExists(const std::wstring& dirPath);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes this object
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	recursive	   	True to process recursively, false to process locally only.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool remove(const std::wstring& path, bool recursive, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @param	srcPath		   	Full pathname of the source file.
		/// @param	dstPath		   	Full pathname of the destination file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	bOverwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool copy(const std::wstring& srcPath, const std::wstring& dstPath, bool bRelativeToData = false, bool bOverwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Current directory
		///
		/// @return	A std::wstring.

		static std::wstring currentDirectory();


		static void openInExplorer(const std::wstring& folderPath);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the begin iterator

		std::vector<File>::const_iterator begin() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the end iterator

		std::vector<File>::const_iterator end() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the reverse begin iterator
		///
		std::vector<File>::const_reverse_iterator rbegin() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the reverse end iterator
		///
		std::vector<File>::const_reverse_iterator rend() const;

	private:
		struct impl;
		std::unique_ptr<impl>  m_impl; 
	};
}



#endif