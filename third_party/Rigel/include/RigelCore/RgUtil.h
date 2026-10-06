///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgUtil.h

#pragma once
#include <iomanip>


template <typename T>
inline void rgSafeDelete(T*& obj)
{
	if (obj)
	{
		delete obj;
		obj = NULL;
	}
}

template <typename T>
inline void rgSafeRelease(T*& obj)
{
	if (obj)
	{
		obj->release();
		obj = NULL;
	}
}


template <typename T>
inline void rgSafeDeleteArray(T*& obj)
{
	if (obj)
	{
		delete[] obj;
		obj = NULL;
	}
}


//--------------------------------------------------
//  Error String
RIGELCORE_API rg::String rgGetLastGpuError();
RIGELCORE_API rg::String rgGetLastErrorMessage();
RIGELCORE_API rg::String rgGetSystemErrorMessage(DWORD error);

//--------------------------------------------------
//					string

template <class T>
inline std::wstring rgToString(const T& value) {
	std::wostringstream out;
	out << value;
	return out.str();
}

template <class T>
inline std::wstring rgToString(const T& value, int precision) {
	std::wostringstream out;
	out << std::fixed << std::setprecision(precision) << value;
	return out.str();
}

template <class T>
inline std::wstring rgToString(const T& value, int width, wchar_t fill) {
	std::wostringstream out;
	out << std::fixed << std::setfill(fill) << std::setw(width) << value;
	return out.str();
}

template <class T>
inline std::wstring rgToString(const T& value, int precision, int width, wchar_t fill) {
	std::wostringstream out;
	out << std::fixed << std::setfill(fill) << std::setw(width) << std::setprecision(precision) << value;
	return out.str();
}

template<class T>
inline std::wstring rgToString(const std::vector<T>& values) {
	std::wstringstream out;
	size_t n = values.size();
	out << L"{";
	if (n > 0) {
		for (size_t i = 0; i < n - 1; i++) {
			out << values[i] << L", ";
		}
		out << values[n - 1];
	}
	out << L"}";
	return out.str();
}

template<class T>
inline T rgFromString(const std::wstring & value) {
	T data;
	std::wstringstream ss;
	ss << value;
	ss >> data;
	return data;
}


template<>
std::wstring rgFromString(const std::wstring & value);

template<>
const char * rgFromString(const std::wstring & value);

RIGELCORE_API int rgToInt(const std::wstring& intString);

RIGELCORE_API int64_t rgToInt64(const std::wstring& intString);

RIGELCORE_API float rgToFloat(const std::wstring& floatString);

RIGELCORE_API double rgToDouble(const std::wstring& doubleString);

RIGELCORE_API bool rgToBool(const std::wstring& boolString);




//--------------------------------------------------
//					data path


//RIGELCORE_API void rgEnableDataPath();
//
//RIGELCORE_API void rgDisableDataPath();
//
//RIGELCORE_API bool rgRestoreWorkingDirectoryToDefault();
//
//RIGELCORE_API std::wstring rgToDataPath(const std::wstring& path, bool absolute = false);

RIGELCORE_API std::wstring rgGetEnv(const std::wstring & var);




///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Removes this object
///
/// @tparam	T				Generic type parameter.
/// @tparam	BoolFunction	Type of the function.
/// @param        	values	   	The values.
/// @param 		   	shouldErase	The should erase.

template<class T, class BoolFunction>
void rgRemove(std::vector<T>& values, BoolFunction shouldErase) {
	values.erase(remove_if(values.begin(), values.end(), shouldErase), values.end());
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Searches for the first match
///
/// @tparam	T	Generic type parameter.
/// @param	values	The values.
/// @param	target	Target for the.
///
/// @return	A std::size_t.

template <class T>
std::size_t rgFind(const std::vector<T>& values, const T& target) {
	return distance(values.begin(), find(values.begin(), values.end(), target));
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Query if this object contains the given values
///
/// @tparam	T	Generic type parameter.
/// @param	values	The values.
/// @param	target	Target for the.
///
/// @return	True if the object is in this collection, false if not.

template <class T>
bool rgContains(const std::vector<T>& values, const T& target) {
	return rgFind(values, target) != values.size();
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sorts the given values
///
/// @tparam	T	Generic type parameter.
/// @param        	values	The values.

template<class T>
void rgSort(std::vector<T>& values) {
	sort(values.begin(), values.end());
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Sorts
///
/// @tparam	T				Generic type parameter.
/// @tparam	BoolFunction	Type of the function.
/// @param        	values 	The values.
/// @param 		   	compare	The compare.

template<class T, class BoolFunction>
void rgSort(std::vector<T>& values, BoolFunction compare) {
	sort(values.begin(), values.end(), compare);
}




template <typename... Ts>
inline void rgUnused(const Ts&...)
{
}


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	\brief Formats the current system time according to the given format.
/// 		
/// 		The default timestamp format is "%Y-%m-%d-%H-%M-%S-%i" (e.g. 2011-01-15-18-29-35-299).
/// 		
/// 		\returns the current time as a string with the default format.
///
/// @return	The timestamp string.

RIGELCORE_API std::wstring rgGetTimestampString();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	\brief Formats the current system time according to the given format.
/// 		
/// 		The format string is used as a template to format the date and is copied character by
/// 		character except for the following special characters, which are replaced by the
/// 		corresponding value.
/// 		
/// 		  * %w - abbreviated weekday (Mon, Tue, ...)
/// 		  * %W - full weekday (Monday, Tuesday, ...)
/// 		  * %b - abbreviated month (Jan, Feb, ...)
/// 		  * %B - full month (January, February, ...)
/// 		  * %d - zero-padded day of month (01 .. 31)
/// 		  * %e - day of month (1 .. 31)
/// 		  * %f - space-padded day of month ( 1 .. 31)
/// 		  * %m - zero-padded month (01 .. 12)
/// 		  * %n - month (1 .. 12)
/// 		  * %o - space-padded month ( 1 .. 12)
/// 		  * %y - year without century (70)
/// 		  * %Y - year with century (1970)
/// 		  * %H - hour (00 .. 23)
/// 		  * %h - hour (00 .. 12)
/// 		  * %a - am/pm
/// 		  * %A - AM/PM
/// 		  * %M - minute (00 .. 59)
/// 		  * %S - second (00 .. 59)
/// 		  * %s - seconds and microseconds (equivalent to %S.%F)
/// 		  * %i - millisecond (000 .. 999)
/// 		  * %c - centisecond (0 .. 9)
/// 		  * %F - fractional seconds/microseconds (000000 - 999999)
/// 		  * %z - time zone differential in ISO 8601 format (Z or +NN.NN)
/// 		  * %Z - time zone differential in RFC format (GMT or +NNNN)
/// 		  * %% - percent sign
///
/// @param	timestampFormat	timestampFormat The formatting pattern. \returns the formatted timestamp as a string.
/// 		
/// @return	The timestamp string.
/// 		
/// @warning an invalid timestampFormat may crash windows apps.

RIGELCORE_API std::wstring rgGetTimestampString(const std::wstring& timestampFormat);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Variable arguments arguments to string
///
/// @param	format	Describes the format to use.
/// @param	...   	Variable arguments providing additional information.
///
/// @return	A std::wstring.

RIGELCORE_API std::wstring rgVAArgsToString(const wchar_t * format, ...);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	String replace
///
/// @param        	input	  	The input.
/// @param 		   	searchStr 	The search string.
/// @param 		   	replaceStr	The replace string.

RIGELCORE_API void rgStringReplace(std::wstring& input, const std::wstring& searchStr, const std::wstring& replaceStr);