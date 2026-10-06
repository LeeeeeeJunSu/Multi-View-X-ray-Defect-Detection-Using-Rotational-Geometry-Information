#ifndef __RIGEL_BUFFERED_IMAGE_OBJECT__
#define __RIGEL_BUFFERED_IMAGE_OBJECT__

///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgBufferedImage.h

#pragma once
#include "RgImageBase.h"





namespace rg
{
	class Stream;

	struct MemoryManager;
	
	/// @ingroup CoreClass
	///	@brief	Representing an image object that is allocated physical memory based on the header information included in ImageBase.
	///			Physical memory is selectable among Host/Gpu and can have various image pixel formats defined in the rg::ImageFormat enumerator.
	///			It supports the conversion function between physical coordinates and pixel indices as it has the ImageBase class as a parent object.
	///		
	///	@tparam		Dim		Image Dimension
	///	@sa		rg::ImageBase
	 	
	template <uint Dim>
	class RIGELCORE_API BufferedImage : public ImageBase<Dim>
	{
	public:
		using Self = BufferedImage; ///< The self
		using SuperClass = ImageBase<Dim>;  ///< The super class
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer

	public:
		using IndexType = typename SuperClass::IndexType;   ///< Type of the index
		using ImageRegionType = typename SuperClass::ImageRegionType; ///< Type of the image region
		using ContinuousIndexType = typename SuperClass::ContinuousIndexType;   ///< Type of the continuous index
		using VectorType = typename SuperClass::VectorType; ///< Type of the vector
		using PointType = typename SuperClass::PointType;   ///< Type of the point
		using SizeType = typename SuperClass::SizeType; ///< Type of the size
		using OffsetType = typename SuperClass::OffsetType; ///< Type of the offset
		using DirectionType = typename SuperClass::DirectionType;   ///< Type of the direction
		using HomogeneousMatrixType = typename SuperClass::HomogeneousMatrixType;   ///< Type of the homogeneous matrix

	public:
		using OffsetTableType = Offset<OffsetValueType, Dim + 1>;   ///< Type of the offset table
		using SliceType = rg::BufferedImage<ImageBase<Dim>::SliceDimension>;	///< Type of the slice
		using SliceTypePtr = std::shared_ptr<rg::BufferedImage<ImageBase<Dim>::SliceDimension>>;	///< The slice type pointer
		
	public:
		/// @brief	Destructor
		virtual ~BufferedImage();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates this object
		///
		/// @param	size		The size.
		/// @param	fillZero	(Optional) True to fill zero.

		void create(const SizeType& size, bool fillZero = true);


		/// @brief	Clean up
		void cleanUp();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is allocated.
		///
		/// @return	True if it succeeds, false if it fails.

		bool allocated() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a header. 
		/// 		No memory space is allocated. When using externally allocated memory, after creating only 
		/// 		the header through this function, you can specify the memory address through the rg::Image::setDataPtr function.
		/// 		However, when designating an external memory, the structure of the memory area must be accurately transmitted. 
		/// 		For example, if there is padding at the end of each row, this information should be passed to strideTable.
		/// 		
		///
		/// @param	size	   	The size.
		/// @param	strideTable	The stride table.
		/// 					
		/// @sa @ref CoreRgImage "Rigel Image"

		void createHeader(const SizeType& size, const OffsetTableType& strideTable);		

		///-------------------------------------------------------------------------------------------------
		/// @brief		Test if two objects are equal
		///
		/// @param			val	   	The value.
		/// @param 		   	compare	The compare.
		///
		/// @return	True if it succeeds, false if it fails.

		virtual bool equalBase(Self* val, RgCompareConstants compare) const = 0;
		

