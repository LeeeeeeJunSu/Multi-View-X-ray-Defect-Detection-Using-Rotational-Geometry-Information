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
/// 		RIL_IRT 은 "Rad Advanced / Iterative Reconstruction",
/// 		RIL_XIQ 는 "Xray Image Quality - Measurement / Enhancement".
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


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	지금 실행 중인 RigelCore 에 라이선스 보호가 적용되어 있는지 돌려준다.
///
/// 		답하는 것은 **바이너리의 상태 하나**다 — 라이선스를 보유했는지, 활성화됐는지,
/// 		동글이 꽂혀 있는지와는 무관하다. 보호는 빌드 이후 별도 후처리 단계에서만 적용되므로,
/// 		로컬 개발 빌드는 항상 거짓이고 배포본은 참이다.
///
/// 		**이 값이 거짓이면 라이선스 SDK 호출이 전부 에뮬레이션으로 간다.** 활성화·등록 상태
/// 		조회가 설정 파일(WinlicenseSDK.ini)의 값을 그대로 돌려주므로 성공한 것처럼 보이지만
/// 		실제로는 아무것도 설치되지 않는다. 그 차이를 사용자에게 알려야 하는 화면
/// 		(예: 라이선스 활성기)이 이 함수를 쓴다.
///
/// 		**rgInit() 전에도 부를 수 있다 — 초기화 상태와 무관하다.** 이 헤더의 다른 함수는
/// 		대개 rgInit() 이후를 전제하지만, 이 함수는 그렇지 않다. rgInit() 자체가 실패하는
/// 		상황을 진단하려는 호출자가 바로 이 답을 필요로 하기 때문이다.
///
/// @return	보호가 적용된 바이너리면 true.
RIGELCORE_API bool rgLicenseProtectionActive();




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


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	소프트웨어 라이선스 활성화·해제의 결과. rgActivateSoftwareEx() 가 채운다.
	///
	/// 		**서버 응답을 되살리기 위한 구조체다.** 종전 rgActivateSoftware() 는 실패를
	/// 		숫자 두 개(Status·WinsockError)로만 알렸고, WinLicense 가 돌려준 서버 응답은
	/// 		받아 두고도 한 번도 쓰이지 않았다. 사용자에게 실제 사유를 보여주려면 그 문자열이
	/// 		호출자까지 와야 한다.
	struct RIGELCORE_API ActivationResult
	{
		///-------------------------------------------------------------------------------------------------
		/// SDK 가 돌려준 wlActivation* 원본 값.
		///
		/// **기본값이 0 이 아니다.** wlActivationOk 가 0 이라 0 을 "아직 채우지 않았다"로 쓸 수
		/// 없다. 호출 전에 성공으로 읽히면 실패가 성공으로 보고된다.
		int Status = -1;

		/// Winsock 오류 번호. 서버에 닿지 못한 경우에만 의미가 있다.
		int WinsockError = 0;

		///-------------------------------------------------------------------------------------------------
		/// 서버가 돌려준 응답 원문.
		///
		/// **UTF-8 로 디코드한다.** 보내는 쪽이 UTF-8 로 인코딩하므로 현재 ANSI 코드페이지로
		/// 읽으면 한글 Windows 에서 깨진다.
		String ServerOutput;
	};
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	소프트웨어 라이선스를 활성화하고 결과를 구조체로 돌려준다. **예외를 던지지 않는다.**
///
/// 		out 은 **성공·실패 양쪽에서** 채운다 — WLRegActivateSoftware 는 두 경우 모두
/// 		서버 응답 버퍼를 받는다.
///
/// 		실패 로그(rg::LogError)는 여기서 한 번만 남긴다. rgActivateSoftware() 는 이
/// 		함수에 위임하고 같은 문장으로 예외만 던진다.
///
/// @param	code	활성화 코드.
/// @param	out		결과를 받을 구조체.
/// @return	활성화에 성공했으면 true.
RIGELCORE_API bool rgActivateSoftwareEx(rg::String code, rg::ActivationResult& out);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	소프트웨어 라이선스를 해제하고 결과를 구조체로 돌려준다. **예외를 던지지 않는다.**
/// @see	rgActivateSoftwareEx
RIGELCORE_API bool rgDeactivateSoftwareEx(rg::String code, rg::ActivationResult& out);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	소프트웨어 라이선스를 활성화한다.
///
/// 		**실패는 예외로만 알린다. false 를 돌려주지 않는다.** 호출자들이 반환값에 else 를
/// 		두지 않고 쓰고 있어, 실패를 false 로 바꾸면 실패가 조용해진다.
/// 		실패 사유를 화면에 표시해야 하면 rgActivateSoftwareEx() 를 쓴다.
RIGELCORE_API bool rgActivateSoftware(rg::String code);

