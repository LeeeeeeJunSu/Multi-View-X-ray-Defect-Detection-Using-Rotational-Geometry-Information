#pragma once
#include "RgImageBase.h"
#include "RgImageRegion.hpp"

namespace rg
{
	enum class TextureFilterMode
	{
		Point,	// Nearest point
		Linear	// Linear interpolation
	};

	enum class TextureAddressMode
	{
		Wrap,	// The coordinate modulo the allowed the range is used (normalized coordinate only)
		Clamp,	// Coordinates are clamped to valid range
		Mirror,	// Line wrap but reflected i.e. x-> 1-x
		Border, // Out of range coordinate return 0
	};

	enum class TextureCoordinateType
	{
		Normalized = 0,
		Natural = 1,
	};


	template <typename T, uint Dim>
	class RIGELCORE_API ImageTexture : public ImageBase<Dim>
	{
	public:
		using PixelType = T;								///< Type of the pixel
		using Self = ImageTexture;							///< The self
		using Pointer = std::shared_ptr<Self>;				///< The pointer
		using ConstPointer = std::shared_ptr<const Self>;   ///< The constant pointer
		using SuperClass = ImageBase<Dim>;					///< The super class
		static const uint Dimension = Dim;					///< The dimension

	public:
		using IndexType = typename SuperClass::IndexType;							///< Type of the index
		using ContinuousIndexType = typename SuperClass::ContinuousIndexType;		///< Type of the continuous index
		using VectorType = typename SuperClass::VectorType;							///< Type of the vector
		using PointType = typename SuperClass::PointType;							///< Type of the point
		using SizeType = typename SuperClass::SizeType;								///< Type of the size
		using OffsetType = typename SuperClass::OffsetType;							///< Type of the offset
		using DirectionType = typename SuperClass::DirectionType;					///< Type of the direction
		using HomogeneousMatrixType = typename SuperClass::HomogeneousMatrixType;   ///< Type of the homogeneous matrix

	public:
		using ImageRegionType = ImageRegion<uint, Dim>; ///< Type of the image region
		using ImageInfoType = ImageInfo<Dim>;   ///< Type of the image information
		using ImageInfoPointer = typename ImageInfo<Dim>::Pointer;  ///< The image information pointer


	public:
		static Pointer New(int DevID = 0);
		static Pointer New(const SizeType& size, int DevID, 
			TextureFilterMode filterMode,
			TextureAddressMode addrMode,
			TextureCoordinateType coordType = TextureCoordinateType::Natural,
			const T* data = nullptr);


		static Pointer New(const ImageInfoPointer info, int DevID,
			TextureFilterMode filterMode,
			TextureAddressMode addrMode,
			TextureCoordinateType coordType = TextureCoordinateType::Natural,
			const T* data = nullptr);

		using Self = ImageTexture<T, Dim>;

	public:
		virtual ~ImageTexture();

	public:
		void create(const SizeType& size, 
			TextureFilterMode filterMode,
			TextureAddressMode addrMode,
			TextureCoordinateType coordType = TextureCoordinateType::Natural,
			const T* data = nullptr);
		void cleanUp();
		bool allocated() const;

	public:
		RgMemType	getMemType() const;
		uint		getDeviceID() const;
		uint		getImageIndex() const;
		void		setImageIndex(uint val);
		size_t		getBytesPerPixel() const;
		unsigned long long getNumberOfPixels() const;
		ImageRegionType getImageRegion() const;
		uint		getDimensions() const;
		ImageFormat getImageFormat() const;
		typename ImageInfo<Dim>::Pointer getImageInfo() const;
		bool		hasOwnership() const { return m_HasOwnership; }
		TextureFilterMode getFilterMode() const			{ return m_filterMode;	}
		TextureAddressMode getAddressMode() const		{ return m_addrMode;	}
		TextureCoordinateType getCoordinateType() const { return m_coordType;	}

	public:
		void* getData() const { return m_data; }
		ullong getTexture() const { return m_tex; }
		Index<uint, Dim> getTexOffset() const { return m_index; }

	public:
		void copyOf(const Image<T, Dim>* src, rg::Stream* stream = nullptr);
		void copyTo(Image<T, Dim>* dst, rg::Stream* stream = nullptr);
		Pointer createRoi(const ImageRegionType& rgn, bool cropIfNeeded = false);
		Pointer createRoi(const IndexType& idx, const SizeType& size, bool cropIfNeeded = false);

	public:
		void upload(const T* ptr, Stream* s = nullptr);
		void download(T* ptr, Stream* s = nullptr) const;
		void download(std::vector<T>& buffer, Stream* s = nullptr) const;
		std::vector<T> download(Stream* s = nullptr) const;

	public:
		void save(LPCWSTR filename, ...) const;

	protected:
		ImageTexture(uint DevID);

	protected:
		const uint BytesPerPixel;			
		const ImageFormat m_ImageFormat;	
		const uint m_DeviceID;

		void* m_data;
		ullong m_tex;
		uint m_ImageIndex;				
		TextureFilterMode m_filterMode;
		TextureAddressMode m_addrMode;
		TextureCoordinateType m_coordType;
		Index<uint, Dim> m_index;
		bool m_HasOwnership;			///< True if this object has ownership
	};
}
