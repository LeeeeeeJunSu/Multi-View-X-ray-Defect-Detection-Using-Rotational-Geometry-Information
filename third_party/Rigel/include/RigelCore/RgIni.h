#ifndef __RIGEL_INI_FILE__
#define __RIGEL_INI_FILE__




namespace rg
{
	/**
	 * @ingroup CoreClass
	* @brief The Ini class provides functionality to read and write INI files.
	*
	* This class allows manipulation of INI files, including setting a new file name,
	* reading and writing string values, working with string arrays, and accessing
	* primitive data types like integers, booleans, floats, doubles and data blocks.
	*/
	class RIGELCORE_API Ini
	{
	public:
		/**
		* @brief Default constructor for the Ini class.
		*/
		Ini();
		/**
		* @brief Constructor for the Ini class with a specified file path.
		*
		* @param lpPathName A wide-character string representing the file path.
		*/
		Ini(LPCWSTR lpPathName);

		/**
		* @brief Destructor for the Ini class.
		*/
		~Ini();

	public:
		/**
		* @brief Specify a new file name or path.
		*
		* This function allows the user to set or specify a new file name or path.
		*
		* @param lpPathName A wide-character string representing the new file name or path.
		*/
		void setPathName(LPCWSTR lpPathName); // Specify a new file name

											  /**
											  * @brief Retrieve the current file name or path.
											  *
											  * This const member function is used to get the current file name or path.
											  *
											  * @return An object of type rg::String representing the current file name or path.
											  */
		rg::String getPathName() const;

		//------------------------------------------------------------
		//			String Access
		//------------------------------------------------------------	

		/**
		* @brief Retrieve a string value from the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpDefault Default value to return if the key is not found.
		* @return A string value associated with the specified section and key.
		*/
		rg::String getString(LPCWSTR lpSection, LPCWSTR lpKey, LPCWSTR lpDefault = nullptr) const;

		/**
		* @brief Write a string value to the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpValue The string value to write.
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeString(LPCWSTR lpSection, LPCWSTR lpKey, LPCWSTR lpValue) const;

		/**
		* @brief Append a string to the value of a key in the INI file.
		*
		* This function appends a string to the existing value of the specified key in the specified section of the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpString The string to append to the existing value.
		* @return True if the operation is successful, false otherwise.
		*/
		bool appendString(LPCWSTR lpSection, LPCWSTR lpKey, LPCWSTR lpString) const;

		/**
		* @brief Retrieve a string array from the INI file.
		*
		* This function retrieves a string array from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpDelimiter The delimiter used to split the string into substrings (default is nullptr).
		* @param bTrimString Flag indicating whether to trim whitespace from each substring (default is true).
		* @return A vector of rg::String containing the substrings of the retrieved array.
		*/
		std::vector<rg::String> getArray(LPCWSTR lpSection, LPCWSTR lpKey, LPCWSTR lpDelimiter = nullptr, bool bTrimString = TRUE) const;

		/**
		* @brief Write a string array to the INI file.
		*
		* This function writes a string array to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param pArray The vector of rg::String to be written as a string array.
		* @param lpDelimiter The delimiter used to join the substrings (default is nullptr).
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeArray(LPCWSTR lpSection, LPCWSTR lpKey, const std::vector<rg::String>& pArray, LPCWSTR lpDelimiter = nullptr) const;


		//------------------------------------------------------------
		//			Primitive Data Type Access
		//------------------------------------------------------------
		/**
		* @brief Retrieve an integer value from the INI file.
		*
		* This function retrieves an integer value from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nDefault The default value to return if the key is not found.
		* @param nBase The numeric base for interpretation (default is 10).
		* @return The integer value associated with the specified section and key.
		*/
		int getInt(LPCWSTR lpSection, LPCWSTR lpKey, int nDefault = 0, int nBase = 10) const;

		/**
		* @brief Write an integer value to the INI file.
		*
		* This function writes an integer value to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nValue The integer value to write.
		* @param nBase The numeric base for representation (default is 10).
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeInt(LPCWSTR lpSection, LPCWSTR lpKey, int nValue, int nBase = 10) const;

		/**
		* @brief Increase an integer value in the INI file.
		*
		* This function increases the integer value associated with the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nIncrease The value by which to increase (default is 1).
		* @param nBase The numeric base for representation (default is 10).
		* @return True if the operation is successful, false otherwise.
		*/
		bool increaseInt(LPCWSTR lpSection, LPCWSTR lpKey, int nIncrease = 1, int nBase = 10) const;

