#ifndef __RIGEL_IMAGE_OBJECT__
#define __RIGEL_IMAGE_OBJECT__

///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImage.h

#pragma once
#include "RgBufferedImage.h"
#include "RgVectorTypes.hpp"



namespace rg
{

	template <typename T, uint Dim>	class ImageTexture;


	/// @ingroup CoreClass
	/// @brief	It is a basic image object used in Rigel and supports multiple formats and multiple dimensions.
	/// 		It supports the conversion function between physical coordinates and pixel indices as it has the ImageBase class as a parent object.
	///
	/// @tparam	T  	Generic type parameter for image.
	/// @tparam	Dim	Dimension of image.
	/// @sa rg::ImageBase
	/// @sa rg::BufferedImage
	template <typename T, uint Dim>
	class RIGELCORE_API Image : public BufferedImage<Dim>
	{
	public:
		using PixelType = T;								///< Type of the pixel
		using Self = Image;									///< The self
		using Pointer = std::shared_ptr<Self>;				///< The pointer
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer
		using SuperClass = BufferedImage<Dim>;				///< The super class
		static const uint Dimension = Dim;					///< The dimension

	public:
		using IndexType = typename SuperClass::IndexType;						///< Type of the index
		using ContinuousIndexType = typename SuperClass::ContinuousIndexType;   ///< Type of the continuous index
		using VectorType = typename SuperClass::VectorType;						///< Type of the vector
		using PointType = typename SuperClass::PointType;						///< Type of the point
		using SizeType = typename SuperClass::SizeType;							///< Type of the size
		using OffsetType = typename SuperClass::OffsetType;						///< Type of the offset
		using DirectionType = typename SuperClass::DirectionType;				///< Type of the direction
		using HomogeneousMatrixType = typename SuperClass::HomogeneousMatrixType;   ///< Type of the homogeneous matrix

	public:
		using ImageRegionType = typename SuperClass::ImageRegionType;   ///< Type of the image region
		using OffsetTableType = typename SuperClass::OffsetTableType;   ///< Type of the offset table

		using SliceType = rg::Image<T, ImageBase<Dim>::SliceDimension>; ///< Type of the slice
		using SliceTypePtr = std::shared_ptr<rg::Image<T, ImageBase<Dim>::SliceDimension>>; ///< The slice type pointer
		
		using ImageInfoType = ImageInfo<Dim>;   ///< Type of the image information
		using ImageInfoPointer = typename ImageInfo<Dim>::Pointer;  ///< The image information pointer

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	(Optional) Identifier for the device.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, int DevID = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object
		///
		/// @param	MemType	Type of the memory.
		/// @param	size   	The size.
		/// @param	DevID  	(Optional) Identifier for the device.
		/// @param	data   	(Optional) The data.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, const SizeType& size, int DevID = 0, const T* data = nullptr, bool fillZero = true);



		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object
		///
		/// @param	MemType 	Type of the memory.
		/// @param	imgInfo 	Information describing the image.
		/// @param	DevID   	(Optional) Identifier for the device.
		/// @param	fillZero	(Optional) True to fill zero. 
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, const ImageInfoPointer imgInfo, int DevID = 0, bool fillZero = true);



		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object
		///
		/// @param	MemType 	Type of the memory.
		/// @param	imgInfo 	Information describing the image.
		/// @param	DevID   	(Optional) Identifier for the device.
		/// @param	fillZero	(Optional) True to fill zero. 
		///
		/// @return	A Pointer.
		static Pointer New(RgMemType MemType, const ImageInfoType* imgInfo, int DevID = 0, bool fillZero = true);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro

		rgClassNameMacro(Image);


	public:
		/// @brief	Destructor
		virtual ~Image();

