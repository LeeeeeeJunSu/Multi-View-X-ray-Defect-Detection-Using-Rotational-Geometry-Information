#pragma once
#include "RigelCore/RgImage.h"
#include "RigelCore/RgString.h"
#include <vector>

// FORBILD head LAC 볼륨을 X-ray simulation용 material-index 볼륨으로
// 분류한다. 외부와 연결된 저감쇠 영역은 공기, 내부 공동은 물로 구분한다.
RIGELSIM_API RgImage3bPtr classifyForbildHeadMaterials(
	RgImage3fPtr lacVolume,
	std::vector<rg::String>& materialNames);
