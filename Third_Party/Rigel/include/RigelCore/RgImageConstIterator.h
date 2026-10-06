///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageConstIterator.h

#pragma once



namespace rg
{
	template <typename TImage>
	class RgImageConstIterator
	{
	public:
		typedef RgImageConstIterator Self;

	public:
		RgImageConstIterator();
		RgImageConstIterator(const Self& rhs);
		RgImageConstIterator(typename TImage::Pointer img);
		virtual ~RgImageConstIterator();

		RgImageConstIterator& operator=(const RgImageConstIterator& rhs);
		void setRegion(typename TImage::ImageRegionType& region);


	public:
		void goToBegin() { m_Offset = m_BeginOffset; }
		void goToEnd() { m_Offset = m_EndOffset; }
		bool isAtBegin(void) const { return (m_Offset == m_BeginOffset); }
		bool isAtEnd(void) const { return (m_Offset == m_EndOffset); }


		bool operator!=(const Self & it) const { return (m_Buffer + m_Offset) != (it.m_Buffer + it.m_Offset); }
		bool operator==(const Self & it) const { return (m_Buffer + m_Offset) == (it.m_Buffer + it.m_Offset); }
		bool operator<=(const Self & it) const { return (m_Buffer + m_Offset) <= (it.m_Buffer + it.m_Offset); }
		bool operator<(const Self & it) const { return (m_Buffer + m_Offset) < (it.m_Buffer + it.m_Offset); }
		bool operator>=(const Self & it) const { return (m_Buffer + m_Offset) >= (it.m_Buffer + it.m_Offset); }
		bool operator>(const Self & it) const { return (m_Buffer + m_Offset) > (it.m_Buffer + it.m_Offset); }

		const typename TImage::IndexType getIndex() const { return m_Image->computeIndex(m_Offset); }
		void SetIndex(const typename TImage::IndexType & ind) { m_Offset = m_Image->computeLinearizedIndex(ind); }


		typename TImage::Pointer m_Image;
		typename TImage::ImageRegionType	m_Region;
		typename TImage::OffsetType m_BeginOffset;
		typename TImage::OffsetType m_EndOffset;
		typename TImage::OffsetType m_Offset;
		typename TImage::PixelType* m_Buffer;
	};




	// ------------------------------------------------------
	//				Implementation
	// ------------------------------------------------------


	template <typename TImage>
	RgImageConstIterator<TImage>::RgImageConstIterator()
	{
		m_Buffer = nullptr;
	}


	template <typename TImage>
	RgImageConstIterator<TImage>::RgImageConstIterator(const Self& rhs)
	{
		m_Image = rhs.m_Image;
		m_Region = rhs.m_Region;
		m_BeginOffset = rhs.m_BeginOffset;;
		m_EndOffset = rhs.m_EndOffset;
		m_Offset = rhs.m_Offset;
		m_Buffer = rhs.m_Buffer;
	}


	template <typename TImage>
	RgImageConstIterator<TImage>::RgImageConstIterator(typename TImage::Pointer img)
	{
		m_Image = img;
		m_Region.setIndex(TImage::IndexType());
		m_Region.setSize(img->getSize());
		m_Buffer = img->getDataPtr();
		setRegion(m_Region);
	}


	template <typename TImage>
	RgImageConstIterator<TImage>::~RgImageConstIterator()
	{
	}


	template <typename TImage>
	RgImageConstIterator<TImage>& RgImageConstIterator<TImage>::operator=(const RgImageConstIterator& rhs)
	{
		if (this == &rhs)
			return;

		m_Image = rhs.m_Image;
		m_Region = rhs.m_Region;
		m_Offset = rhs.m_Offset;
		m_BeginOffset = rhs.m_BeginOffset;
		m_EndOffset = rhs.m_EndOffset;
		m_Buffer = rhs.m_Buffer;
		return *this;
	}


	template <typename TImage>
	void RgImageConstIterator<TImage>::setRegion(typename TImage::ImageRegionType& region)
	{
		m_Region = region;
		if (m_Region.getNumberOfPixels() > 0)
		{
			auto rgn = m_Image->getImageRegion();
			if (false == rgn.isInside(region))
				rgGenericExceptionMacro(rg::InvalidArgument, rgGetString("ImgRegionOutOfRegion"));
		}
		m_BeginOffset = m_Image->getLinearizedIndex(region.getIndex());
		m_EndOffset = m_Image->getLinearizedIndex(region.getIndex() + region.getSize());
		m_EndOffset++;
	}



}
