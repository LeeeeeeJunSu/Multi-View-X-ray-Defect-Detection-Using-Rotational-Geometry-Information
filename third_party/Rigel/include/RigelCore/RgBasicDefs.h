///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgBasicDefs.h

#ifndef __RG_BASIC_TYPES_DEFINITION__
#define __RG_BASIC_TYPES_DEFINITION__




#ifndef __SIGNED_CHAR_DEFINED__
using schar = signed char;  ///< The schar 
#endif

#ifndef __UNSIGNED_CHAR_DEFINED__
using uchar = unsigned char;	///< The uchar
#endif

#ifndef __UNSIGNED_SHORT_DEFINED__
using ushort = unsigned short;  ///< The ushort
#endif

#ifndef __UNSIGNED_INT_DEFINED__
using uint = unsigned int;  ///< The uint 
#endif

#ifndef __SIGNED_INT64_DEFINED__
using int64 = __int64;  ///< The int 64 
#endif

#ifndef __UNSIGNED_INT64_DEFINED__
using uint64 = unsigned __int64;	///< The unsigned int 64 
#endif

#ifndef __UNSIGNED_LONG_DEFINED__
using ulong = unsigned long;	///< The unsigned int 64 
#endif

#ifndef __UNSIGNED_LONG_LONG_DEFINED__
using ullong = unsigned long long;	///< The unsigned int 64 
#endif


namespace rg
{
	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing type of the offset value
	typedef long long OffsetValueType;

	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing type of the index value
	typedef unsigned int IndexValueType;

	/// @ingroup CoreTypedef
	/// @brief	Defines an alias representing type of the size value
	typedef unsigned int SizeValueType;
}


/// @ingroup CoreEnum
/// @brief	Values that represent Memory types
enum RgMemType {
	RgMemHost,		///< Host Memory (RAM) space
	RgMemPinned,	///< Host Physical Memory space
	RgMemGpu,		///< GPU Memory space
};

/// @ingroup CoreEnum
/// @brief	Values that represent copy constants
enum RgCopyConstants
{
	RgCopyPixels,	///< When copying, the pixel data is also copied.
	RgCopyNoPixels	///< After creating a new object using same header information, pixel data is not copied
};

/// @ingroup CoreEnum
/// @brief	Values that represent compare constants
enum RgCompareConstants
{
	RgCompareHeader,			///< Compare only header information
	RgComparePixels,			///< Compare only pixel datas 
	RgCompareHeaderAndPixels,	///< Compare both header information and  pixel data
};



/// @ingroup CoreEnum
/// @brief	Values that represent type of image coordinate.
enum RgImageCoordinateType
{
	RgPhysicalCoordinate,		///< Physical Coordiante
	RgImageCoordinate,			///< Image Pixel Coordinate
};

/// @ingroup CoreEnum
/// @brief Values that represent log severity levels.
enum RgLogLevel
{
	RgLogVerbose,		///< VERBOSE
	RgLogNotice,		///< NOTICE
	RgLogWarning,		///< WARNING
	RgLogError,			///< ERROR
	RgLogFatal,			///< FATAL
	RgLogSilent			///< SILENT can be used to disable all log messages.
};




#ifndef __SUPPORT_GPU__
#	define _DEV_DEVICE_
#	define _DEV_HOST_ inline
#	define _DEV_HOST_DEVICE_ inline
#else
#	define _DEV_DEVICE_			__device__
#	define _DEV_HOST_			__host__
#	define _DEV_HOST_DEVICE_	__host__ __device__ __forceinline__
#endif


#if defined(__CUDA_ARCH__)
#define RG_UNROLL _Pragma("unroll")
#else
#define RG_UNROLL 
#endif



#define SET_PROPERTY(PropType, PropName)		\
	void set##PropName(PropType val) {			\
		if(m_##PropName != val)	{				\
			m_##PropName = val;					\
			modified();							\
		}										\
	}

#define SET_CONSTREF_PROPERTY(PropType, PropName)		\
	void set##PropName(const PropType& val) {			\
		if(m_##PropName != val)	{						\
			m_##PropName = val;							\
			modified();									\
		}												\
	}



#define GET_PROPERTY(PropType, PropName)	PropType get##PropName() const {	return m_##PropName;}


#define GET_CONSTREF_PROPERTY(PropType, PropName)	const PropType& get##PropName() const {	return m_##PropName;}



template <typename T>
_DEV_HOST_DEVICE_ T rg_max(const T& a, const T& b) { return (((a) > (b)) ? (a) : (b)); }

template <typename T>
_DEV_HOST_DEVICE_ T rg_min(const T& a, const T& b) { return (((a) < (b)) ? (a) : (b)); }

template <typename T>
_DEV_HOST_DEVICE_ void rg_swap(T& v1, T& v2)
{
	T temp = v1;
	v1 = v2;
	v2 = temp;
}

namespace rg
{
	template <typename T>
	_DEV_HOST_DEVICE_ T ensure_range(T val, T min_val, T max_val) { return rg_max(min_val, rg_min(max_val, val)); }


	_DEV_HOST_DEVICE_ float convert_range(float val, float orgMin, float orgMax, float targetMin, float targetMax)
	{
		return (val - orgMin) / (orgMax - orgMin) * (targetMax - targetMin) + targetMin;
	}

	_DEV_HOST_DEVICE_ float interp1(float delta, float* lut, int numBins, float in)
	{
		int i1 = ensure_range(int(in / delta), 0, numBins - 1);
		int i2 = (i1 == numBins - 1) ? i1 : (i1 + 1);	// next idx
		float r = (in - (i1 * delta)) / delta;
		return lut[i2] * r + lut[i1] * (1 - r);
	}

}




#endif
