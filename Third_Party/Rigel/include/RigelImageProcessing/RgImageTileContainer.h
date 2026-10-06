#pragma once
#include "RigelCore/RgObject.h"

namespace rg
{
	template<uint Dim>
	class IImageTileContainer : public rg::Object
	{
	public:
		static const uint Dimension = Dim;
		using Self = IImageTileContainer;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using ImageRegionType = rg::ImageRegion<uint, Dim>;
		using ImageInfoType = rg::ImageInfo<Dim>;
		using ImageBaseType = rg::BufferedImage<Dim>;
		using ImageBaseTypePtr = typename ImageBaseType::Pointer;
		using SizeType = rg::Size<uint, Dim>;
		rgClassNameMacro(IImageTileContainer);

	public:
		__declspec(property(get = getOverlapOffset, put = setOverlapOffset)) uint OverlapOffset;
		virtual uint getOverlapOffset() const = 0;
		virtual void setOverlapOffset(uint val) = 0;

		__declspec(property(get = getBaseImageSize)) SizeType BaseImageSize;
		virtual SizeType getBaseImageSize() const = 0;

	public:
		virtual void addTileBase(ImageBaseTypePtr image, const ImageRegionType& region) = 0;
		virtual size_t size() const = 0;
		virtual void clear() = 0;
		virtual bool empty() const = 0;

		virtual ImageBaseTypePtr getTileImageBase(size_t index) const = 0;
		
		virtual const ImageRegionType getTileRegion(size_t index) const = 0;
		virtual ImageRegionType& getTileRegion(size_t index) = 0;

	public:
		virtual ImageBaseTypePtr mergeTilesBase(RgMemType memtype, int devid = 0) const = 0;
	};





	template<typename T, uint Dim>
	class RIGELIMAGEPROCESSING_API ImageTileContainer : public rg::IImageTileContainer<Dim>
	{
	public:
		static const uint Dimension = Dim;
		using ValueType = T;
		using Self = ImageTileContainer;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = rg::IImageTileContainer<Dim>;
		using ImageType = rg::Image<T, Dim>;
		using ImageTypePtr = typename ImageType::Pointer;
		using ImageRegionType = typename SuperClass::ImageRegionType;
		using ImageBaseType = typename SuperClass::ImageBaseType;
		using ImageBaseTypePtr = typename SuperClass::ImageBaseTypePtr;
		using SizeType = typename SuperClass::SizeType;
		rgClassNameMacro(ImageTileContainer);

	public:
		static Pointer New();
		virtual ~ImageTileContainer();

	public:
		uint getOverlapOffset() const override;
		void setOverlapOffset(uint val) override;
		SizeType getBaseImageSize() const override;

	public:
		void addTileBase(ImageBaseTypePtr image, const ImageRegionType& region) override;
		void addTile(ImageTypePtr image, const ImageRegionType& region);
		size_t size() const override;
		void clear() override;
		bool empty() const override;

		ImageBaseTypePtr getTileImageBase(size_t index) const override;
		ImageTypePtr getTileImage(size_t index) const;

		const ImageRegionType getTileRegion(size_t index) const override;
		ImageRegionType& getTileRegion(size_t index) override;

	public:
		ImageBaseTypePtr mergeTilesBase(RgMemType memtype, int devid = 0) const override;
		ImageTypePtr mergeTiles(RgMemType memtype, int devid = 0) const;

	protected:
		ImageTileContainer();

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}

#define rgDefineImageTileContainerTypeMacro(Type, Suffix)											\
	using RgImageTileContainer1##Suffix = rg::ImageTileContainer<Type, 1>;							\
	using RgImageTileContainer1##Suffix##Ptr = rg::ImageTileContainer<Type, 1>::Pointer;			\
	using RgImageTileContainer1##Suffix##ConstPtr = rg::ImageTileContainer<Type, 1>::ConstPointer;	\
	using RgImageTileContainer2##Suffix = rg::ImageTileContainer<Type, 2>;							\
	using RgImageTileContainer2##Suffix##Ptr = rg::ImageTileContainer<Type, 2>::Pointer;			\
	using RgImageTileContainer2##Suffix##ConstPtr = rg::ImageTileContainer<Type, 2>::ConstPointer;	\
	using RgImageTileContainer3##Suffix = rg::ImageTileContainer<Type, 3>;							\
	using RgImageTileContainer3##Suffix##Ptr = rg::ImageTileContainer<Type, 3>::Pointer;			\
	using RgImageTileContainer3##Suffix##ConstPtr = rg::ImageTileContainer<Type, 3>::ConstPointer;	\

rgDefineImageTileContainerTypeMacro(uchar, b);
rgDefineImageTileContainerTypeMacro(short, s);
rgDefineImageTileContainerTypeMacro(ushort, us);
rgDefineImageTileContainerTypeMacro(int, i);
rgDefineImageTileContainerTypeMacro(uint, u);
rgDefineImageTileContainerTypeMacro(float, f);