	public:
		
		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a copy of this object and returns a pointer to the parent object.
		///
		/// @param	method	(Optional) 	RgCopyPixels : When copying, it also copies the pixel data of the image.
		///								RgCopyNoPixels : Only physical information and image size information are copied except for the pixel data of the image.
		typename BufferedImage<Dim>::Pointer copyBase(RgCopyConstants method = RgCopyPixels) const override
		{
			return copy(method);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates and returns a copy of this object.
		///
		/// @param	method	(Optional) The method.
		///
		/// @return	A Pointer.

		Pointer copy(RgCopyConstants method = RgCopyPixels) const;



		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates and returns a copy of this object.
		///
		/// @param	method	(Optional) The method.
		///
		/// @return	A Pointer.

		Pointer copy(RgMemType memType, int devID, RgCopyConstants method = RgCopyPixels) const;






		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the rhs given as an argument to this object.
		///
		/// @param	rhs   	The right hand side.
		/// @param	method	(Optional) The method.

		void copyOf(const Pointer rhs, RgCopyConstants method = RgCopyPixels, rg::Stream* stream = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the rhs given as an argument to this object.
		///
		/// @param	rhs   	The right hand side.
		/// @param	method	(Optional) The method.

		void copyOf(const Self* rhs, RgCopyConstants method = RgCopyPixels, rg::Stream* stream = nullptr);




		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert to another type of image object.
		///
		/// @return	Image object created as T2 type
		template <typename T2>
		typename Image<T2, Dim>::Pointer cast()
		{
			typename Image<T2, Dim>::Pointer newImg = Image<T2, Dim>::New(SuperClass::getMemType(), SuperClass::getImageInfo(), SuperClass::getDeviceID());
			newImg->castFrom(this);
			return newImg;
		}


		///-------------------------------------------------------------------------------------------------
		/// @brief	현재 이미지와 동일한 속성(메타데이터, 메모리 타입, 장치 ID)을 가진 새로운 이미지 객체를 생성합니다.
		/// 		픽셀 데이터는 복사되지 않으며, fillZero 옵션에 따라 0으로 초기화됩니다.
		///
		/// @param	fillZero	(Optional) True일 경우 메모리를 0으로 초기화합니다.
		///
		/// @return	새로 생성된 이미지 객체의 포인터.

		Pointer createNew(bool fillZero = true) const
		{
			return New(this->getMemType(), this->getImageInfo(), this->getDeviceID(), fillZero);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	현재 이미지의 메타데이터를 기반으로 하되, 지정된 메모리 타입과 장치 ID를 사용하는 새로운 이미지 객체를 생성합니다.
		///
		/// @param	memType 	생성할 이미지의 메모리 타입 (예: RgMemHost, RgMemCuda 등).
		/// @param	devID   	(Optional) 장치 ID. -1일 경우 현재 이미지의 장치 ID를 그대로 사용합니다.
		/// @param	fillZero	(Optional) True일 경우 메모리를 0으로 초기화합니다.
		///
		/// @return	새로 생성된 이미지 객체의 포인터.

		Pointer createNew(RgMemType memType, int devID = -1, bool fillZero = true) const
		{
			int targetDev = (devID == -1) ? this->getDeviceID() : devID;
			return New(memType, this->getImageInfo(), targetDev, fillZero);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	현재 이미지의 메타데이터를 기반으로 하되, 픽셀 타입만 변경하여 새로운 이미지 객체를 생성합니다.
		/// 		(예: unsigned short 이미지를 기반으로 float 이미지 생성)
		///
		/// @tparam	T2			새로 생성할 이미지의 픽셀 타입.
		/// @param	fillZero	(Optional) True일 경우 메모리를 0으로 초기화합니다.
		///
		/// @return	변경된 픽셀 타입을 가진 새로운 이미지 객체의 포인터.

		template <typename T2>
		typename Image<T2, Dim>::Pointer createNew(bool fillZero = true) const
		{
			return Image<T2, Dim>::New(this->getMemType(), this->getImageInfo(), this->getDeviceID(), fillZero);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	현재 이미지의 메타데이터를 기반으로 하되, 픽셀 타입과 메모리 타입(및 장치 ID)을 모두 변경하여 새로운 이미지 객체를 생성합니다.
		///
		/// @tparam	T2			새로 생성할 이미지의 픽셀 타입.
		/// @param	memType 	생성할 이미지의 메모리 타입.
		/// @param	devID   	(Optional) 장치 ID. -1일 경우 현재 이미지의 장치 ID를 그대로 사용합니다.
		/// @param	fillZero	(Optional) True일 경우 메모리를 0으로 초기화합니다.
		///
		/// @return	변경된 속성을 가진 새로운 이미지 객체의 포인터.

		template <typename T2>
		typename Image<T2, Dim>::Pointer createNew(RgMemType memType, int devID = -1, bool fillZero = true) const
		{
			int targetDev = (devID == -1) ? this->getDeviceID() : devID;
			return Image<T2, Dim>::New(memType, this->getImageInfo(), targetDev, fillZero);
		}


	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		T* getDataPtr();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		const T* getDataPtr() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	Null if it fails, else the data pointer.

		T* getDataPtr(const IndexType& idx);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	Null if it fails, else the data pointer.

		const T* getDataPtr(const IndexType& idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets data pointer
		///
		/// @param        	ptr	The pointer.

		void setDataPtr(T* ptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a pixel
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The pixel.

		T getPixel(const IndexType& idx) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a pixel
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value.

		void setPixel(const IndexType& idx, const T& val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a roi
		///
		/// @param	rgn				The region.
		/// @param	cropIfNeeded	(Optional) True if crop if needed.
		///
		/// @return	The new roi.

		Pointer createRoi(const ImageRegionType& rgn, bool cropIfNeeded = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a roi
		///
		/// @param	idx				Zero-based index of the.
		/// @param	size			The size.
		/// @param	cropIfNeeded	(Optional) True if crop if needed.
		///
		/// @return	The new roi.

		Pointer createRoi(const IndexType& idx, const SizeType& size, bool cropIfNeeded = false);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a slice
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The new slice.

		SliceTypePtr createSlice(uint idx);

	public:
		typename SuperClass::Pointer createRoiBase(const ImageRegionType& rgn, bool cropIfNeeded = false) override
		{return createRoi(rgn, cropIfNeeded);	}   
		typename SuperClass::Pointer createRoiBase(const IndexType& idx, const SizeType& size, bool cropIfNeeded = false) override
		{return createRoi(idx, size, cropIfNeeded);	}   
		typename SuperClass::SliceTypePtr createSliceBase(uint idx) override
		{return createSlice(idx);}  


	public:
		/// @brief	Zeroes this object
		void zero(rg::Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.

		void fill(const T& val, rg::Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Uploads the given pointer. Copies pixel data into this image object from memory at the address specified by the pointer. The memory of the address pointed to by the pointer must be greater than or equal to the size of the image object data.
		///
		/// @param	ptr	The pointer.

		void upload(const T* ptr, Stream* s = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given ptr. Copies the pixel data of the image object into memory at the address specified by the pointer. The memory of the address pointed to by the pointer must be greater than or equal to the size of the image object data.
		///
		/// @param        	ptr	The pointer.

		void download(T* ptr, Stream* s = nullptr) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads the given buffer. Copies the pixel data of the image object into vector
		/// 		If the size of the vector is small, reallocation is made.
		///
		/// @param        	buffer	The buffer.

		void download(std::vector<T>& buffer) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Downloads this object. Creates a new vector object, copies the pixel data of this image into a vector, and returns it.
		///
		/// @return	A std::vector&lt;T&gt;

		std::vector<T> download() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if two SuperClass* objects are considered equal
		///
		/// @param	val	   	The pointer to the object to be compared
		/// @param 	compare	The compare method.
		///
		/// @return	True if it succeeds, false if it fails.

		bool equalBase(SuperClass* val, RgCompareConstants compare) const override	{return equals(static_cast<Self*>(val), compare);}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if two Self* objects are considered equal
		///
		/// @param val	   	The pointer to the object to be compared
		/// @param compare	Rg compare constants to be compared.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(Self* val, RgCompareConstants compare) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if two Pointer objects are considered equal
		///
		/// @param	val	   		The pointer to the object to be compared
		/// @param	compare	Rg compare constants to be compared.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(Pointer val, RgCompareConstants compare) const { return equals(val.get(), compare); };


	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads the given file. Loads a file in the headerless raw image format.
		/// 		This function supports formatted strings, similar to printf, where you can use directives like %d, %f, etc. Additionally, it supports a special directive $s, which is replaced with size information. For example, if you use "c:\img_%s.raw" with an image size of 100x200, it will be replaced with "c:\img_100x200.raw
		///
		/// @param	filename	Filename of the file.
		/// @param	...			Variable arguments providing additional information.

		void load(LPCWSTR filename, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves the given file. Save as headerless raw image format file format.
		/// 		This function supports formatted strings, similar to printf, where you can use directives like %d, %f, etc. Additionally, it supports a special directive $s, which is replaced with size information. For example, if you use "c:\img_%s.raw" with an image size of 100x200, it will be replaced with "c:\img_100x200.raw
		///
		/// @param	filename	Filename of the file.
		/// @param	...			Variable arguments providing additional information.

		void save(LPCWSTR filename, ...) const;
		
	protected:
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	suppoert serialization

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	suppoert serialization
		template <typename Archive>
		void load(Archive& archive, const uint version);

		///-------------------------------------------------------------------------------------------------
		/// @brief	suppoert serialization
		template<typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Self>& construct, const uint version);
		
	protected:
		//Image();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device.

		Image(RgMemType MemType, uint DevID);
	};



	template <typename T>	using Image1D = Image<T, 1>;	///< The image 1D
	template <typename T>	using Image2D = Image<T, 2>;	///< The image 2D
	template <typename T>	using Image3D = Image<T, 3>;	///< The image 3D

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	If the absolute value of the difference in values between pixels is less than the tolerance, they are treated as equal.
	/// 		It is used to account for floating point errors.
	///
	/// @tparam	Dim	Dimension of image.
	/// @param			val1	 	The first value.
	/// @param			val2	 	The second value.
	/// @param 		   	tolerance	The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.

	template <uint Dim>
	RIGELCORE_API bool almost_equals(Image<float, Dim>* val1, Image<float, Dim>* val2, float tolerance);
}






#define rgDefineImageTypeMacro(Type, Postfix)							\
	using RgImage1##Postfix = rg::Image<Type, 1>;				\
	using RgImage1##Postfix##Ptr = rg::Image<Type, 1>::Pointer;	\
	using RgImage2##Postfix = rg::Image<Type, 2>;				\
	using RgImage2##Postfix##Ptr = rg::Image<Type, 2>::Pointer;	\
	using RgImage3##Postfix = rg::Image<Type, 3>;				\
	using RgImage3##Postfix##Ptr = rg::Image<Type, 3>::Pointer;


rgDefineImageTypeMacro(uchar, b);	// byte
rgDefineImageTypeMacro(short, s);	// short
rgDefineImageTypeMacro(ushort, us);	// unsighed short
rgDefineImageTypeMacro(uint, u);	// unsigned integer
rgDefineImageTypeMacro(int, i);		// integer
rgDefineImageTypeMacro(float, f);	// single precision floating point
rgDefineImageTypeMacro(double, d);	// double precision floating point
rgDefineImageTypeMacro(rg::complex<float>, c);	// single precision complex number
rgDefineImageTypeMacro(rg::complex<RgHalf>, hc);// half precision complex number
rgDefineImageTypeMacro(rg::rgba, rgba);		// rgba
rgDefineImageTypeMacro(rg::rgb, rgb);		// rgb
rgDefineImageTypeMacro(RgPoint1f, p1);
rgDefineImageTypeMacro(RgPoint2f, p2);
rgDefineImageTypeMacro(RgPoint3f, p3);
rgDefineImageTypeMacro(RgVec1f, v1);
rgDefineImageTypeMacro(RgVec2f, v2);
rgDefineImageTypeMacro(RgVec3f, v3);
rgDefineImageTypeMacro(RgVec4f, v4);
rgDefineImageTypeMacro(RgHalf, h);

#endif