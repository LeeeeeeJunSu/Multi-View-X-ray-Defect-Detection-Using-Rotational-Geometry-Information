///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RigelCore.h

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

#include <array>
#include <vector>
#include <queue>
#include <map>
#include <list>
#include <functional>
#include <algorithm>

#include <memory>
#include <utility>
#include <initializer_list>

#include <cassert>
#include <exception>

#include <thread>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <atomic>

#ifdef RIGELCORE_EXPORTS
#	define RIGELCORE_API __declspec(dllexport)
#else
#	define RIGELCORE_API __declspec(dllimport)
#	ifndef __RIGELCORE_LINKAGE__
#	define __RIGELCORE_LINKAGE__
#include "Rigel/RgLibraryDef.h"
__RG_LINK_LIBRARY__("RigelCore")
#	endif
#endif


#pragma warning(disable:4275)
#pragma warning(disable:4251)




#include "half.hpp"
#include "RgBasicDefs.h"
#include "RgMacro.h"
#include "RgString.h"
// RgSerialization.h 는 다른 cereal 헤더보다 먼저 include 해야 한다.
// (nvcc EDG 제약: RgSerialization.h 의 소비자용 dllimport StaticObject 인스턴스화가
//  cereal 헤더의 암시적 인스턴스화보다 앞서야 함 — RgSerialization.h 상단 주석 참조)
#include "RgSerialization.h"
#include "cereal/types/map.hpp"
#include "cereal/types/vector.hpp"
#include "cereal/access.hpp"
#include "RgMath.hpp"
#include "RgVersion.h"
#include "RgCrtLib.h"

// Basic Data structure
#include "RgRGB.hpp"
#include "RgSize.hpp"
#include "RgVector.hpp"
#include "RgOffset.hpp"
#include "RgPoint.hpp"
#include "RgIndex.hpp"
#include "RgComplex.hpp"
#include "RgVectorTypes.hpp"
#include "RgBox.hpp"
#include "RgLine.hpp"
#include "RgLineSegment.hpp"
#include "RgSphere.hpp"
#include "RgRotatedBox.hpp"
#include "RgCylinder.h"
#include "RgMatrix.hpp"
#include "RgMatrixX.h"
#include "RgMatrixOperations.h"
#include "RgStatistics.hpp"

#include "RgObject.h"
#include "RgUtil.h"
#include "RgConsole.h"
#include "RgStopwatch.h"
#include "RgTime.h"
#include "RgSignal.hpp"
#include "RgFilePath.h"
#include "RgDirectory.h"
#include "RgStringTable.h"
#include "RgException.h"
#include "RgCoordinateSpaceDefs.h"
#include "RgCoordinateSpaceTree.h"
#include "RgStream.h"
#include "RgImage.h"
#include "RgMaskImage.h"
#include "RgImageTexture.h"
#include "RgHistogram.h"
#include "RgHasp.h"
#include "RgImageComplexOperation.h"
#include "RgImageVectorOperation.h"
#include "RgComputationDevices.h"

#include "RgGeometricOperations.hpp"
#include "RgImageIO.h"
#include "RgFeatureDefs.h"
#include "RgLog.h"

namespace rg 
{ 
	class GlobalResource; 

	/// @ingroup CoreEnum
	/// @brief	A Language.
	enum class Language 
	{
		English,	///< English
		Korean		///< Koream
	};

	/// @ingroup CoreClass
	/// @brief Options for initializing Rigel Imaging Library.
	struct InitOptions
	{
		Language language = Language::English;
		bool ignoreCudaMinorCheck = false;

		std::wstring logDirectory = L""; ///< Empty uses RIGEL_DIR\Log or the OS temporary directory.
		int logRetentionDays = 30;       ///< Negative value disables deletion.
		RgLogLevel logLevel = RgLogNotice;

