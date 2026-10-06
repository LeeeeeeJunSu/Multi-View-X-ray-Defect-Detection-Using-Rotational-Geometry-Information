#pragma once

#include "RgRadApi.h"
#include "RigelCore/RigelCore.h"
#include "RigelPipeline/RgPipelineApi.h"
#include "RigelPipeline/RgPipelineToolModuleProvider.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"

namespace rg
{
	namespace rad
	{
		RIGELRAD_API void RegisterBuiltInRadPipelineTools(
			PipelineToolRegistryPtr registry);
		/// @note 이 provider 가 등록하는 Factory 의 라이선스 술어 배정은 아래 테스트가 전수로
		/// 확인한다. 모듈 목록의 완전성은 provider 조립의 정본인
		/// RigelVisionStudio/RigelVisionStudio/RgVisionStudioDomain.cpp 의
		/// CreateStudioPipelineToolRegistry() 와 대조한다.
		/// 배정 테스트: RigelRad.Tests/Testcases/RgToolLicenseAssignmentTests.cpp
		RIGELRAD_API PipelineToolModuleProviderPtr
			CreateRadPipelineToolProvider();
	}
}