/// @ingroup CoreFunction
/// @brief	소프트웨어 라이선스를 해제한다. 실패 시 예외를 던진다.
/// @see	rgActivateSoftware
RIGELCORE_API bool rgDeactivateSoftware(rg::String code);

RIGELCORE_API bool rgIsActivatedSoftware();

RIGELCORE_API rg::String rgCurrentHardwareID();

RIGELCORE_API rg::String rgBindingHardwareID();


///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	활성화 코드를 이 장비에 보관한다. **해제(Deactivate)의 유일한 입력원이다.**
///
/// 		WinLicense SDK 에는 설치된 라이선스에서 활성화 코드를 되찾는 API 가 없는데,
/// 		해제는 그 코드를 필수 인자로 받는다. 활성화할 때 남겨 두지 않으면 고객은 PC 를
/// 		폐기·교체할 때 자기 라이선스를 회수할 수 없고, 서버의 동시 사용 자리도 돌아오지 않는다.
///
/// 		**보관 위치를 호출자에게 노출하지 않는다.** 라이선스 파일 위치 규약을 아는 것은
/// 		RigelCore 뿐이고, 앱이 그 규약의 사본을 갖는 순간 둘이 갈린다.
///
/// 		**평문으로 둔다.** 코드만으로는 다른 장비에서 쓸 수 없다 - 서버가 활성화 시
/// 		하드웨어 지문에 묶어 라이선스를 굽는다.
///
/// 		코드는 보관 전에 정규화된다(BOM·개행 제거, 앞뒤 공백 제거). 호출자가 다듬었는지
/// 		여부와 무관하게 파일은 하나의 형태가 된다.
///
/// @param	code	보관할 활성화 코드.
/// @return	보관했으면 true. **실패를 활성화 실패로 다루지 않는다** - 라이선스는 이미
/// 		설치됐고, 쓰기 권한이 없는 설치 경로에서는 조용히 실패할 수 있다.
/// 		호출자는 사용자에게 한 줄 알리는 데 그친다
RIGELCORE_API bool rgStoreActivationCode(const rg::String& code);

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	이 장비에 보관된 활성화 코드를 읽는다.
///
/// 		**이 기능은 소급되지 않는다.** 도입 이전에 활성화한 장비에는 보관된 코드가 없어
/// 		빈 문자열이 나온다. 그 경우 사용자는 발급 메일의 코드를 직접 붙여 넣어야 한다.
///
/// @return	보관된 코드. 없거나 읽지 못하면 빈 문자열.
/// @see	rgStoreActivationCode
RIGELCORE_API rg::String rgLoadActivationCode();

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	보관된 활성화 코드를 지운다. 해제에 성공한 뒤 부른다.
///
/// 		**해제에 실패했을 때는 부르지 않는다.** 실패의 다수는 재시도로 풀리는데
/// 		(네트워크·서버 일시 오류) 코드를 지우면 재시도할 수단 자체가 사라진다.
///
/// @return	지웠거나 애초에 없었으면 true.
/// @see	rgStoreActivationCode
RIGELCORE_API bool rgClearActivationCode();
