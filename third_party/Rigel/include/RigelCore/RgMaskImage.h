///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMaskImage.h

#ifndef __RIGEL_MASK_IMAGE_HPP__
#define __RIGEL_MASK_IMAGE_HPP__
#include "RgImage.h"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A MaskImage api.
	///
	/// @tparam	Dim	Dimension of image

	template <uint Dim>
	class RIGELCORE_API MaskImage
	{
	public:
		using Self = MaskImage<Dim>;	///< The self
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using ImageType = Image<uchar, Dim>;	///< Type of the image
		using ImagePtr = typename Image<uchar, Dim>::Pointer;   ///< The image pointer

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image
		///
		/// @return	The image.

		ImagePtr getImage() { return m_maskImage; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the image
		///
		/// @return	The image.

		const ImagePtr getImage() const { return m_maskImage; }

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	devID  	Identifier for the device ID.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, int devID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News
		///
		/// @param	MemType	Type of the memory.
		/// @param	size   	The size.
		/// @param	devID  	Identifier for the device ID.
		/// @param	data   	The data.
		///
		/// @return	A Pointer.

		static Pointer New(RgMemType MemType, const Size<uint, Dim>& size, int devID = 0, const uchar* data = nullptr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	News the given image
		///
		/// @param	img	The image.
		///
		/// @return	A Pointer.

		static Pointer New(ImagePtr img);


	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	MemType	Type of the memory.
		/// @param	DevID  	Identifier for the device ID.

		MaskImage(RgMemType MemType, uint DevID);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	maskImg	The mask image.

		MaskImage(ImagePtr maskImg);

	public:
		ImagePtr m_maskImage;   ///< The mask image
	};
}

/// @ingroup CoreTypedef
/// @brief The 1 dimensional mask image
using RgMaskImage1 = rg::MaskImage<1>;

/// @ingroup CoreTypedef
/// @brief The 2 dimensional mask image
using RgMaskImage2 = rg::MaskImage<2>;

/// @ingroup CoreTypedef
/// @brief The 3 dimensional mask image
using RgMaskImage3 = rg::MaskImage<3>; 

/// @ingroup CoreTypedef
/// @brief Pointer of the 1 dimensional mask image
using RgMaskImage1Ptr = typename rg::MaskImage<1>::Pointer; 

/// @ingroup CoreTypedef
/// @brief Pointer of the 2 dimensional mask image
using RgMaskImage2Ptr = typename rg::MaskImage<2>::Pointer; 

/// @ingroup CoreTypedef
/// @brief Pointer of the 3 dimensional mask image
using RgMaskImage3Ptr = typename rg::MaskImage<3>::Pointer; 

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Makes a mask image
///
/// @param	img	The image.
///
/// @return	A RgMaskImage1Ptr.

inline RgMaskImage1Ptr rgMakeMask(RgImage1bPtr img) { return RgMaskImage1::New(img); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Makes a mask image
///
/// @param	img	The image.
///
/// @return	A RgMaskImage2Ptr.

inline RgMaskImage2Ptr rgMakeMask(RgImage2bPtr img) { return RgMaskImage2::New(img); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Makes a mask image
///
/// @param	img	The image.
///
/// @return	A RgMaskImage3Ptr.

inline RgMaskImage3Ptr rgMakeMask(RgImage3bPtr img) { return RgMaskImage3::New(img); }


template <uint Dim>
inline rg::Image<uchar, Dim>* MASK(rg::MaskImage<Dim>* val) {
	if (nullptr == val)
		return nullptr;
	return val->getImage().get();
}
#endif