		/**
		* @brief Retrieve an unsigned integer value from the INI file.
		*
		* This function retrieves an unsigned integer value from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nDefault The default value to return if the key is not found.
		* @param nBase The numeric base for interpretation (default is 10).
		* @return The unsigned integer value associated with the specified section and key.
		*/
		uint getUInt(LPCWSTR lpSection, LPCWSTR lpKey, uint nDefault = 0, int nBase = 10) const;

		/**
		* @brief Write an unsigned integer value to the INI file.
		*
		* This function writes an unsigned integer value to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nValue The unsigned integer value to write.
		* @param nBase The numeric base for representation (default is 10).
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeUInt(LPCWSTR lpSection, LPCWSTR lpKey, uint nValue, int nBase = 10) const;

		/**
		* @brief Increase an unsigned integer value in the INI file.
		*
		* This function increases the unsigned integer value associated with the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param nIncrease The value by which to increase (default is 1).
		* @param nBase The numeric base for representation (default is 10).
		* @return True if the operation is successful, false otherwise.
		*/
		bool increaseUInt(LPCWSTR lpSection, LPCWSTR lpKey, uint nIncrease = 1, int nBase = 10) const;




		/**
		* @brief Retrieve a boolean value from the INI file.
		*
		* This function retrieves a boolean value from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param bDefault The default value to return if the key is not found.
		* @return The boolean value associated with the specified section and key.
		*/
		bool getBool(LPCWSTR lpSection, LPCWSTR lpKey, bool bDefault = false) const;

		/**
		* @brief Write a boolean value to the INI file.
		*
		* This function writes a boolean value to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param bValue The boolean value to write.
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeBool(LPCWSTR lpSection, LPCWSTR lpKey, bool bValue) const;

		/**
		* @brief Invert a boolean value in the INI file.
		*
		* This function inverts the boolean value associated with the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @return True if the operation is successful, false otherwise.
		*/
		bool invertBool(LPCWSTR lpSection, LPCWSTR lpKey) const;

		/**
		* @brief Retrieve a floating-point value from the INI file.
		*
		* This function retrieves a floating-point value from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fDefault The default value to return if the key is not found.
		* @return The floating-point value associated with the specified section and key.
		*/
		float getFloat(LPCWSTR lpSection, LPCWSTR lpKey, float fDefault = 0.0f) const;

		/**
		* @brief Write a floating-point value to the INI file.
		*
		* This function writes a floating-point value to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fValue The floating-point value to write.
		* @param nPrecision The precision of the floating-point value (default is -1).
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeFloat(LPCWSTR lpSection, LPCWSTR lpKey, float fValue, int nPrecision = -1) const;

		/**
		* @brief Increase a floating-point value in the INI file.
		*
		* This function increases the floating-point value associated with the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fIncrease The value by which to increase.
		* @param nPrecision The precision of the floating-point value (default is -1).
		* @return True if the operation is successful, false otherwise.
		*/
		bool increaseFloat(LPCWSTR lpSection, LPCWSTR lpKey, float fIncrease, int nPrecision = -1) const;


		/**
		* @brief Retrieve a double-precision floating-point value from the INI file.
		*
		* This function retrieves a double-precision floating-point value from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fDefault The default value to return if the key is not found.
		* @return The double-precision floating-point value associated with the specified section and key.
		*/
		double getDouble(LPCWSTR lpSection, LPCWSTR lpKey, double fDefault = 0.0) const;

		/**
		* @brief Write a double-precision floating-point value to the INI file.
		*
		* This function writes a double-precision floating-point value to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fValue The double-precision floating-point value to write.
		* @param nPrecision The precision of the floating-point value (default is -1).
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeDouble(LPCWSTR lpSection, LPCWSTR lpKey, double fValue, int nPrecision = -1) const;

		/**
		* @brief Increase a double-precision floating-point value in the INI file.
		*
		* This function increases the double-precision floating-point value associated with the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param fIncrease The value by which to increase.
		* @param nPrecision The precision of the floating-point value (default is -1).
		* @return True if the operation is successful, false otherwise.
		*/
		bool increaseDouble(LPCWSTR lpSection, LPCWSTR lpKey, double fIncrease, int nPrecision = -1) const;

		/**
		* @brief Retrieve a wide character from the INI file.
		*
		* This function retrieves a wide character from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param cDefault The default value to return if the key is not found.
		* @return The wide character associated with the specified section and key.
		*/
		wchar_t getChar(LPCWSTR lpSection, LPCWSTR lpKey, wchar_t cDefault) const;

