#pragma once

///-------------------------------------------------------------------------------------------------
/// @file RgToolFeatureMacro.h
/// @brief Tool/Factory 에 라이선스 술어를 붙이기 위한 매크로.
///
/// 배포 public header 안에서는 **선언만** 만든다(rgToolRequiresFeatures). 어떤 Feature 를
/// 요구하는지는 값이므로 cpp 쪽 매크로(rgToolRequiresFeaturesImpl)에만 나타난다.
/// 요구 Feature 를 헤더에 적으면 고객 SDK 헤더가 기능 지도를 그대로 노출하게 되고,
/// Feature 하나를 재배치할 때마다 배포 헤더가 바뀐다.
///
/// 이 헤더는 아무것도 include 하지 않는다. 매크로는 사용 지점에서 전개되므로 그때 이미
/// 보이는 선언(rg::String · rgSupportFeature · rgFeatureDisplayName)을 쓴다. RigelCore.h 를
/// 끌어오면 <windows.h> 와 STL 이 배포 헤더 전반으로 번진다.
///-------------------------------------------------------------------------------------------------

namespace rg
{
	class String;
}

///-------------------------------------------------------------------------------------------------
/// @brief 라이선스 술어 선언을 클래스에 추가한다. 배포 header 용 — 값이 없다.
///
/// @note 매크로가 끝난 뒤 접근 지정자는 public 으로 남는다(rgNewMacro 등과 같은 관례).
///       뒤이어 다른 접근 구역이 필요하면 명시적으로 다시 적는다.
#define rgToolRequiresFeatures()                                  \
	public:                                                       \
		bool isAvailableUnderCurrentLicense() const override;     \
		rg::String getLicenseRequirementMessage() const override;

///-------------------------------------------------------------------------------------------------
/// @brief 라이선스 술어의 실제 구현을 만든다. cpp 전용 — 요구 Feature 값이 여기에만 있다.
///
/// 메시지는 영어 제품명(rgFeatureDisplayName)과 영어 문장으로 조립한다. 현지화 프레임워크가
/// 없으므로 한국어 문장에 영어 제품명을 섞으면 그대로 굳는다.
///
/// @param ClassType Tool 또는 Factory 클래스 이름(네임스페이스 한정 가능).
/// @param FEATURE   요구하는 rg::RilFeatureConstants 값.
#define rgToolRequiresFeaturesImpl(ClassType, FEATURE)            \
	bool ClassType::isAvailableUnderCurrentLicense() const        \
	{                                                             \
		return rgSupportFeature(FEATURE);                         \
	}                                                             \
	rg::String ClassType::getLicenseRequirementMessage() const    \
	{                                                             \
		if (rgSupportFeature(FEATURE))                            \
			return rg::String();                                  \
		return rg::String(L"Requires license feature: ")          \
			+ rgFeatureDisplayName(FEATURE);                      \
	}

///-------------------------------------------------------------------------------------------------
/// @brief 라이선스 요구가 없음을 명시적으로 선언한다.
///
/// 요구가 없으면 감출 값도 없으므로 배포 헤더에 인라인으로 두어도 된다. 보통은 그냥
/// 인라인 정의를 적으면 되고, 이 매크로는 **클래스 본문 전체를 만들어 내는 매크로**
/// (예: RG_DECLARE_EDGE_FACTORY)에 선언을 인자로 넘겨야 할 때 쓴다 — 중괄호 본문은
/// 매크로 인자로 넘기기 어렵다.
#define rgToolNoFeature()                                         \
	public:                                                       \
		bool isAvailableUnderCurrentLicense() const override { return true; }
