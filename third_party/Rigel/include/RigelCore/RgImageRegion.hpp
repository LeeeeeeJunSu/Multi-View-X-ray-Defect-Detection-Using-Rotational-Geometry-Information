#ifndef __RIGEL_IMAGE_REGION_OBJECT__
#define __RIGEL_IMAGE_REGION_OBJECT__

///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageRegion.hpp

#pragma once
#include "RgIndex.hpp"
#include "RgSize.hpp"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	An image region.
	///
	/// @tparam	T  	Generic type parameter for region.
	/// @tparam	Dim	Dimension of image.

	template<typename T, unsigned int Dim>
	struct ImageRegion
	{
	public:
		/// @brief The constant number for image dimension.
		static const unsigned int ImageDimension = Dim; 

		/// @brief	Represents the dimension for a slice (one dimensional lower) of the current image.
		/// 		However, if the current image is one-dimensional, one-dimensional is returned.
		static const unsigned int SliceDimension = (ImageDimension - (ImageDimension>1));  

	public:
		/// @brief	Defines an alias representing the self
		typedef ImageRegion	Self;

		/// @brief	index typedef support, An index is used to access pixel values
		typedef Index<T, Dim>		IndexType;
		/// @brief	Defines an alias representing type of the index value
		typedef typename IndexType::IndexValueType		IndexValueType;
		/// @brief	Defines an alias representing the index value array type[ image dimension]
		typedef IndexValueType	IndexValueArrayType[ImageDimension];

		/// @brief	offset typedef support
		typedef typename IndexType::OffsetType			OffsetType;
		/// @brief	Defines an alias representing type of the offset value
		typedef typename OffsetType::OffsetValueType    OffsetValueType;
		/// @brief	Defines an alias representing the 1]
		typedef OffsetValueType                         OffsetTableType[ImageDimension + 1];

		/// @brief	/** Size typedef support. A size is used to define region bounds.
		typedef Size<T, Dim>	SizeType;
		/// @brief	Defines an alias representing type of the size value
		typedef typename SizeType::SizeValueType      SizeValueType;

		/// @brief	/** Slice region typedef. SliceRegion is one dimension less than Self.
		typedef ImageRegion<T, SliceDimension >	SliceRegion;

	public:
		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ ImageRegion(void) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	region	The region.

		_DEV_HOST_DEVICE_ ImageRegion(const Self & region)
		{
			m_Index = region.m_Index;
			m_Size = region.m_Size;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	index	Zero-based index of the.
		/// @param	size 	The size.

		_DEV_HOST_DEVICE_ ImageRegion(const IndexType & index, const SizeType & size)
		{
			m_Index = index;
			m_Size = size;
		}
		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~ImageRegion(void) {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	region	The region.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Self& operator=(const Self & region)
		{
			if (this == &region)
				return *this;
			m_Index = region.m_Index;
			m_Size = region.m_Size;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an index
		///
		/// @param	index	Zero-based index of the.

		_DEV_HOST_DEVICE_ void setIndex(const IndexType & index) { m_Index = index; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the index
		///
		/// @return	The index.

		_DEV_HOST_DEVICE_ const IndexType & getIndex() const { return m_Index; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the index
		///
		/// @return	The index.

		_DEV_HOST_DEVICE_ IndexType & getIndex() { return m_Index; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size
		///
		/// @param	size	The size.

		_DEV_HOST_DEVICE_ void setSize(const SizeType & size) { m_Size = size; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ const SizeType & getSize() const { return m_Size; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ SizeType & getSize() { return m_Size; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a size
		///
		/// @param	i   	Zero-based index of the.
		/// @param	size	The size.

		_DEV_HOST_DEVICE_ void setSize(unsigned int i, SizeValueType size) { m_Size[i] = size; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a size
		///
		/// @param	i	Zero-based index of the.
		///
		/// @return	The size.

		_DEV_HOST_DEVICE_ T getSize(unsigned int i) const { return m_Size[i]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets upper index
		///
		/// @return	The upper index.

		_DEV_HOST_DEVICE_ IndexType getUpperIndex() const
		{
			IndexType idx;
			for (unsigned int i = 0; i < Dim; i++)
				idx[i] = m_Index[i] + m_Size[i] - 1;
			return idx;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets upper index
		///
		/// @param	idx	Zero-based index of the.

		_DEV_HOST_DEVICE_ void setUpperIndex(const IndexType & idx)
		{
			for (unsigned int i = 0; i < Dim; i++)
				m_Size[i] = idx[i] - m_Index[i] + 1;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets number of pixels
		///
		/// @return	The number of pixels.

		_DEV_HOST_DEVICE_ size_t getNumberOfPixels() const {
			size_t numPixels = 1;
			for (unsigned int i = 0; i < Dim; i++)
				numPixels *= (size_t)m_Size[i];
			return numPixels;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	region	The region.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator==(const Self & region) const
		{
			return m_Index == region.m_Index && m_Size == region.m_Size;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	region	The region.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator!=(const Self & region) const
		{
			return m_Index != region.m_Index || m_Size != region.m_Size;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'index' is inside
		///
		/// @param	index	Zero-based index of the.
		///
		/// @return	True if inside, false if not.

		_DEV_HOST_DEVICE_ bool	isInside(const IndexType & index) const
		{
			for (unsigned int i = 0; i < Dim; i++)
			{
				if (index[i] < m_Index[i] || index[i] >= m_Index[i] + m_Size[i])
					return false;
			}
			return true;
		}


		

		///-------------------------------------------------------------------------------------------------
		/// @brief	Pad an image region by the specified radius. Region can be padded
		///			uniformly in all dimensions or can be padded by different amounts
		///			in each dimension.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void padByRadius(OffsetValueType radius)
		{
			for (unsigned int i = 0; i < Dim; i++) {
				m_Size[i] += 2 * radius;
				m_Index[i] -= radius;
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Pad an image region by the specified radius. Region can be padded
		///			uniformly in all dimensions or can be padded by different amounts
		///			in each dimension.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void padByRadius(const IndexValueArrayType radius)
		{
			for (unsigned int i = 0; i < Dim; i++) {
				m_Size[i] += 2 * radius[i];
				m_Index[i] -= static_cast<OffsetValueType>(radius[i]);
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Pad an image region by the specified radius. Region can be padded
		///			uniformly in all dimensions or can be padded by different amounts
		///			in each dimension.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void padByRadius(const SizeType & radius)
		{
			for (unsigned int i = 0; i < Dim; i++) {
				m_Size[i] += 2 * radius[i];
				m_Index[i] -= static_cast<OffsetValueType>(radius[i]);
			}
		}





		

		///-------------------------------------------------------------------------------------------------
		/// @brief	Shrink an image region by the specified radius.The region can be shrunk
		///			uniformly in all dimension or can be shink by different amounts in each
		///			direction.If the shink operation fails because the radius is too large,
		///			this method returns false.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void shrinkByRadius(OffsetValueType radius)
		{
			for (unsigned int i = 0; i < Dim; i++)
			{
				m_Size[i] -= 2 * radius;
				m_Index[i] += radius;
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Shrink an image region by the specified radius.The region can be shrunk
		///			uniformly in all dimension or can be shink by different amounts in each
		///			direction.If the shink operation fails because the radius is too large,
		///			this method returns false.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void shrinkByRadius(const IndexValueArrayType radius)
		{
			for (unsigned int i = 0; i < Dim; i++)
			{
				m_Size[i] -= 2 * radius[i];
				m_Index[i] += static_cast<OffsetValueType>(radius[i]);
			}
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Shrink an image region by the specified radius.The region can be shrunk
		///			uniformly in all dimension or can be shink by different amounts in each
		///			direction.If the shink operation fails because the radius is too large,
		///			this method returns false.
		///
		/// @param	radius	The radius.

		_DEV_HOST_DEVICE_ void shrinkByRadius(const SizeType & radius)
		{
			for (unsigned int i = 0; i < Dim; i++)
			{
				m_Size[i] -= 2 * radius[i];
				m_Index[i] += static_cast<OffsetValueType>(radius[i]);
			}
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Crop a region by another region. If this region is outside of the
		///			crop, this method returns false and does not modify the
		///			region.Otherwise, this method returns true and the region is
		///			modified to reflect the crop.
		///
		/// @param	region	The region.
		///
		/// @return	True if it succeeds, false if it fails.

		_DEV_HOST_DEVICE_ bool crop(const Self & region)
		{
			for (unsigned int i = 0; i < Dim; i++)
			{
				if (m_Index[i] >= region.m_Index[i] + region.m_Size[i])
					return false;

				if (m_Index[i] + m_Size[i] <= region.m_Index[i])
					return false;
			}

			for (unsigned int i = 0; i < Dim; i++)
			{
				if (m_Index[i] < region.m_Index[i])
				{
					OffsetValueType crop = region.m_Index[i] - m_Index[i];
					m_Index[i] += crop;
					m_Size[i] -= static_cast<typename SizeType::SizeValueType>(crop);
				}

				if (m_Index[i] + m_Size[i] > region.m_Index[i] + region.m_Size[i])
				{
					OffsetValueType crop = (m_Index[i] + m_Size[i]) - (region.m_Index[i] + region.m_Size[i]);
					m_Size[i] -= static_cast<typename SizeType::SizeValueType>(crop);
				}
			}
			return true;
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Slice a region, producing a region that is one dimension lower
		///			than the current region.Parameter "dim" specifies which dimension
		///			to remove
		///
		/// @param	dimToRemove	The dim to remove.
		///
		/// @return	A SliceRegion.

		_DEV_HOST_DEVICE_ SliceRegion slice(const unsigned int dimToRemove) const
		{
			Index<T, SliceDimension> sliceIndex;
			Size<T, SliceDimension> sliceSize;
			unsigned int ii = 0;
			for (unsigned int i = 0; i < Dim; i++) {
				if (i != dimToRemove) {
					sliceIndex[ii] = m_Index[i];
					sliceSize[ii] = m_Size[i];
					++ii;
				}
			}
			return SliceRegion(sliceIndex, sliceSize);
		}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @tparam		Archive	Type of the archive. (could be one of XML, JSON or Binary)
		/// @param		archive	The archive.

		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("idx", m_Index));
			archive(rgMakeNvp2("sz", m_Size));
		}


		IndexType m_Index;  ///< Zero-based index of the image region 
		SizeType  m_Size;   ///< The size of image region
	};



	template <typename T, unsigned int Dim >
	std::ostream & operator<<(std::ostream & os, const rg::ImageRegion<T, Dim > & region)   
	{
		os << "Dimension: " << region.ImageDimension << " , ";
		os << "Index: " << region.getIndex() << " , ";
		os << "Size: " << region.getSize() << std::endl;
		return os;
	}

	template <typename T, unsigned int Dim >
	std::wostream & operator<<(std::wostream & os, const rg::ImageRegion<T, Dim > & region) 
	{
		os << L"Dimension: " << region.ImageDimension << L" , ";
		os << L"Index: " << region.getIndex() << L" , ";
		os << L"Size: " << region.getSize() << std::endl;
		return os;
	}

	template<typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ ImageRegion<T, Dim> merge(const ImageRegion<T, Dim>& lhs, const ImageRegion<T, Dim>& rhs)
	{
		typename ImageRegion<T, Dim>::IndexType index;
		typename ImageRegion<T, Dim>::SizeType size;
		for (unsigned int i = 0; i < Dim; ++i)
		{
			const T begin = (std::min)(lhs.m_Index[i], rhs.m_Index[i]);
			const T end = (std::max)(lhs.m_Index[i] + lhs.m_Size[i], rhs.m_Index[i] + rhs.m_Size[i]);
			index[i] = begin;
			size[i] = end - begin;
		}
		return ImageRegion<T, Dim>(index, size);
	}

	template<typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ ImageRegion<T, Dim> intersect(const ImageRegion<T, Dim>& lhs, const ImageRegion<T, Dim>& rhs)
	{
		typename ImageRegion<T, Dim>::IndexType index;
		typename ImageRegion<T, Dim>::SizeType size;
		for (unsigned int i = 0; i < Dim; ++i)
		{
			const T begin = (std::max)(lhs.m_Index[i], rhs.m_Index[i]);
			const T end = (std::min)(lhs.m_Index[i] + lhs.m_Size[i], rhs.m_Index[i] + rhs.m_Size[i]);
			index[i] = begin;
			size[i] = end <= begin ? T(1) : (end - begin);
		}
		return ImageRegion<T, Dim>(index, size);
	}

	template<typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ bool overlaps(const ImageRegion<T, Dim>& lhs, const ImageRegion<T, Dim>& rhs)
	{
		for (unsigned int i = 0; i < Dim; ++i)
		{
			const T lhsEnd = lhs.m_Index[i] + lhs.m_Size[i];
			const T rhsEnd = rhs.m_Index[i] + rhs.m_Size[i];
			if (lhs.m_Index[i] > rhsEnd || rhs.m_Index[i] > lhsEnd)
				return false;
		}
		return true;
	}
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 1u
typedef rg::ImageRegion<unsigned int, 1>	RgImageRegion1u;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 2u
typedef rg::ImageRegion<unsigned int, 2>	RgImageRegion2u;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 3u
typedef rg::ImageRegion<unsigned int, 3>	RgImageRegion3u;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 1f
typedef rg::ImageRegion<float, 1>	RgImageRegion1f;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 2f
typedef rg::ImageRegion<float, 2>	RgImageRegion2f;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreTypedef
/// @brief	Defines an alias representing the image region 3f
typedef rg::ImageRegion<float, 3>	RgImageRegion3f;

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 1u
///
/// @param	x 	The x coordinate.
/// @param	cx	The cx.
///
/// @return	A RgImageRegion1u.

inline RgImageRegion1u rgImageRegion1u(unsigned int x, unsigned int cx) { return rg::ImageRegion<unsigned int, 1>(rgIndex1u(x), rgSize1u(cx)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 1f
///
/// @param	x 	The x coordinate.
/// @param	cx	The cx.
///
/// @return	A RgImageRegion1f.

inline RgImageRegion1f rgImageRegion1f(float x, float cx) { return rg::ImageRegion<float, 1>(rgIndex1f(x), rgSize1f(cx)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 2u
///
/// @param	x 	The x coordinate.
/// @param	y 	The y coordinate.
/// @param	cx	The cx.
/// @param	cy	The cy.
///
/// @return	A RgImageRegion2u.

inline RgImageRegion2u rgImageRegion2u(unsigned int x, unsigned int y, unsigned int cx, unsigned int cy) { return rg::ImageRegion<unsigned int, 2>(rgIndex2u(x, y), rgSize2u(cx, cy)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 2f
///
/// @param	x 	The x coordinate.
/// @param	y 	The y coordinate.
/// @param	cx	The cx.
/// @param	cy	The cy.
///
/// @return	A RgImageRegion2f.

inline RgImageRegion2f rgImageRegion2f(float x, float y, float cx, float cy) { return rg::ImageRegion<float, 2>(rgIndex2f(x, y), rgSize2f(cx, cy)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 3u
///
/// @param	x 	The x coordinate.
/// @param	y 	The y coordinate.
/// @param	z 	The z coordinate.
/// @param	cx	The cx.
/// @param	cy	The cy.
/// @param	cz	The cz.
///
/// @return	A RgImageRegion3u.

inline RgImageRegion3u rgImageRegion3u(unsigned int x, unsigned int y, unsigned int z, unsigned int cx, unsigned int cy, unsigned int cz) { return rg::ImageRegion<unsigned int, 3>(rgIndex3u(x, y, z), rgSize3u(cx, cy, cz)); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Image region 3f
///
/// @param	x 	The x coordinate.
/// @param	y 	The y coordinate.
/// @param	z 	The z coordinate.
/// @param	cx	The cx.
/// @param	cy	The cy.
/// @param	cz	The cz.
///
/// @return	A RgImageRegion3f.

inline RgImageRegion3f rgImageRegion3f(float x, float y, float z, float cx, float cy, float cz) { return rg::ImageRegion<float, 3>(rgIndex3f(x, y, z), rgSize3f(cx, cy, cz)); }


#endif
