///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgImageIO.h

#pragma once
#include "RgImage.h"
#include <vector>

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image.
///
/// @param 		   	filename	Filename of the file to save.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2b* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param 		   	filename	Filename of the file.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2rgba* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param 		   	filename	Filename of the file to save.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2rgb* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param 		   	filename	Filename of the file to save.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2us* img);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param 		   	filename	Filename of the file to save.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2s* img);



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param 		   	filename	Filename of the file to save.
/// @param        	img			The image.

RIGELCORE_API void rgSaveImage(const rg::String& filename, RgImage2f* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2bPtr img) { rgSaveImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2rgbaPtr img) { rgSaveImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2rgbPtr img) { rgSaveImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2usPtr img) { rgSaveImage(filename, img.get()); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2sPtr img) { rgSaveImage(filename, img.get()); }


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Saves an image
///
/// @param	filename	Filename of the file to save.
/// @param	img			The image.

inline void rgSaveImage(const rg::String& filename, RgImage2fPtr img) { rgSaveImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @details	파일을 만들지 않고 인코딩 결과 바이트열만 돌려준다. 보고서처럼 영상을 문서 안에
/// 			직접 담아야 하는 경로에서 사용한다. GPU 영상은 내부에서 host 로 내려 처리한다.
/// @note	입력 영상을 변형하지 않는다.
/// @exception	rg::RuntimeError	영상이 할당되지 않았거나 인코딩에 실패하면 발생한다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열. 호출 시 내용을 비우고 다시 채운다.

RIGELCORE_API void rgEncodeImagePng(RgImage2b* img, std::vector<unsigned char>& outBytes);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	RGB 영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @note	입력 영상을 변형하지 않는다. BGR 변환은 별도 임시 버퍼에서 수행한다.
/// @exception	rg::RuntimeError	영상이 할당되지 않았거나 인코딩에 실패하면 발생한다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열.

RIGELCORE_API void rgEncodeImagePng(RgImage2rgb* img, std::vector<unsigned char>& outBytes);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	RGBA 영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @note	입력 영상을 변형하지 않는다. BGRA 변환은 별도 임시 버퍼에서 수행한다.
/// @exception	rg::RuntimeError	영상이 할당되지 않았거나 인코딩에 실패하면 발생한다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열.

RIGELCORE_API void rgEncodeImagePng(RgImage2rgba* img, std::vector<unsigned char>& outBytes);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @note	입력 영상을 변형하지 않는다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열.

inline void rgEncodeImagePng(RgImage2bPtr img, std::vector<unsigned char>& outBytes) { rgEncodeImagePng(img.get(), outBytes); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	RGB 영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @note	입력 영상을 변형하지 않는다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열.

inline void rgEncodeImagePng(RgImage2rgbPtr img, std::vector<unsigned char>& outBytes) { rgEncodeImagePng(img.get(), outBytes); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	RGBA 영상을 PNG 형식으로 메모리 버퍼에 인코딩한다.
///
/// @note	입력 영상을 변형하지 않는다.
///
/// @param        	img			인코딩할 영상.
/// @param [out]	outBytes	인코딩된 PNG 바이트열.

inline void rgEncodeImagePng(RgImage2rgbaPtr img, std::vector<unsigned char>& outBytes) { rgEncodeImagePng(img.get(), outBytes); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2b* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2rgba* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2rgb* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2us* img);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2s* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param 		   	filename	Filename of the file to load.
/// @param        	img			The image.

RIGELCORE_API void rgLoadImage(const rg::String& filename, RgImage2f* img);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2bPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2rgbaPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2rgbPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2usPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2sPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	img			The image.

inline void rgLoadImage(const rg::String& filename, RgImage2fPtr img) { rgLoadImage(filename, img.get()); }

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads an image
///
/// @param	filename	Filename of the file to load.
/// @param	memType 	(Optional) Type of the memory (GPU or Host).
/// @param	deviceID	(Optional) Identifier for the device.
///
/// @return	The image.

RIGELCORE_API rg::BufferedImage2Ptr rgLoadImage(const rg::String& filename, RgMemType memType = RgMemHost, int deviceID = 0);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads image 
///
/// @tparam	T	Generic type parameter.
/// @param	filename	Filename of the file to load.
/// @param	memType 	(Optional) Type of the memory.
/// @param	DevID   	(Optional) Identifier for the device.
///
/// @return	The image t.

template <typename T>
inline typename rg::Image<T, 2>::Pointer rgLoadImageT(const rg::String filename, RgMemType memType = RgMemHost, int DevID = 0)
{
	typename rg::Image<T, 2>::Pointer img = rg::Image<T, 2>::New(memType, DevID);
	rgLoadImage(filename, img.get());
	return img;
}



///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Loads raw image
///
/// @param	filename	Filename of the file.
/// @param	size		The size of image.
/// @param	memType 	Type of the memory. RgMemGpu or RgMemHost
/// @param	devID   	Identifier for device
///
/// @return	The image object
template <typename T, uint Dim>
typename rg::Image<T, Dim>::Pointer rgLoadRawImageT(const rg::String& filename, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<T, Dim>::Pointer img = rg::Image<T, Dim>::New(memType, size, devID, false);
	img->load(filename);
	return img;
}









///-------------------------------------------------------------------------------------------------
/// @name 단일 DICOM 파일 (2D) 간편 입출력 함수
///-------------------------------------------------------------------------------------------------
///@{

/// @ingroup CoreFunction
/// @brief 지정된 DICOM 파일을 읽어 2D 이미지 버퍼로 반환합니다.
/// @param filename 로드할 DICOM 파일의 절대/상대 경로.
/// @param memType (Optional) 메모리 할당 장소 (RgMemHost 또는 RgMemGpu). 기본값은 RgMemHost.
/// @param deviceID (Optional) GPU 사용 시 장치 ID. 기본값은 0.
/// @return DICOM 픽셀 데이터와 기하 정보(Origin, Spacing 등)가 포함된 BufferedImage2Ptr.
RIGELCORE_API rg::BufferedImage2Ptr rgLoadDicom(const rg::String& filename, RgMemType memType = RgMemHost, int deviceID = 0);

/// @ingroup CoreFunction
/// @brief 지정된 DICOM 파일을 읽어 특정 데이터 타입(T)의 2D 이미지 버퍼로 반환합니다.
template <typename T>
inline typename rg::Image<T, 2>::Pointer rgLoadDicomT(const rg::String& filename, RgMemType memType = RgMemHost, int deviceID = 0)
{
	return std::dynamic_pointer_cast<rg::Image<T, 2>>(rgLoadDicom(filename, memType, deviceID));
}

/// @ingroup CoreFunction
/// @brief [성능 최적화] 지정된 DICOM 파일의 픽셀 데이터를 스킵하고, 2D 기하학적 메타데이터만 빠르게 추출합니다.
/// @details 대용량 폴더 스캔, 기하 정보(Geometry) 일관성 검증 등 픽셀 데이터가 필요 없는 상황에서 
/// I/O 병목을 제거하고 메모리를 절약하기 위해 사용합니다.
/// @param filename 메타데이터를 추출할 DICOM 파일의 절대/상대 경로.
/// @return 해상도(Size), 시작점(Origin), 픽셀 간격(Spacing), 방향 코사인(Direction Vector) 정보가 담긴 ImageInfo<2>::Pointer.
RIGELCORE_API rg::ImageInfo<2>::Pointer rgLoadDicomInfo2D(const rg::String& filename);

///@}

///-------------------------------------------------------------------------------------------------
/// @name DICOM 시리즈 (3D 볼륨) 간편 입출력 함수
///-------------------------------------------------------------------------------------------------
///@{

/// @ingroup CoreFunction
/// @brief 파일 경로 리스트를 받아 하나의 3D 볼륨 데이터로 로드합니다. (내부적으로 위치 기반 정렬 수행)
/// @param filenames 로드할 DICOM 파일 경로들의 벡터.
/// @param memType (Optional) 메모리 할당 장소.
/// @param deviceID (Optional) 장치 ID.
/// @return 정렬 및 결합이 완료된 3D 볼륨 버퍼 (BufferedImage3Ptr).
RIGELCORE_API rg::BufferedImage3Ptr rgLoadDicomVolume(const std::vector<rg::String>& filenames, RgMemType memType = RgMemHost, int deviceID = 0);

/// @ingroup CoreFunction
/// @brief 특정 폴더 경로를 받아 내부의 첫 번째 시리즈를 3D 볼륨 데이터로 로드합니다. (빠른 테스트용)
/// @param dirPath 스캔할 폴더 경로.
/// @param memType (Optional) 메모리 할당 장소.
/// @param deviceID (Optional) 장치 ID.
/// @return 해당 폴더에서 발견된 첫 번째 시리즈의 3D 볼륨 버퍼. 시리즈가 없으면 nullptr.
RIGELCORE_API rg::BufferedImage3Ptr rgLoadDicomVolumeFromDir(const rg::String& dirPath, RgMemType memType = RgMemHost, int deviceID = 0);

/// @ingroup CoreFunction
/// @brief 특정 타입(T)의 3D 볼륨으로 로드하는 템플릿 함수.
template <typename T>
inline typename rg::Image<T, 3>::Pointer rgLoadDicomVolumeT(const std::vector<rg::String>& filenames, RgMemType memType = RgMemHost, int deviceID = 0)
{
	rg::BufferedImage3Ptr baseVol = rgLoadDicomVolume(filenames, memType, deviceID);
	return std::static_pointer_cast<rg::Image<T, 3>>(baseVol);
}

///@}