	public:
		__declspec(property(get = getStrideTable))	const OffsetTableType&	StrideTable;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stride table in Byte Unit 
		/// 		Images have padding space for various reasons other than the space to store pixel data. 
		/// 		The Rigel Image object has a StrideTable to represent it.
		/// 		The dimension of StrideTable is expressed as a length in bytes and has data of one dimension higher than that of the image.
		///
		/// @return	The stride table.
		/// 		
		/// @image html "Core1.1_Image-Stride2.png" "Stride Table of 2,3 Dimenaional Image" width = 80%
		/// @image latex "Core1.1_Image-Stride2.png" "Stride Table of 2,3 Dimenaional Image"  width=0.8\textwidth
		/// 	   
		/// @sa @ref CoreRgImage "Rigel Image"

		const OffsetTableType& getStrideTable() const;


		__declspec(property(get = getOffsetTable))	const OffsetTableType&	OffsetTable;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets offset table in pixels without considering padding
		/// 		Used internally to compute the linearized index.
		///
		/// @return	The offset table.

		const OffsetTableType& getOffsetTable() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets padding size in bytes.
		///
		/// @param	dim	The dim.
		///
		/// @return	The padding size.

		size_t getPaddingSize(uint dim) const;	

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the memory address distance to Index in bytes.
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The calculated offset.

		OffsetValueType computeOffset(const IndexType& idx) const;	// Index 까지의 메모리 주소 거리를 Byte 단위로 리턴

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculates the linearized index
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The calculated linearized index.

