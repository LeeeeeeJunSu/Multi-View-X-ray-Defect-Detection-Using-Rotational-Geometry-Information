#pragma once
#include "RgPipelineToolModuleProvider.h"
#include "Rigel/RgLibraryDef.h"
#include <vector>

// ---------------------------------------------------------------------------
//  PipelineTool 플러그인 규약 (v1)
//
//  호스트 앱(RigelPipeline 로더)과 플러그인 DLL(RigelSim 등)이 공유하는 단일
//  진실 공급원이다. 양측이 이 헤더의 같은 코드로 ABI 태그를 만들어, 태그가
//  정확히 일치할 때만 C++ 타입을 그대로 주고받는다(동일 툴셋·동일 Rigel
//  바이너리 전제).
//
//  ABI 태그 형식: "rgplugin-v<N>;rigel-<RG_VERSION>;<PLATFORM_TOOLSET>;x64;<debug|release>"
//  예: "rgplugin-v1;rigel-500;v142;x64;debug"
//
//  주의: 태그의 <PLATFORM_TOOLSET> 은 RgLibraryDef.h 규칙상 "VS2019(v142) 이상
//  호환 계열"을 뜻한다. VS2022(v143) 로 빌드해도 v142 로 표기되며(RgLibraryDef 가
//  _MSC_VER>=1920 을 모두 v142 로 정의), 이는 Rigel 배포 바이너리가 v142 ABI 를
//  기준으로 상호 호환됨을 전제로 한 의도된 표기다.
// ---------------------------------------------------------------------------

// 규약 버전의 단일 정의. 상수와 ABI 태그가 모두 이 매크로에서 나온다.
// 매크로는 네임스페이스를 타지 않으므로 rg 안에 두지 않는다 — 스코프를 갖는 것처럼
// 읽히면 다른 헤더에서 재정의될 때 원인을 찾기 어려워진다.
#define RG_PLUGIN_CONTRACT_VERSION 1

namespace rg
{
	/// @brief 플러그인 규약 버전. ABI 태그의 "rgplugin-v<N>" 부분과 일치한다.
	constexpr int PipelineToolPluginContractVersion = RG_PLUGIN_CONTRACT_VERSION;

	// 와이드 리터럴 접합용 헬퍼(호스트/플러그인 공통).
#define RG_PLUGIN_WIDEN_HELPER(x) L ## x
#define RG_PLUGIN_WIDEN(x) RG_PLUGIN_WIDEN_HELPER(x)

#ifdef _DEBUG
#define RG_PLUGIN_ABI_CONFIG L"debug"
#else
#define RG_PLUGIN_ABI_CONFIG L"release"
#endif

	/**
	 * @brief 이 빌드 구성의 플러그인 ABI 태그를 반환한다.
	 *
	 * 호스트와 플러그인이 동일한 이 인라인 함수를 컴파일해 태그를 생성하므로,
	 * 두 태그가 정확히 일치하면 CRT/Rigel DLL 호환이 보장된다. 컴파일 타임
	 * 매크로만으로 구성되어 프로세스 어디서든 동일 문자열을 돌려준다.
	 * @return 정적 저장 기간의 와이드 문자열. 예: L"rgplugin-v1;rigel-500;v142;x64;debug".
	 */
	inline const wchar_t* PipelineToolPluginAbiTag()
	{
		return L"rgplugin-v"
			RG_PLUGIN_WIDEN(RG_STRINGIFY(RG_PLUGIN_CONTRACT_VERSION))
			L";rigel-" RG_PLUGIN_WIDEN(RG_STRINGIFY(RG_VERSION))
			L";" RG_PLUGIN_WIDEN(RG_STRINGIFY(PLATFORM_TOOLSET))
			L";x64;" RG_PLUGIN_ABI_CONFIG;
	}

	/// @brief 플러그인 DLL 이 노출해야 하는 ABI 태그 조회 엔트리포인트 이름.
	constexpr const char* PipelineToolPluginAbiTagEntryName = "rgPipelineToolPluginAbiTag";

	/// @brief 플러그인 DLL 이 노출해야 하는 provider 조회 엔트리포인트 이름.
	constexpr const char* PipelineToolPluginProvidersEntryName = "rgGetPipelineToolProviders";

	/// @brief ABI 태그 조회 엔트리포인트의 함수 포인터 타입.
	using PipelineToolPluginAbiTagFn = const wchar_t* (*)();

	/// @brief provider 조회 엔트리포인트의 함수 포인터 타입.
	using PipelineToolPluginProvidersFn = bool (*)(std::vector<PipelineToolModuleProviderPtr>&);
}