		/**
		* @brief Write a wide character to the INI file.
		*
		* This function writes a wide character to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param c The wide character to write.
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeChar(LPCWSTR lpSection, LPCWSTR lpKey, wchar_t c) const;




		//------------------------------------------------------------
		//			Section Access
		//------------------------------------------------------------

		/**
		* @brief Check if a section exists in the INI file.
		*
		* This function checks whether the specified section exists in the INI file.
		*
		* @param lpSection The section name to check.
		* @return True if the section exists, false otherwise.
		*/
		bool isSectionExist(LPCWSTR lpSection) const;

		/**
		* @brief Retrieve a vector of section names from the INI file.
		*
		* This function retrieves a vector containing all the section names present in the INI file.
		*
		* @return A vector of rg::String containing the section names.
		*/
		std::vector<rg::String> getSectionNames() const;

		/**
		* @brief Copy a section in the INI file.
		*
		* This function copies the contents of one section to another in the INI file.
		*
		* @param lpSrcSection The source section name.
		* @param lpDestSection The destination section name.
		* @param bFailIfExist Flag indicating whether to fail if the destination section already exists.
		* @return True if the operation is successful, false otherwise.
		*/
		bool copySection(LPCWSTR lpSrcSection, LPCWSTR lpDestSection, bool bFailIfExist) const;

		/**
		* @brief Move a section in the INI file.
		*
		* This function moves the contents of one section to another in the INI file.
		*
		* @param lpSrcSection The source section name.
		* @param lpDestSection The destination section name.
		* @param bFailIfExist Flag indicating whether to fail if the destination section already exists (default is true).
		* @return True if the operation is successful, false otherwise.
		*/
		bool moveSection(LPCWSTR lpSrcSection, LPCWSTR lpDestSection, bool bFailIfExist = true) const;

		/**
		* @brief Delete a section from the INI file.
		*
		* This function deletes the specified section from the INI file.
		*
		* @param lpSection The section name to delete.
		* @return True if the operation is successful, false otherwise.
		*/
		bool deleteSection(LPCWSTR lpSection) const;


		//------------------------------------------------------------
		//			Key Access
		//------------------------------------------------------------
		/**
		* @brief Check if a key exists in a section of the INI file.
		*
		* This function checks whether the specified key exists in the specified section of the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name to check.
		* @return True if the key exists, false otherwise.
		*/
		bool isKeyExist(LPCWSTR lpSection, LPCWSTR lpKey) const;

		/**
		* @brief Retrieve a vector of lines associated with a key in the INI file.
		*
		* This function retrieves a vector containing all the lines associated with the specified key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @return A vector of rg::String containing the lines associated with the key.
		*/
		std::vector<rg::String> getKeyLines(LPCWSTR lpSection) const;

		/**
		* @brief Retrieve a vector of key names from a section of the INI file.
		*
		* This function retrieves a vector containing all the key names present in the specified section of the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @return A vector of rg::String containing the key names.
		*/
		std::vector<rg::String> getKeyNames(LPCWSTR lpSection) const;

		/**
		* @brief Copy a key from one section to another in the INI file.
		*
		* This function copies the contents of one key to another in the INI file.
		*
		* @param lpSrcSection The source section name.
		* @param lpSrcKey The source key name.
		* @param lpDestSection The destination section name.
		* @param lpDestKey The destination key name.
		* @param bFailIfExist Flag indicating whether to fail if the destination key already exists.
		* @return True if the operation is successful, false otherwise.
		*/
		bool copyKey(LPCWSTR lpSrcSection, LPCWSTR lpSrcKey, LPCWSTR lpDestSection, LPCWSTR lpDestKey, bool bFailIfExist) const;

		/**
		* @brief Move a key from one section to another in the INI file.
		*
		* This function moves the contents of one key to another in the INI file.
		*
		* @param lpSrcSection The source section name.
		* @param lpSrcKey The source key name.
		* @param lpDestSection The destination section name.
		* @param lpDestKey The destination key name.
		* @param bFailIfExist Flag indicating whether to fail if the destination key already exists (default is true).
		* @return True if the operation is successful, false otherwise.
		*/
		bool moveKey(LPCWSTR lpSrcSection, LPCWSTR lpSrcKey, LPCWSTR lpDestSection, LPCWSTR lpDestKey, bool bFailIfExist = true) const;

		/**
		* @brief Delete a key from a section in the INI file.
		*
		* This function deletes the specified key from the specified section in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name to delete.
		* @return True if the operation is successful, false otherwise.
		*/
		bool deleteKey(LPCWSTR lpSection, LPCWSTR lpKey) const;