		///-------------------------------------------------------------------------------------------------
		/// 사람이 화면 앞에 있는가. **기본값은 참이며 그때 동작은 종전과 완전히 같다.**
		///
		/// 라이선스가 없을 때 rgCheckFeature 는 모달 대화상자를 띄우고 프로세스를 끝낸다.
		/// 화면이 없는 곳 - 배치 처리·서비스·CI - 에서는 그 창을 닫을 주체가 없어 **프로세스가
		/// 그대로 멈춘다.** 거짓으로 두면 창 대신 예외를 던져 호출자가 판단하게 한다.
		///
		/// 자동으로 판정하지 않는 이유: Windows 에는 믿을 만한 판정이 없다. 윈도우 스테이션
		/// 가시성으로 서비스는 잡히지만 사용자 세션에서 도는 CI 에이전트는 잡히지 않는다.
		/// 틀린 자동 판정은 창이 떠야 할 곳에서 안 뜨거나 그 반대를 만들므로, 아는 쪽이
		/// 말하게 한다.
		bool interactiveSession = true;
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Initializes Rigel Imaging Library
/// 		An application using RIL must first call the rgInit function before using any other RIL function. Check license and initialize other libraries.
///			
/// @param	language				(Optional) The language.
/// @param	ignoreCudaMinorCheck	(Optional) If true, ignore the minor version check of CUDA runtime. (11.8 -> 11.x)

RIGELCORE_API void rgInit(rg::Language language = rg::Language::English, bool ignoreCudaMinorCheck = false);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Initializes Rigel Imaging Library with explicit options.
///
/// @param	options					Initialization options including language, CUDA check, log directory, retention, log level, and interactive session.
RIGELCORE_API void rgInit(const rg::InitOptions& options);

using RgExitCallback = void(*)();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	rgExit 시작 시 호출할 종료 callback을 등록한다.
/// 		동일 callback은 한 번만 등록되며, rgExit가 시작된 뒤에는 등록할 수 없다.
///
/// @param	callback	종료 callback. 발생한 예외는 기록되고 다음 callback을 계속 호출한다.
/// @return	등록되었거나 이미 등록된 callback이면 true, 등록할 수 없으면 false.
RIGELCORE_API bool rgRegisterExitCallback(RgExitCallback callback);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	The rgExit() function is used when all RIL usage is finished and the application is terminated. Clean up and return all resources. After this function is called, RIL functions cannot be used.
RIGELCORE_API void rgExit();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Check if RIL is initialized. true if initialized.
RIGELCORE_API bool rgInitialized();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Changes Rigel daily log directory at runtime. If logDirectory is empty, the default log directory is used.
RIGELCORE_API void rgSetLogDirectory(const std::wstring& logDirectory, int logRetentionDays = 30);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Changes Rigel global log level at runtime.
RIGELCORE_API void rgSetLogLevel(RgLogLevel level);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Gets Rigel global log level.
RIGELCORE_API RgLogLevel rgGetLogLevel();


RIGELCORE_API bool rgSupportFeature(rg::RilFeatureConstants feature);


RIGELCORE_API void rgCheckFeature(rg::RilFeatureConstants feature, bool bExitIfFeatureNotFound);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	기능(feature)의 표시용 제품명을 돌려준다.
///
/// 		enum 이름을 자동 변환하지 않는다 — 큐레이션된 언어 중립(영어) 제품명 표다.
/// 		이름은 enum 순서가 아니라 제품 체계를 따른다. 예: RIL_CT 는 "Rad",
/// 		RIL_IRT 은 "Rad Advanced / Iterative Reconstruction", RIL_PRO 는 "Pro".
/// 		자동 생성하면 enum 을 손볼 때마다 사용자 대면 문구가 조용히 따라 바뀐다.
///
/// 		문장은 조립하지 않는다. 제품명만 돌려주고 "무엇이 필요하다"는 문장은 호출부가 만든다.
/// 		현지화 프레임워크가 없어, 여기서 문장을 만들면 언어가 한쪽으로 굳는다.
///
/// @param	feature	조회할 기능.
/// @return	표에 등록된 제품명. 등록되지 않았거나 범위를 벗어나면 "Feature ID : <n>" 폴백.
RIGELCORE_API rg::String rgFeatureDisplayName(rg::RilFeatureConstants feature);


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	보유한 기능을 "없는 것처럼" 만든다. 라이선스 게이트 동작을 검증하기 위한 수단이다.
///
/// 		억제는 되돌리는 방향으로만 동작한다 — 끄는 것만 되고 켜는 것은 불가능하다.
/// 		따라서 라이선스 우회 경로가 되지 않으며, 없는 기능을 이 함수로 얻을 수 없다.
///
/// 		용도: 개발 장비는 대개 상위 라이선스를 갖고 있어 "고객이 그 기능을 못 쓰는 상태"를
/// 		재현할 방법이 없다. 게이트를 추가·이동한 뒤 실제로 막히는지 확인하려면 이 함수가 필요하다.
///
/// @param	feature		억제할 기능
/// @param	suppressed	true 면 억제, false 면 해제
RIGELCORE_API void rgSuppressFeature(rg::RilFeatureConstants feature, bool suppressed);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	해당 기능이 억제된 상태인지 돌려준다.
RIGELCORE_API bool rgIsFeatureSuppressed(rg::RilFeatureConstants feature);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	모든 억제를 해제한다.
RIGELCORE_API void rgClearFeatureSuppressions();




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	범위 안에서만 기능을 억제하고, 벗어나면 직전 상태로 되돌린다.
	///
	/// 		직전 상태로 되돌리므로 중첩해도 안전하다. 테스트가 예외로 빠져나가도 억제가
	/// 		남지 않는다 — 억제가 새면 뒤따르는 테스트가 엉뚱한 이유로 실패한다.
	class ScopedFeatureSuppression
	{
	public:
		explicit ScopedFeatureSuppression(rg::RilFeatureConstants feature)
			: m_feature(feature), m_previous(rgIsFeatureSuppressed(feature))
		{
			rgSuppressFeature(feature, true);
		}

		~ScopedFeatureSuppression()
		{
			rgSuppressFeature(m_feature, m_previous);
		}

		ScopedFeatureSuppression(const ScopedFeatureSuppression&) = delete;
		ScopedFeatureSuppression& operator=(const ScopedFeatureSuppression&) = delete;

	private:
		rg::RilFeatureConstants m_feature;
		bool m_previous;
	};
}


RIGELCORE_API void rgRegisterGlobalResource(rg::GlobalResource* val);


RIGELCORE_API bool rgActivateSoftware(rg::String code);

RIGELCORE_API bool rgDeactivateSoftware(rg::String code);

RIGELCORE_API bool rgIsActivatedSoftware();

RIGELCORE_API rg::String rgCurrentHardwareID();

RIGELCORE_API rg::String rgBindingHardwareID();
