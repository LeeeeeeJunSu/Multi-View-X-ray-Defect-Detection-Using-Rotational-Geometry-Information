#pragma once
#include "ForbildPhantomSourceTool.h"
#include "XrayImageSimulationTool.h"
#include "XrayMaterialAssignmentTool.h"
#include "XraySpectrumSimulationTool.h"
#include "XrayScatterKernelSimulationTool.h"
#include "RigelPipeline/RgPipelineToolModuleProvider.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"

// ---------------------------------------------------------------------------
//  RigelSim PipelineTool 등록
//
//  RigelSim 이 제공하는 PipelineTool 들을 레지스트리에 등록하는 provider 와,
//  호스트 앱이 이 DLL 을 동적 로드해 provider 를 얻는 플러그인 C 엔트리포인트를
//  제공한다. 플러그인 로더(RigelPipeline)와 RVS 연동은 후속 이슈(P2)에서
//  추가하며, 이 엔트리포인트 시그니처가 그 규약의 원형이다.
//
//  정적 링크 소비자는 builder->addProvider(CreateRigelSimPipelineToolProvider())
//  한 줄로 등록할 수 있다.
// ---------------------------------------------------------------------------

RIGELSIM_API void RegisterBuiltInRigelSimTools(rg::PipelineToolRegistryPtr registry);
RIGELSIM_API rg::PipelineToolModuleProviderPtr CreateRigelSimPipelineToolProvider();

// 플러그인 C 엔트리포인트. extern "C" 는 이름 맹글링만 제거하며, 호스트와
// 플러그인이 동일 툴셋·동일 Rigel 바이너리(_install)를 공유하는 전제라
// C++ 타입을 그대로 주고받는다. 전제 검증은 ABI 태그 비교로 한다.
extern "C"
{
	// "rgplugin-v1;rigel-<버전>;<툴셋>;x64;<debug|release>" 형식(규약 헤더
	// RgPipelineToolPlugin.h 의 공용 헬퍼로 생성). 호스트와 정확히 일치해야
	// 로드를 허용한다(불일치 = CRT/Rigel DLL 비호환).
	RIGELSIM_API const wchar_t* rgPipelineToolPluginAbiTag();

	// 이 모듈이 제공하는 provider 목록을 채운다. 성공 시 true.
	RIGELSIM_API bool rgGetPipelineToolProviders(std::vector<rg::PipelineToolModuleProviderPtr>& outProviders);
}