		//------------------------------------------------------------
		//    User-Defined Data Type & Data Block Access
		//------------------------------------------------------------
		/**
		* @brief Retrieve a data block from the INI file.
		*
		* This function retrieves a data block from the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpBuffer A pointer to the buffer that receives the data block.
		* @param dwBufSize The size of the buffer in bytes.
		* @param dwOffset The offset within the data block to start reading (default is 0).
		* @return The number of bytes read into the buffer. If the buffer is too small, returns the required size.
		*/
		ulong getDataBlock(LPCWSTR lpSection, LPCWSTR lpKey, LPVOID lpBuffer, ulong dwBufSize, ulong dwOffset = 0) const;

		/**
		* @brief Write a data block to the INI file.
		*
		* This function writes a data block to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpData A pointer to the data block to be written.
		* @param dwDataSize The size of the data block in bytes.
		* @return True if the operation is successful, false otherwise.
		*/
		bool writeDataBlock(LPCWSTR lpSection, LPCWSTR lpKey, LPCVOID lpData, ulong dwDataSize) const;

		/**
		* @brief Append a data block to the INI file.
		*
		* This function appends a data block to the specified section and key in the INI file.
		*
		* @param lpSection The section name in the INI file.
		* @param lpKey The key name within the section.
		* @param lpData A pointer to the data block to be appended.
		* @param dwDataSize The size of the data block in bytes.
		* @return True if the operation is successful, false otherwise.
		*/
		bool appendDataBlock(LPCWSTR lpSection, LPCWSTR lpKey, LPCVOID lpData, ulong dwDataSize) const;



		//------------------------------------------------------------
		//    Batch Writing Operations
		//------------------------------------------------------------

		/**
		* @brief Begin a batch write operation.
		*
		* This function initiates a batch write mode where multiple write operations
		* are accumulated in memory and written to the INI file at once when endBatchWrite
		* is called. This improves performance when making multiple writes.
		*/
		void beginBatchWrite() const;

		/**
		* @brief End a batch write operation and flush all accumulated writes.
		*
		* This function ends the batch write mode and writes all accumulated entries
		* to the INI file. Should be called after beginBatchWrite when all batch
		* operations are complete.
		*
		* @return True if all accumulated writes were successfully flushed to the file, false otherwise.
		*/
		bool endBatchWrite() const;

		/**
		* @brief Cancel a batch write operation without writing to the file.
		*
		* This function cancels the batch write mode and discards all accumulated
		* entries without writing them to the INI file.
		*/
		void cancelBatchWrite() const;

		/**
		* @brief RAII guard for batch write operations.
		*
		* This structure provides automatic batch write management using RAII (Resource
		* Acquisition Is Initialization) pattern. It calls beginBatchWrite in the constructor
		* and endBatchWrite in the destructor, ensuring proper cleanup even if exceptions occur.
		*/
		struct BatchWriteGuard {
			const rg::Ini& ini;
			BatchWriteGuard(const rg::Ini& ini) : ini(ini) { ini.beginBatchWrite(); }
			~BatchWriteGuard() { ini.endBatchWrite(); }
		};

		/**
		* @brief Create a BatchWriteGuard for automatic batch write management.
		*
		* This static function creates and returns a BatchWriteGuard object that
		* automatically manages the batch write lifecycle. The guard will call
		* beginBatchWrite immediately and endBatchWrite when it goes out of scope.
		*
		* @param ini The Ini object to perform batch writes on.
		* @return A BatchWriteGuard object that manages the batch write lifecycle.
		*/
		static BatchWriteGuard createBatchWriteGuard(const rg::Ini& ini) { return BatchWriteGuard(ini); }

	protected:
		/**
		* @brief Flush all accumulated batch entries to the INI file.
		*
		* This internal function writes all entries stored in the batch write buffer
		* to the actual INI file. It is called by endBatchWrite to persist the
		* accumulated changes.
		*
		* @return True if all batch entries were successfully written to the file, false otherwise.
		*/
		bool flushBatchEntries() const;

		//------------------------------------------------------------
		//    Member Data
		//------------------------------------------------------------
		LPWSTR m_pszPathName; // Stores path of the associated ini file

		struct BatchEntry {
			BatchEntry() {}
			BatchEntry(const rg::String& section, const rg::String& key, const rg::String& value)
				: m_section(section), m_key(key), m_value(value)
			{
			}
			rg::String m_section;
			rg::String m_key;
			rg::String m_value;
		};
		mutable std::vector<BatchEntry> m_batchEntries; // Stores the batch write entries
		mutable bool m_bInBatchWrite = false; // Indicates whether batch writing is in progress
	};
}



#endif