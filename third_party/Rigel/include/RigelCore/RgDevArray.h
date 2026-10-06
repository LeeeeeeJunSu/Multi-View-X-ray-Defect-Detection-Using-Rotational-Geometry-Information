#pragma once



namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A DevArray api.
	/// 		Array template class allocable to GPU or host memory
	/// 		You can create an object on a specific GPU by assigning a device ID.
	/// 		
	template <typename T>
	class RIGELCORE_API DevArray 
	{
	public:
		using DataType = T;						///< Type of the data
		using Self = DevArray;					///< The self
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(DevArray);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	memType	Type of the memory.
		/// @param	devID  	Identifier for the GPU.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType memType, int devID) { return Pointer(new Self(memType, devID)); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	memType	Type of the memory.
		/// @param	size   	The size.
		/// @param	devID  	Identifier for the GPU.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType memType, size_t size, int devID, bool fillZero = true) { return Pointer(new Self(memType, size, devID, fillZero)); }

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		DevArray(const DevArray& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	memType	Type of the memory.
		/// @param	devID  	Identifier for the GPU.

		DevArray(RgMemType memType, int devID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	memType 	Type of the memory.
		/// @param	size		The size.
		/// @param	devID   	Identifier for the GPU.
		/// @param	fillZero	(Optional) True to fill zero.

		DevArray(RgMemType memType, size_t size, int devID, bool fillZero = true);

		/// @brief	Destructor
		~DevArray();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the array.
		///
		/// @return	The indexed value.

		DataType operator[](size_t idx) const { return getData(idx); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		DevArray<T>& operator=(const Self& rhs);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets memory type
		///
		/// @return	The memory type.

		RgMemType getMemType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets device identifier
		///
		/// @return	The device identifier.

		uint getDeviceID() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.

		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Resizes the given size
		///
		/// @param	sz			The size.
		/// @param	fillZero	(Optional) True to fill zero.

		void resize(size_t sz, bool fillZero = true);

		/// @brief	Clears this object to its initial state
		void clear();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Allocated this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool allocated() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		void fill(T val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this const Self* is considered equal to another
		///
		/// @param	other	The constant self* to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(const Self* other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		void copyOf(const Self* other);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		DataType* getDataPtr() { return m_data; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		const DataType* getDataPtr() const { return m_data; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a data
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The data.

		DataType getData(size_t idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a data
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value.

		void setData(size_t idx, const DataType& val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given value
		///
		/// @param	val	The value.

		void upload(const DataType* val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given val
		///
		/// @param	val	The value.

		void download(const DataType* val) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads this object
		///
		/// @return	A std::vector&lt;DataType&gt;

		std::vector<DataType> download() const;


		
	private:
		MemoryManager* const m_manager; 
		RgMemType	m_memType;  
		int			m_deviceID; 
		size_t		m_size; 
		DataType*	m_data; 
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @tparam	T	Generic type parameter for device array.
	/// @param	lhs	The left hand side.
	/// @param	rhs	The right hand side.
	///
	/// @return	The result of the operation.

	template <typename T>
	inline bool operator==(const DevArray<T>& lhs, const DevArray<T>& rhs)
	{return lhs.equals(&rhs);}  

	///-------------------------------------------------------------------------------------------------
	///  @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @tparam	T	Generic type parameter for device array.
	/// @param	lhs	The left hand side.
	/// @param	rhs	The right hand side.
	///
	/// @return	The result of the operation.

	template <typename T>
	inline bool operator!=(const DevArray<T>& lhs, const DevArray<T>& rhs)
	{return !lhs.equals(&rhs);	}   



	template<typename T>
	std::ostream & operator<<(std::ostream & os, const DevArray<typename T> & arr)  
	{
		os << "Size : " << arr.size() << std::endl;
		os << "MemType : " << arr.getMemType() << std::endl;
		os << "DeviceID : " << arr.getDeviceID() << std::endl;

		if (0 != arr.size())
		{
			const auto datas = arr.download();
			for (auto i = 0; i < datas.size(); i++)
				os << i << " : " << datas[i] << std::endl;
		}
		return os;
	}

	template<typename T>	
	std::wostream & operator<<(std::wostream & os, const DevArray<typename T> & arr)
	{
		os << L"Size : " << arr.size() << std::endl;
		os << L"MemType : " << arr.getMemType() << std::endl;
		os << L"DeviceID : " << arr.getDeviceID() << std::endl;

		if (0 != arr.size())
		{
			const auto datas = arr.download();
			for (auto i = 0; i < datas.size(); i++)
				os << i << L" : " << datas[i] << std::endl;
		}
		return os;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Converts this object to an image
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of image
	/// @param			arr		  	The array.
	/// @param 		   	sz		  	The size to convert.
	/// @param 		   	src_offset	Source offset.
	/// @param 		   	deepCopy  	True to deep copy.
	///
	/// @return	The given data converted to an image.

	template <typename T, uint Dim>
	typename Image<T, Dim>::Pointer convertToImage(DevArray<T>* arr, const Size<uint, Dim>& sz, size_t src_offset, bool deepCopy)
	{
		if (arr->size() < src_offset + (size_t)sz.getArea())
			rgGenericExceptionMacro(RuntimeError, L"Requested size is too large to create image");

		// Image with no padding space
		typename Image<T, Dim>::OffsetTableType strideTable;
		strideTable[0] = sizeof(T);
		for(uint i = 1 ; i <= Dim ; i++)
			strideTable[i] = strideTable[i - 1] * sz[i - 1];


		typename Image<T, Dim>::Pointer img = Image<T, Dim>::New(arr->getMemType(), arr->getDeviceID());
		if (false == deepCopy)
		{
			img->createHeader(sz, strideTable);
			img->setDataPtr(arr->getDataPtr() + src_offset);
		}
		else
		{
			auto temp_img = convertToImage(arr, sz, src_offset, false);
			img->create(sz, false);
			img->copyOf(temp_img);
		}
		return img;
	}

}
