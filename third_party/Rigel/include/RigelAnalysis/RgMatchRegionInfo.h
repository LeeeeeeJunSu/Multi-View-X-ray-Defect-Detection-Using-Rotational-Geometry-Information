#pragma once
#include "RigelCore/RgImageBase.h"

// =====================================================================================
// RgMatchRegionInfo
//
// 매칭 결과(위치 + 자세)를 탐색 영상 위의 ImageInfo 로 바꾼다. 반환된 정보는 매치된
// 인스턴스가 놓인 영역을 물리 좌표로 그대로 기술하므로,
//   - 표시:  4 코너/Direction 을 그려 회전 박스로 쓸 수 있고
//   - 크롭:  Image::New(memType, info) 로 만든 영상에 rgImageCrop 을 걸면 템플릿과 같은
//            방향으로 정렬된 패치를 얻는다.
//
// Size 는 학습 템플릿 크기(픽셀/복셀)와 같고, Origin 은 템플릿 (0, 0[, 0]) 화소가 놓인
// 물리 위치다. Direction 열 j 는 템플릿 j 축이 향하는 방향, Spacing[j] 는 그 축의 물리 간격이다.
//
// 사용 흐름:
//   auto info = rgMatchRegionInfo(searchImage, result);
//   auto patch = RgImage2f::New(searchImage->getMemType(), info, searchImage->getDeviceID());
//   rgImageCrop(searchImage, patch.get());
//
// 주의: 탐색 영상의 spacing 이 이방(예: (1, 2))이고 매치에 회전이 있으면, 회전한 템플릿 축은
// 서로 직교하지 않게 되어 Direction 이 순수 회전 행렬이 아닐 수 있다(열 노름 분해라 각 열은
// 여전히 단위 벡터지만 열 사이 각이 90 도가 아니다). 크롭은 이 경우에도 정확하지만, Direction
// 을 각도로 되돌려 해석하는 표시 코드는 오차를 볼 수 있다.
// =====================================================================================

namespace rg
{
	class GeometricMatchingResult;
	class CorrMatching3Result;
}

///-------------------------------------------------------------------------------------------------
/// @ingroup AnalysisFunction
/// @brief	Converts a 2D matching result into the image information of the matched region.
///
/// 		Works for every algorithm that reports a rg::GeometricMatchingResult
/// 		(GeometricMatching, GeometricShapeMatching and CorrMatching).
///
/// @param	searchImage	The image the matching ran on (supplies Origin/Spacing/Direction).
/// @param	result	   	One matching result.
///
/// @return	Image information describing the matched region. Size equals the template size.

RIGELANALYSIS_API rg::ImageInfo<2>::Pointer rgMatchRegionInfo(const rg::ImageBase<2>* searchImage,
	const rg::GeometricMatchingResult& result);

///-------------------------------------------------------------------------------------------------
/// @ingroup AnalysisFunction
/// @brief	Converts a 3D matching result into the image information of the matched region.
///
/// @param	searchImage	The volume the matching ran on (supplies Origin/Spacing/Direction).
/// @param	result	   	One matching result.
///
/// @return	Image information describing the matched region. Size equals the template size.

RIGELANALYSIS_API rg::ImageInfo<3>::Pointer rgMatchRegionInfo(const rg::ImageBase<3>* searchImage,
	const rg::CorrMatching3Result& result);
