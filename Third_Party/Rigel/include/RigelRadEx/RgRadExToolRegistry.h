#pragma once
#include "RigelPipeline/RgPipelineToolModuleProvider.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"

namespace rg
{
	RIGELRADEX_API void RegisterBuiltInRadExTools(PipelineToolRegistryPtr registry);
	/// @note 라이선스 술어 배정은 아래 테스트가 전수로 확인한다.
	/// 배정 테스트: RigelRadEx.Tests/Testcases/RgToolLicenseAssignmentTests.cpp
	/// @warning 이 provider 는 RgVisionStudioDomain.cpp 의 CreateStudioPipelineToolRegistry()
	/// 목록에 **없다**. VisionStudio 가 아닌 소비자(RigelRadWidget 등)가 직접 조립한다.
	RIGELRADEX_API PipelineToolModuleProviderPtr CreateRadExToolProvider();
}
