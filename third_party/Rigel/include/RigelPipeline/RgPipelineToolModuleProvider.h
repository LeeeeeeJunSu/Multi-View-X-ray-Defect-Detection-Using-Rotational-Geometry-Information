#pragma once
#include "RgPipelineToolRegistry.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineToolModuleProvider);
	rgPointerDeclaration(PipelineToolRegistryBuilder);

	/**
	 * @brief 특정 모듈이 제공하는 PipelineTool들을 레지스트리에 등록하는 확장 지점.
	 *
	 * PipelineToolModuleProvider는 RigelPipeline 자체 또는 외부 모듈이 자신의 Tool Factory들을
	 * PipelineToolRegistry에 일괄 등록할 수 있게 한다. RegistryBuilder는 여러 provider를 모아
	 * 목적에 맞는 Tool 레지스트리를 구성한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolModuleProvider : public Object
	{
	public:
		using Self = PipelineToolModuleProvider;
		using Pointer = PipelineToolModuleProviderPtr;

		rgClassNameMacro(PipelineToolModuleProvider);

	public:
		/**
		 * @brief Tool module provider를 소멸한다.
		 */
		~PipelineToolModuleProvider() override;

		/**
		 * @brief provider가 대표하는 모듈 ID를 반환한다.
		 * @return 모듈 식별자.
		 */
		virtual String getModuleId() const = 0;

		/**
		 * @brief provider 표시 이름을 반환한다.
		 * @return UI 또는 로그에 표시할 이름.
		 */
		virtual String getDisplayName() const;

		/**
		 * @brief 모듈이 제공하는 Tool Factory들을 레지스트리에 등록한다.
		 * @param registry Factory를 등록할 대상 레지스트리.
		 */
		virtual void registerTools(PipelineToolRegistryPtr registry) const = 0;

	protected:
		PipelineToolModuleProvider();
	};

	/**
	 * @brief 여러 Tool module provider를 조합해 PipelineToolRegistry를 생성한다.
	 *
	 * PipelineToolRegistryBuilder는 provider 등록 순서대로 registerTools()를 호출해 새 레지스트리를
	 * 만든다. 애플리케이션은 이 Builder로 기본 Tool과 선택 모듈 Tool을 분리해 구성할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolRegistryBuilder : public Object
	{
	public:
		using Self = PipelineToolRegistryBuilder;
		using Pointer = PipelineToolRegistryBuilderPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineToolRegistryBuilder);

	public:
		/**
		 * @brief Tool registry builder를 소멸한다.
		 */
		~PipelineToolRegistryBuilder() override;

		/**
		 * @brief Tool module provider를 추가한다.
		 * @param provider 추가할 provider.
		 * @return 추가에 성공하면 true이다.
		 */
		bool addProvider(PipelineToolModuleProviderPtr provider);

		/**
		 * @brief 등록된 모든 provider를 제거한다.
		 */
		void clearProviders();

		/**
		 * @brief 등록된 provider 개수를 반환한다.
		 * @return provider 개수.
		 */
		size_t numberOfProviders() const;

		/**
		 * @brief 등록된 provider들로 Tool 레지스트리를 생성한다.
		 * @return 새 Tool 레지스트리.
		 */
		PipelineToolRegistryPtr build() const;

	protected:
		PipelineToolRegistryBuilder();

	private:
		std::vector<PipelineToolModuleProviderPtr> m_providers;
	};

	/**
	 * @brief RigelPipeline 기본 제공 Tool provider를 생성한다.
	 *
	 * @note 이 provider 의 Factory 들은 **어느 모듈 배정 테스트에도 잡히지 않는다** — 모듈
	 * 테스트는 자기 모듈 레지스트리만 훑기 때문이다. 그래서 전용 커버리지 테스트를 둔다.
	 * 배정 테스트: RigelPipeline.Tests/Testcases/RgPipelineToolLicenseTests.cpp
	 * (EveryBuiltInFactoryWithARequirementIsListedInThisTest)
	 * @note 모듈 목록의 정본은 RigelVisionStudio/RigelVisionStudio/RgVisionStudioDomain.cpp 의
	 * CreateStudioPipelineToolRegistry() 다. 거기서 동적으로 붙는 플러그인 Factory 는 구조상
	 * 어느 배정 테스트에도 잡히지 않는다(범위 밖).
	 * @return 기본 제공 Tool provider.
	 */
	RIGELPIPELINE_API PipelineToolModuleProviderPtr CreateBuiltInPipelineToolProvider();
}
