#ifndef __RG_FILE__
#define __RG_FILE__
#include "RgString.h"



namespace rg
{

	rgPointerDeclaration(TextBuffer);

	/// @ingroup CoreClass
	/// @brief	A File api.
	class RIGELCORE_API File : public std::wfstream
	{
	public:
		/// @brief	Values that represent modes
		enum Mode { 
			Reference, ///< Reference
			ReadOnly,  ///< ReadOnly
			WriteOnly,  ///< WriteOnly
			ReadWrite,  ///< ReadWrite
			Append  ///< Append
		};

		/// @brief	Default constructor
		File();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	path  	Full pathname of the file.
		/// @param	mode  	(Optional) The mode.
		/// @param	binary	(Optional) True to binary.

		File(const std::wstring& path, Mode mode = ReadOnly, bool binary = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	mom	The mom.

		File(const File & mom);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	mom	The mom.
		///
		/// @return	A shallow copy of this object.

		File & operator= (const File & mom);

		/// @brief	Destructor
		~File();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Opens the given file
		///
		/// @param	path  	Full pathname of the file.
		/// @param	mode  	(Optional) The mode.
		/// @param	binary	(Optional) True to binary.
		///
		/// @return	True if it succeeds, false if it fails.

		bool open(const std::wstring & path, Mode mode = ReadOnly, bool binary = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Change mode
		///
		/// @param	mode  	The mode.
		/// @param	binary	(Optional) True to binary.
		///
		/// @return	True if it succeeds, false if it fails.

		bool changeMode(Mode mode, bool binary = false); // reopens a file to the same path with a different mode;
		/// @brief	Closes this object
		void close();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new bool
		///
		/// @return	True if it succeeds, false if it fails.

		bool create();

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
		/// @brief	Gets the extension
		///
		/// @return	The extension.

		std::wstring getExtension() const;	// . 제외한 확장자 부분만 리턴 "e.g) xml"

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets file name
		///
		/// @return	The file name.

		std::wstring getFileName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets base name
		///
		/// @return	The base name.

		std::wstring getBaseName() const; // filename without extension

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets enclosing directory
		///
		/// @return	The enclosing directory.

		std::wstring getEnclosingDirectory() const;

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
		/// @brief	Query if this object is file
		///
		/// @return	True if file, false if not.

		bool isFile() const;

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
		/// @brief	these all work for files and directories
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		bool copyTo(const std::wstring& path, bool bRelativeToData = false, bool overwrite = false) const;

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
		/// @param	recursive	(Optional) The recursive to remove.
		///
		/// @return	True if it succeeds, false if it fails.

		bool remove(bool recursive = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		uint64_t getSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	this allows to compare files by their paths, also provides sorting and use as key in
		/// 		stl containers
		///
		/// @param	file	The file.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const File & file) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	file	The file.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const File & file) const;
		bool operator<(const File & file) const;	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than-or-equal comparison operator
		///
		/// @param	file	The file.
		///
		/// @return	True if the first parameter is less than or equal to the second.

		bool operator<=(const File & file) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator
		///
		/// @param	file	The file.
		///
		/// @return	True if the first parameter is greater than to the second.

		bool operator>(const File & file) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator
		///
		/// @param	file	The file.
		///
		/// @return	True if the first parameter is greater than or equal to the second.

		bool operator>=(const File & file) const;


		//------------------
		// stream operations
		//------------------

		// since this class inherits from fstream it can be used as a r/w stream:
		// http://www.cplusplus.com/reference/iwostream/fstream/

		///-------------------------------------------------------------------------------------------------
		/// @brief	helper functions to read/write a whole file to/from an ofBuffer
		///
		/// @return	to buffer.

		TextBufferPtr readToBuffer();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes from buffer
		///
		/// @param	buffer	The buffer.
		///
		/// @return	True if it succeeds, false if it fails.

		bool writeFromBuffer(TextBufferConstPtr buffer);


		// this can be used to read the whole stream into an output stream. ie:
		// it's equivalent to rdbuf() just here to make it easier to use
		// LogNotice() << file.getFileBuffer();
		// write_file << file.getFileBuffer();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets file buffer
		///
		/// @return	Null if it fails, else the file buffer.

		std::wfilebuf * getFileBuffer() const;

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
		/// @param	pathSrc		   	The path source.
		/// @param	pathDst		   	The path destination.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool copy(const std::wstring& pathSrc, const std::wstring& pathDst, bool bRelativeToData = false, bool overwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Moves the given file
		///
		/// @param	pathSrc		   	The path source.
		/// @param	pathDst		   	The path destination.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		/// @param	overwrite	   	(Optional) True to overwrite, false to preserve.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool move(const std::wstring& pathSrc, const std::wstring& pathDst, bool bRelativeToData = false, bool overwrite = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Determine if 'fPath' exists
		///
		/// @param	fPath		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool exists(const std::wstring& fPath, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes this object
		///
		/// @param	path		   	Full pathname of the file.
		/// @param	bRelativeToData	(Optional) True to relative to data.
		///
		/// @return	True if it succeeds, false if it fails.

		static bool remove(const std::wstring& path, bool bRelativeToData = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Reads the given file
		///
		/// @param 		   	filename  	Filename of the file.
		/// @param        	buf		  	The buffer.
		/// @param 		   	sizeToRead	The size to read.
		/// @param 		   	chunkSize 	(Optional) Size of the chunk.
		/// @param 		   	headerSize	(Optional) Size of the header.
		///
		/// @return	A size_t.

		static size_t read(const std::wstring& filename, void *buf, size_t sizeToRead, size_t chunkSize = 0, size_t headerSize = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes the given file
		///
		/// @param 		   	filename   	Filename of the file.
		/// @param        	buf		   	The buffer.
		/// @param 		   	sizeToWrite	The size to write.
		/// @param 		   	chunkSize  	(Optional) Size of the chunk.
		///
		/// @return	A size_t.

		static size_t write(const std::wstring& filename, void *buf, size_t sizeToWrite, size_t chunkSize = 0);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Get the size of the given file
		///
		/// @param 		   	filename   	Filename of the file.
		///
		/// @return	A size of file

		static size_t sizeOf(const std::wstring& filename);

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is write mode
		///
		/// @return	True if write mode, false if not.

		bool isWriteMode();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Opens a stream
		///
		/// @param	_mode 	The mode.
		/// @param	binary	True to binary.
		///
		/// @return	True if it succeeds, false if it fails.

		bool openStream(Mode _mode, bool binary);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies from described by mom
		///
		/// @param	mom	The mom.

		void copyFrom(const File & mom);

	private:
		struct impl;
		std::unique_ptr<impl>  m_impl; 
	};
}




#endif