		OffsetValueType computeLinearizedIndex(const IndexType& idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Calculates the index
		///
		/// @param	linearizedIndex	Zero-based index of the linearized.
		///
		/// @return	The calculated index.

		IndexType computeIndex(OffsetValueType linearizedIndex) const;

	public:

		__declspec(property(get = getMemType))	RgMemType	MemType;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets memory type (GPU or Host)
		///
		/// @return	The memory type.

		RgMemType	getMemType() const;



		__declspec(property(get = getDeviceID))	uint	DeviceID;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets device identifier
		///
		/// @return	The device identifier.

		uint		getDeviceID() const;



		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets buffered memory size
		///
		/// @return	The buffered memory size.

		size_t		getBufferedMemorySize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets bytes per pixel
		///
		/// @return	The bytes per pixel.

		size_t		getBytesPerPixel() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets number of pixels
		///
		/// @return	The number of pixels.

		unsigned long long getNumberOfPixels() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Indicates ownership of the memory address space. Only the owning object can delete an object when there are no more references to it.
		/// 		If you directly create an image on this object, the object takes ownership. However, you do not have ownership in the following cases:
		/// 		
		/// 			1. The ROI object has no ownership. In this case, ownership is held by the parent object.
		///				2. If you use an image object by creating only the header and designating external memory, you do not have ownership.Externally allocated memory is responsible for externally freeing it.
		///
		/// @return	True if ownership, false if not.

		bool		hasOwnership() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets image region
		///
		/// @return	The image region.

		ImageRegionType getImageRegion() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image dimensions
		///
		/// @return	The dimensions.

		uint		getDimensions() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets image format
		///
		/// @return	The image format.

		ImageFormat getImageFormat() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns the memory address pointing to the image pixel data. 
		/// 		If memory is not yet allocated, null is returned.
		/// 		This address may be an address in GPU space depending on the memory type. In this case, direct access will cause the program to crash.
		///
		/// @return	the pointer to the pixel data

		const void* getPointer() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	It returns the memory address pointing to the image pixel data. 
		/// 		If memory is not yet allocated, null is returned.
		/// 		This address may be an address in GPU space depending on the memory type. In this case, direct access will cause the program to crash.
		///
		/// @return	the pointer to the pixel data

		void*		getPointer();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets image information
		///
		/// @return	The image information.

		typename ImageInfo<Dim>::Pointer getImageInfo() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given pointer. Copies pixel data into this image object from memory at the address specified by the pointer. The memory of the address pointed to by the pointer must be greater than or equal to the size of the image object data.
		///
		/// @param	ptr	The pointer.
		/// @sa @ref CorePixelAccess "Pixel Access"

		void uploadBase(const void* ptr, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given ptr. Copies the pixel data of the image object into memory at the address specified by the pointer. The memory of the address pointed to by the pointer must be greater than or equal to the size of the image object data.
		///
		/// @param	ptr	The pointer.
		/// @sa @ref CorePixelAccess "Pixel Access"

		void downloadBase(void* ptr, Stream* s = nullptr) const;


		/// @brief	Zeroes this object
		virtual void zero(rg::Stream* s = nullptr) = 0;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads the given file. Loads a file in the headerless raw image format.
		///
		/// @param	filename	Filename of the file.
		/// @param	...			Variable arguments providing additional information.

		void load(LPCWSTR filename, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves the given file. Save as headerless raw image format file format.
		///
		/// @param	filename	Filename of the file.
		/// @param	...			Variable arguments providing additional information.

		void save(LPCWSTR filename, ...);

	protected:
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	support serialization

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version);



		void saveT(LPCWSTR filename) const;
		void loadT(LPCWSTR filename);
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates roi base
		/// 		This function does not create any new memory, so it runs very fast.
		/// 		A pointer to the BufferedImage object is returned, and if you need a concrete class object, use the createRoi function on the concrete class object.
		///
		/// @param	rgn				The region.
		/// @param	cropIfNeeded	(Optional) True if crop if needed.
		///
		/// @return	The new roi base.

		virtual Pointer createRoiBase(const ImageRegionType& rgn, bool cropIfNeeded = false) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates roi base
		/// 		This function does not create any new memory, so it runs very fast.
		/// 		A pointer to the BufferedImage object is returned, and if you need a concrete class object, use the createRoi function on the concrete class object.
		///
		/// @param	idx				Zero-based index of the.
		/// @param	size			The size.
		/// @param	cropIfNeeded	(Optional) True if crop if needed.
		///
		/// @return	The new roi base.

		virtual Pointer createRoiBase(const IndexType& idx, const SizeType& size, bool cropIfNeeded = false) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates slice base
		/// 		Creates a one-dimensional lower image object and returns a pointer. Instead of creating new memory, it creates and returns an object that designates the internal memory that has already been allocated, so it is performed very quickly.
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The new slice base.

		virtual SliceTypePtr createSliceBase(uint idx) = 0;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the base described by method
		///
		/// @param	method	(Optional) The method.
		///
		/// @return	A Pointer.

		virtual Pointer copyBase(RgCopyConstants method = RgCopyPixels) const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the base of
		///
		/// @param	obj   	The object.
		/// @param	method	(Optional) The method.

		void copyBaseOf(const Self* obj, RgCopyConstants method = RgCopyPixels, rg::Stream* stream = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast from
		///
		/// @param        	src	If non-null, source for the.

		void castFrom(Self* src);


	protected:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor. 
		/// 		Can only be created through inherited objects
		///
		/// @param	fmt	   	Describes the format to use.
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device ID.

		BufferedImage(ImageFormat fmt, RgMemType MemType, uint DevID);
		

	protected:
		MemoryManager* const m_Manager; ///< The manager
		RgMemType	m_MemType;			///< Type of the memory
		OffsetTableType	m_StrideTable;  ///< The stride table
		OffsetTableType	m_OffsetTable;  ///< Used internally to compute the linearized index.
		uint m_DeviceID;				///< Identifier for the device
		
		bool m_HasOwnership;			///< True if this object has ownership
		const uint BytesPerPixel;		///< The bytes per pixel
		ImageFormat m_ImageFormat;		///< The image format
		void *m_Data;					///< The data
	};



	/// @ingroup CoreTypedef
	/// @brief The 2 dimensional buffered image pointer
	using BufferedImage2Ptr = BufferedImage<2>::Pointer;	

	/// @ingroup CoreTypedef
	/// @brief The 2 dimensional buffered image pointer
	using BufferedImage3Ptr = BufferedImage<3>::Pointer;	
}


rgRegisterSerializableClass(rg::BufferedImage<1>, rg::ImageBase<1>, 0);
rgRegisterSerializableClass(rg::BufferedImage<2>, rg::ImageBase<2>, 0);
rgRegisterSerializableClass(rg::BufferedImage<3>, rg::ImageBase<3>, 0);

#endif