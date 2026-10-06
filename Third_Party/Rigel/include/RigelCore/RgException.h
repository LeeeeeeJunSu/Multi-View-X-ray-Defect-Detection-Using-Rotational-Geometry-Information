///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgException.h

#ifndef __RIGEL_EXCEPTION__
#define __RIGEL_EXCEPTION__
#include "RgString.h"
#include "RgConsole.h"



namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A Exception api.
	class RIGELCORE_API Exception : public std::exception
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	description	(Optional) The description.
		/// @param	source	   	(Optional) Source for the.
		/// @param	filename   	(Optional) Filename of the file.
		/// @param	lineNo	   	(Optional) The line no.

		Exception(LPCWSTR  description = L"", LPCWSTR source = L"Unknown", LPCWSTR filename = L"", unsigned int lineNo = 0);
		/// @brief	Destructor
		virtual ~Exception();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the what
		///
		/// @return	Null if it fails, else a pointer to a const.

		virtual char const* what() const override;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the description
		///
		/// @return	The description.

		__declspec(property(get = getDescription))	String Description;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the description
		///
		/// @return	The description.

		const String&	getDescription() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the filename of the file
		///
		/// @return	The filename.

		__declspec(property(get = getFilename))	String Filename;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the filename
		///
		/// @return	The filename.

		const String&	getFilename() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the source for the
		///
		/// @return	The source.

		__declspec(property(get = getSource, put = setSource))	String Source;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the source
		///
		/// @return	The source.

		const String&	getSource() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a source
		///
		/// @param	name	The name.

		void setSource(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the line no
		///
		/// @return	The line no.

		__declspec(property(get = getLineNo))	unsigned int LineNo;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets line no
		///
		/// @return	The line no.

		unsigned int getLineNo() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert this object into a string representation
		///
		/// @return	A String that represents this object.

		String toString() const;

	private:
		String m_filename;  ///< Filename of the file
		String m_desc;  ///< The description
		String m_source;	///< Source for the
		unsigned int m_lineNo;  ///< The line no
	};




	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const Exception& e);   
	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const Exception& e); 
	RIGELCORE_API Console& operator<<(Console& os, const Exception& e); 


#define rgDeclareExceptionMacro(newexcp,parentexcp)								\
	class newexcp : public parentexcp											\
	{																			\
	public:																		\
		newexcp( LPCWSTR  description = L"", LPCWSTR source = L"Unknown" , LPCWSTR filename = L"" , unsigned int lineNo = 0 ) \
			: parentexcp( description, source, filename ,lineNo){}				\
		virtual ~newexcp(){}													\
		rgClassNameMacro(newexcp);													\
	};

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	SystemError exception

	rgDeclareExceptionMacro(SystemError, Exception);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	RuntimeError exception

	rgDeclareExceptionMacro(RuntimeError, Exception);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	UnderflowError exception

	rgDeclareExceptionMacro(UnderflowError, RuntimeError);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	OverflowError exception

	rgDeclareExceptionMacro(OverflowError, RuntimeError);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	LogicalError exception

	rgDeclareExceptionMacro(LogicalError, RuntimeError);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	InvalidArgument exception

	rgDeclareExceptionMacro(InvalidArgument, LogicalError);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	OutOfRange exception

	rgDeclareExceptionMacro(OutOfRange, LogicalError);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	BadAlloc exception

	rgDeclareExceptionMacro(BadAlloc, Exception);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	IOFailure exception

	rgDeclareExceptionMacro(IOFailure, Exception);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	FileError exception

	rgDeclareExceptionMacro(FileError, IOFailure);

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreClass
	/// @brief	RegistryError exception

	rgDeclareExceptionMacro(RegistryError, RuntimeError);
}





#define rgExceptionMacro(ExObject, x)												\
{																					\
	std::wostringstream message;													\
	message << L"ERROR (" << getClassName() << L") : " << (LPCWSTR)x;				\
	throw ExObject(message.str().c_str(), __FUNCTIONW__, __FILEW__, __LINE__);		\
}

#define rgStaticExceptionMacro(ExObject, x)											\
{																					\
	std::wostringstream message;													\
	message << L"ERROR (" << getStaticClassName() << L") : " << (LPCWSTR)x;			\
	throw ExObject(message.str().c_str(), __FUNCTIONW__, __FILEW__, __LINE__);		\
}

#define rgGenericExceptionMacro(ExObject, x)										\
{																					\
	std::wostringstream message;													\
	message << L"ERROR: " << (LPCWSTR)x;											\
	throw ExObject(message.str().c_str(), __FUNCTIONW__, __FILEW__, __LINE__);		\
}

#endif