#ifndef __RIGEL_STRING__
#define __RIGEL_STRING__
#pragma once

namespace rg
{
	/// @ingroup CoreClass
	/// @brief	Rigel framework wide string wrapper.
	///
	/// This class represents a Unicode string stored internally as `std::wstring`
	/// and provides convenient constructors, conversions and helpers to work with
	/// both narrow (`char*`, `std::string`) and wide (`wchar_t*`, `std::wstring`)
	/// character types.
	///
	/// Typical usage:
	/// @code
	/// rg::String a(L"Hello");
	/// rg::String b("World");
	/// rg::String c = a + L" " + b;
	///
	/// std::wstring ws = c;   // implicit conversion
	/// std::string  s  = c;   // implicit conversion
	/// @endcode
	class RIGELCORE_API String
	{
	public:
		/// @brief	Default constructor.
		///
		/// Constructs an empty string (`length() == 0`).
		String(void);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor.
		///
		/// Creates a deep copy of the given string.
		///
		/// @param	s	Source string to copy from.
		///
		/// @sa operator=(const String&)
		String(const String& s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move constructor.
		///
		/// Takes over the contents of @p s without allocating or copying.
		///
		/// @param	s	Source string to move from. After the call @p s is still a
		///             valid object, but its value is unspecified. The current
		///             implementation leaves it as an empty string.
		///
		/// @sa operator=(String&&)
		String(String&& s) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor from narrow C-string.
		///
		/// Initializes the object from a null-terminated narrow string.
		/// The encoding used for the conversion to wide characters is
		/// implementation-defined (typically current locale or UTF-8).
		///
		/// @param	s	Null-terminated C-string. Must not be @c nullptr.
		String(const char* s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor from wide C-string.
		///
		/// Initializes the object from a null-terminated wide string.
		///
		/// @param	s	Null-terminated wide C-string. Must not be @c nullptr.
		String(const wchar_t* s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor from std::string.
		///
		/// Initializes the object from a narrow string.
		/// The encoding used for the conversion to wide characters is
		/// implementation-defined (typically current locale or UTF-8).
		///
		/// @param	s	Source std::string.
		String(const std::string& s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor from std::wstring.
		///
		/// Initializes the object by copying the given wide string.
		///
		/// @param	s	Source std::wstring.
		String(const std::wstring& s);

		/// @brief	Destructor.
		///
		/// Releases any resources held by the string. All internal memory is
		/// automatically freed.
		~String(void);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator.
		///
		/// Replaces current contents with a copy of @p s.
		///
		/// @param	s	Source string to assign from.
		///
		/// @return	Reference to this object.
		String& operator=(const String& s) throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move assignment operator.
		///
		/// Replaces the current contents by taking over the contents of @p s
		/// without allocating or copying. Self-assignment is safe and leaves this
		/// object unchanged.
		///
		/// @param	s	Source string to move from. After the call @p s is still a
		///             valid object, but its value is unspecified. The current
		///             implementation leaves it as an empty string.
		///
		/// @return	Reference to this object.
		String& operator=(String&& s) noexcept;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment from narrow C-string.
		///
		/// Replaces current contents with the value represented by @p s.
		/// The encoding used for the conversion to wide characters is
		/// implementation-defined.
		///
		/// @param	s	Null-terminated narrow C-string. Must not be @c nullptr.
		///
		/// @return	Reference to this object.
		String& operator=(const char* s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment from wide C-string.
		///
		/// Replaces current contents with the value represented by @p s.
		///
		/// @param	s	Null-terminated wide C-string. Must not be @c nullptr.
		///
		/// @return	Reference to this object.
		String& operator=(const wchar_t* s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Appends another String.
		///
		/// Concatenates @p s to the end of this string.
		///
		/// @param	s	String to append.
		///
		/// @return	Reference to this object after modification.
		String& operator+=(const String& s);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Concatenation operator.
		///
		/// Returns a new string equal to the concatenation of this string
		/// and @p s. This object is not modified.
		///
		/// @param	s	String to append.
		///
		/// @return	New String containing the concatenation.
		String operator+(const String& s) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts to narrow C-string buffer.
		///
		/// Copies the contents of this string to a narrow C-string buffer, using
		/// an implementation-defined encoding.
		///
		/// @param[out]	dst   	Pointer to destination buffer where the converted
		///                     string will be stored.
		/// @param 	    maxLen	Maximum number of bytes (including the terminating
		///                     @c '\0') that can be written to @p dst. If @p maxLen
		///                     is negative, the exact number of bytes required by the
		///                     conversion is queried and used instead, so @p dst must
		///                     be large enough to hold the entire result. A @p maxLen
		///                     of @c 0 writes nothing.
		///
		/// @note	The resulting C-string in @p dst is null-terminated. If the
		///         conversion does not fit into @p maxLen bytes it fails and @p dst
		///         receives an empty string.
		void convert(char* dst, int maxLen = -1) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts to std::string.
		///
		/// Converts the internal wide string to a narrow @c std::string using an
		/// implementation-defined encoding.
		///
		/// @return	A std::string representing the current contents.
		std::string convert() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Implicit conversion to std::string.
		///
		/// Equivalent to calling convert().
		///
		/// @return	A std::string representing the current contents.
		operator std::string() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Implicit conversion to writable wide C-string.
		///
		/// Returns a non-const pointer to the underlying wide character buffer.
		/// This allows in-place modification, but any changes must keep the
		/// string null-terminated and valid.
		///
		/// @return	Pointer to the internal wide character data.
		///
		/// @warning	Modifying the returned buffer directly bypasses any internal
		/// 			invariants. Use with care.
		operator wchar_t* () throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Implicit conversion to const wide C-string.
		///
		/// Returns a pointer to the internal null-terminated wide character data.
		///
		/// @return	Pointer to constant wide character buffer.
		operator const wchar_t* () const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the internal wide C-string.
		///
		/// Convenience alias for the const casting operator.
		///
		/// @return	Pointer to the internal null-terminated wide character buffer.
		const wchar_t* c_str() const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Implicit conversion to std::wstring&.
		///
		/// Provides direct access to the internal @c std::wstring object.
		///
		/// @return	Reference to the internal std::wstring.
		///
		/// @warning	Modifying the returned std::wstring reference changes this
		/// 			String object directly.
		operator std::wstring& () throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Implicit conversion to const std::wstring&.
		///
		/// Provides read-only access to the internal @c std::wstring.
		///
		/// @return	Const reference to the internal std::wstring.
		operator const std::wstring& () const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality comparison with narrow C-string.
		///
		/// Compares this string with @p str for equality.
		///
		/// @param	str	Null-terminated narrow C-string.
		///
		/// @return	@c true if the contents are equal, otherwise @c false.
		bool operator==(const char* str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality comparison with wide C-string.
		///
		/// @param	str	Null-terminated wide C-string.
		///
		/// @return	@c true if the contents are equal, otherwise @c false.
		bool operator==(const wchar_t* str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality comparison with another String.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if both strings have identical contents, otherwise @c false.
		bool operator==(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality comparison with wide C-string.
		///
		/// @param	str	Null-terminated wide C-string.
		///
		/// @return	@c true if the contents are different, otherwise @c false.
		bool operator!=(const wchar_t* str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality comparison with another String.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if the contents are different, otherwise @c false.
		bool operator!=(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than comparison operator.
		///
		/// Performs a lexicographical comparison using the underlying wide string.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if this string is lexicographically less than @p str.
		bool operator<(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if this string is lexicographically greater than @p str.
		bool operator>(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than-or-equal comparison operator.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if this string is lexicographically less than or equal
		///         to @p str.
		bool operator<=(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator.
		///
		/// @param	str	String to compare with.
		///
		/// @return	@c true if this string is lexicographically greater than or equal
		///         to @p str.
		bool operator>=(const String& str) const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Indexing operator (read-only).
		///
		/// Returns the character at the specified position.
		///
		/// @param	idx	Zero-based index of the character to access. Must be less
		///             than @c length().
		///
		/// @return	The character at position @p idx.
		///
		/// @warning	No bounds-checking is guaranteed. Passing an invalid index
		/// 			results in undefined behavior.
		wchar_t operator[](size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Safe access to character at index.
		///
		/// Functionally similar to operator[] but intended to express bounds-checked
		/// access in the implementation.
		///
		/// @param	idx	Zero-based index of the character to access.
		///
		/// @return	The character at position @p idx.
		///
		/// @remark	Depending on implementation, this may perform range checking
		///         and assert or throw on out-of-range access.
		wchar_t at(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the length of the string.
		///
		/// @return	Number of characters stored in the string (excluding
		///         the terminating null).
		size_t length() const throw();



		bool empty() const throw();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Checks whether this string contains another string.
		///
		/// @param	other	Substring to search for.
		///
		/// @return	@c true if @p other occurs as a substring of this string,
		///         otherwise @c false.
		bool constains(const String& other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Serializes the string (save).
		///
		/// Serializes the string into the given archive.
		///
		/// @tparam	Archive	Type of the archive (e.g. Boost.Serialization archive).
		/// @param	ar	   	Archive to serialize to.
		/// @param	version	Version of the serialization format (if applicable).
		template <typename Archive>
		void save(Archive& ar, const uint  version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Deserializes the string (load).
		///
		/// Restores the string from the given archive.
		///
		/// @tparam	Archive	Type of the archive (e.g. Boost.Serialization archive).
		/// @param	ar	   	Archive to deserialize from.
		/// @param	version	Version of the serialization format (if applicable).
		template <typename Archive>
		void load(Archive& ar, const uint  version);

		/// @brief	Underlying wide string storage.
		///
		/// The entire content of the String is stored here.
		std::wstring m_data;
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality comparison between narrow C-string and String.
	///
	/// @param	s1	Null-terminated narrow C-string.
	/// @param	s2	String to compare with.
	///
	/// @return	@c true if the contents are equal, otherwise @c false.
	RIGELCORE_API bool operator==(const char* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality comparison between narrow C-string and String.
	///
	/// @param	s1	Null-terminated narrow C-string.
	/// @param	s2	String to compare with.
	///
	/// @return	@c true if the contents are different, otherwise @c false.
	RIGELCORE_API bool operator!=(const char* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality comparison between wide C-string and String.
	///
	/// @param	s1	Null-terminated wide C-string.
	/// @param	s2	String to compare with.
	///
	/// @return	@c true if the contents are equal, otherwise @c false.
	RIGELCORE_API bool operator==(const wchar_t* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality comparison between wide C-string and String.
	///
	/// @param	s1	Null-terminated wide C-string.
	/// @param	s2	String to compare with.
	///
	/// @return	@c true if the contents are different, otherwise @c false.
	RIGELCORE_API bool operator!=(const wchar_t* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream insertion operator for narrow streams.
	///
	/// Writes the string to a narrow output stream. The internal wide string is
	/// converted to a narrow representation using an implementation-defined encoding.
	///
	/// @param	os	Output stream.
	/// @param	str	String to output.
	///
	/// @return	Reference to @p os.
	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const String& str);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream insertion operator for wide streams.
	///
	/// Writes the internal wide character data directly to the given wide output
	/// stream.
	///
	/// @param	os	Wide output stream.
	/// @param	str	String to output.
	///
	/// @return	Reference to @p os.
	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const String& str);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator for narrow streams.
	///
	/// Reads a whitespace-delimited token from the given narrow input stream into
	/// the specified String.
	///
	/// @param	is 	Input stream.
	/// @param	str	String to read into.
	///
	/// @return	Reference to @p is.
	RIGELCORE_API std::istream& operator>>(std::istream& is, String& str);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream extraction operator for wide streams.
	///
	/// Reads a whitespace-delimited token from the given wide input stream into
	/// the specified String.
	///
	/// @param	is 	Wide input stream.
	/// @param	str	String to read into.
	///
	/// @return	Reference to @p is.
	RIGELCORE_API std::wistream& operator >> (std::wistream& is, String& str);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Concatenation operator for narrow C-string and String.
	///
	/// @param	s1	Left-hand side narrow C-string.
	/// @param	s2	Right-hand side String.
	///
	/// @return	New String containing the concatenation @c s1 + s2.
	RIGELCORE_API String operator+(const char* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Concatenation operator for wide C-string and String.
	///
	/// @param	s1	Left-hand side wide C-string.
	/// @param	s2	Right-hand side String.
	///
	/// @return	New String containing the concatenation @c s1 + s2.
	RIGELCORE_API String operator+(const wchar_t* s1, const String& s2);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Formatted string creation (wide format).
	///
	/// Creates a String using a @c printf-style wide format string and a
	/// variable argument list.
	///
	/// @param	lpszFmt	Wide format string (printf-style).
	/// @param	...	   	Variable arguments corresponding to @p lpszFmt.
	///
	/// @return	New String containing the formatted text.
	///
	/// @note	Behavior is undefined if the format string and arguments do not match.
	RIGELCORE_API String format(const wchar_t* lpszFmt, ...);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Formatted string creation (narrow format).
	///
	/// Creates a String using a @c printf-style narrow format string and a
	/// variable argument list.
	///
	/// @param	lpszFmt	Narrow format string (printf-style).
	/// @param	...	   	Variable arguments corresponding to @p lpszFmt.
	///
	/// @return	New String containing the formatted text.
	RIGELCORE_API String format(const char* lpszFmt, ...);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Returns a lowercase copy of the given string.
	///
	/// Converts all alphabetic characters to lowercase using the current locale
	/// or implementation-defined rules.
	///
	/// @param	s	Input string.
	///
	/// @return	New String with all characters converted to lowercase.
	RIGELCORE_API String makeLower(const String& s);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Returns an uppercase copy of the given string.
	///
	/// Converts all alphabetic characters to uppercase using the current locale
	/// or implementation-defined rules.
	///
	/// @param	s	Input string.
	///
	/// @return	New String with all characters converted to uppercase.
	RIGELCORE_API String makeUpper(const String& s);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Trims whitespace characters from the beginning of the string.
	///
	/// Removes leading whitespace characters (as defined by implementation)
	/// from @p s.
	///
	/// @param	s	Input string.
	///
	/// @return	New String with leading whitespace removed.
	RIGELCORE_API String trimFront(const String& s);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Trims whitespace characters from the end of the string.
	///
	/// Removes trailing whitespace characters (as defined by implementation)
	/// from @p s.
	///
	/// @param	s	Input string.
	///
	/// @return	New String with trailing whitespace removed.
	RIGELCORE_API String trimBack(const String& s);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Trims whitespace characters from both ends of the string.
	///
	/// Equivalent to calling @c trimFront(trimBack(s)).
	///
	/// @param	s	Input string.
	///
	/// @return	New String with both leading and trailing whitespace removed.
	RIGELCORE_API String trim(const String& s);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Replaces occurrences of a substring.
	///
	/// Replaces all occurrences of @p searchStr in @p s with @p replaceStr.
	/// The operation is performed in-place.
	///
	/// @param[in,out]	s		   	String to modify.
	/// @param		   	searchStr 	Substring to search for.
	/// @param		   	replaceStr	Replacement substring.
	RIGELCORE_API void replace(String& s, const String& searchStr, const String& replaceStr);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Splits a string into tokens.
	///
	/// Splits @p s using the specified @p delemeter substring and returns the
	/// list of tokens.
	///
	/// @param	s		   	Input string to split.
	/// @param	delemeter  	Substring used as a delimiter.
	/// @param	ignoreEmpty	If @c true, empty tokens are omitted from the result.
	/// @param	trim	   	If @c true, each token is trimmed (leading/trailing
	///                     whitespace removed) before being added to the result.
	///
	/// @return	Vector of tokens (each token as rg::String).
	RIGELCORE_API std::vector<String> splitString(const String& s, const String& delemeter, bool ignoreEmpty = false, bool trim = false);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Formatted string creation (wide format, rg namespace helper).
///
/// Convenience wrapper around @c rg::format(const wchar_t*, ...).
///
/// @param	lpszFmt	Wide format string (printf-style).
/// @param	...	   	Variable arguments corresponding to @p lpszFmt.
///
/// @return	New rg::String containing the formatted text.
RIGELCORE_API rg::String rgFormat(const wchar_t* lpszFmt, ...);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Formatted string creation (narrow format, rg namespace helper).
///
/// Convenience wrapper around @c rg::format(const char*, ...).
///
/// @param	lpszFmt	Narrow format string (printf-style).
/// @param	...	   	Variable arguments corresponding to @p lpszFmt.
///
/// @return	New rg::String containing the formatted text.
RIGELCORE_API rg::String rgFormat(const char* lpszFmt, ...);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Returns a lowercase copy of the given string (helper).
///
/// Equivalent to @c rg::makeLower().
///
/// @param	s	Input rg::String.
/// @return	Lowercase copy of @p s.
RIGELCORE_API rg::String rgMakeLower(const rg::String& s);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Returns an uppercase copy of the given string (helper).
///
/// Equivalent to @c rg::makeUpper().
///
/// @param	s	Input rg::String.
/// @return	Uppercase copy of @p s.
RIGELCORE_API rg::String rgMakeUpper(const rg::String& s);

#endif