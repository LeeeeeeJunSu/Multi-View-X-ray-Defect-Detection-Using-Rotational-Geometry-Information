#pragma once
#include "RgPipelineToolModuleProvider.h"
#include "RigelCore/RgString.h"
#include <vector>

// ---------------------------------------------------------------------------
//  PipelineTool 플러그인 로더
//
//  플러그인 규약(RgPipelineToolPlugin.h)을 만족하는 DLL 을 동적 로드해
//  PipelineToolModuleProvider 목록을 얻는다. Job 역직렬화 전에(eager) 호출해야
//  플러그인이 제공하는 Tool/DataObject 정적 등록이 준비된다.
//
//  성공적으로 로드한 DLL 의 HMODULE 은 프로세스 종료까지 영구 핀 고정한다
//  (Tool/DataObject vtable 이 그 DLL 에 있으므로 FreeLibrary 금지).
//
//  [규약] 재진입 금지: 로더는 프로세스 전역 비재귀 뮤텍스로 직렬화된다. 따라서
//  플러그인 초기화 코드(엔트리포인트/정적 초기화/DllMain)에서 이 로더 함수를
//  다시 호출하면 자기 교착에 빠진다. 플러그인은 로더를 재호출하지 않아야 한다.
//
//  [의존성 해결] LoadLibraryEx 의 LOAD_LIBRARY_SEARCH_* 플래그는 PATH 를 배제하므로,
//  전이 의존성이 미해결(ERROR_MOD_NOT_FOUND)이면 앱의 일반 DLL 해석 규칙(PATH
//  포함)과 동일한 LoadLibraryW 로 한 번 더 시도한다. 즉 배포/개발 어느 레이아웃
//  이든 의존 DLL 이 DLL 폴더 또는 PATH 에 있으면 로드된다.
// ---------------------------------------------------------------------------

namespace rg
{
	/**
	 * @brief 플러그인 후보 하나의 로드 시도 결과 진단.
	 */
	struct RIGELPIPELINE_API PipelineToolPluginLoadDiagnostic
	{
		String Path;		///< 시도한 매니페스트(.rgplugin) 또는 DLL 경로.
		String ResolvedDll;	///< 실제 로드를 시도한 DLL 경로(매니페스트면 해석 결과).
		bool Loaded = false;	///< provider 확보에 성공했으면 true.
		String Message;		///< 실패/스킵 사유. 성공 시 요약.
	};

	/**
	 * @brief 명시한 DLL 파일 목록을 로드해 provider 를 수집한다.
	 * @param pluginDllPaths 로드할 DLL 경로 목록(주어진 순서대로 처리).
	 * @param diagnostics null 이 아니면 후보별 진단을 append 한다.
	 * @return 성공한 플러그인들이 제공한 provider 목록.
	 */
	RIGELPIPELINE_API std::vector<PipelineToolModuleProviderPtr> LoadPipelineToolPluginProviders(
		const std::vector<String>& pluginDllPaths,
		std::vector<PipelineToolPluginLoadDiagnostic>* diagnostics = nullptr);

	/**
	 * @brief 디렉토리에서 플러그인을 로드한다.
	 *
	 * 후보 순서는 *.rgplugin 매니페스트(파일명 정렬) → 직접 배치된 *.dll(파일명
	 * 정렬)이다. 같은 DLL 로 중복 해석되면 1회만 로드한다.
	 * @param directory 스캔할 디렉토리.
	 * @param diagnostics null 이 아니면 후보별 진단을 append 한다.
	 * @return 성공한 플러그인들이 제공한 provider 목록.
	 */
	RIGELPIPELINE_API std::vector<PipelineToolModuleProviderPtr> LoadPipelineToolPluginProvidersFromDirectory(
		const String& directory,
		std::vector<PipelineToolPluginLoadDiagnostic>* diagnostics = nullptr);

	/**
	 * @brief .rgplugin 매니페스트를 파싱해 대상 DLL 경로를 해석한다.
	 *
	 * 매니페스트는 텍스트 파일이며, 유효 내용은 DLL 경로 1줄이다. 빈 줄과 '#'
	 * 주석 줄은 무시하고, 첫 유효 줄을 대상 경로로 본다. 상대 경로는 매니페스트
	 * 파일 위치를 기준으로 해석한다. 대상 DLL 의 존재 여부는 검사하지 않는다.
	 * @param manifestPath .rgplugin 파일 경로.
	 * @param outResolvedDll 해석된 절대 DLL 경로(성공 시).
	 * @param outError 실패 사유(실패 시).
	 * @return 유효 경로를 해석했으면 true.
	 */
	RIGELPIPELINE_API bool TryResolvePipelineToolPluginManifest(
		const String& manifestPath,
		String& outResolvedDll,
		String& outError);
}
