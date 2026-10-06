#pragma once
#include "RgPipelineToolFactory.h"
#include <functional>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineToolRegistry);

	/**
	 * @brief PipelineToolFactory 목록을 관리하고 타입 ID로 Tool을 생성한다.
	 *
	 * PipelineToolRegistry는 Job 로드, UI Tool 목록 구성, 동적 Tool 생성의 중심 등록소이다.
	 * Factory는 Tool type ID별로 등록되며, 레지스트리는 category별 조회와 predicate 기반 복제를
	 * 제공해 기능별 Tool 집합을 분리할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolRegistry : public Object
	{
	public:
		using Self = PipelineToolRegistry;
		using Pointer = PipelineToolRegistryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineToolRegistry);

	public:
		/**
		 * @brief 전역 기본 Tool 레지스트리를 반환한다.
		 * @return 공유 레지스트리 인스턴스.
		 */
		static PipelineToolRegistryPtr Instance();

		/**
		 * @brief 기본 제공 Tool이 등록된 새 레지스트리를 생성한다.
		 * @return 새 기본 레지스트리.
		 */
		static PipelineToolRegistryPtr CreateDefault();

		/**
		 * @brief Tool 레지스트리를 소멸한다.
		 */
		~PipelineToolRegistry() override;

		/**
		 * @brief Factory를 등록한다.
		 * @param factory 등록할 Tool Factory.
		 * @return 등록에 성공하면 true이다.
		 */
		bool registerFactory(PipelineToolFactoryPtr factory);

		/**
		 * @brief 같은 Tool type ID가 없을 때만 Factory를 등록한다.
		 * @param factory 등록할 Tool Factory.
		 * @return 새로 등록되면 true이고, 이미 존재하면 false이다.
		 */
		bool registerFactoryIfMissing(PipelineToolFactoryPtr factory);

		/**
		 * @brief Tool type ID로 Factory 등록을 해제한다.
		 * @param toolTypeId 해제할 Tool type ID.
		 * @return 해제에 성공하면 true이다.
		 */
		bool unregisterFactory(const String& toolTypeId);

		/**
		 * @brief 등록된 모든 Factory를 제거한다.
		 */
		void clear();

		/**
		 * @brief 등록된 Factory 개수를 반환한다.
		 * @return Factory 개수.
		 */
		size_t numberOfFactories() const;

		/**
		 * @brief Tool type ID가 등록되어 있는지 확인한다.
		 * @param toolTypeId 확인할 Tool type ID.
		 * @return 등록되어 있으면 true이다.
		 */
		bool contains(const String& toolTypeId) const;

		/**
		 * @brief Tool type ID로 Factory를 조회한다.
		 * @param toolTypeId 조회할 Tool type ID.
		 * @return Factory 포인터. 없으면 nullptr이다.
		 */
		PipelineToolFactoryPtr getFactory(const String& toolTypeId) const;

		/**
		 * @brief Tool type ID로 Tool을 생성한다.
		 * @param toolTypeId 생성할 Tool type ID.
		 * @return 새 Tool 인스턴스. Factory가 없으면 nullptr이다.
		 */
		PipelineToolPtr createTool(const String& toolTypeId) const;

		/**
		 * @brief Tool type ID와 intensity parameter domain으로 Tool을 생성한다.
		 * @param toolTypeId 생성할 Tool type ID.
		 * @param imageIntensityParameterDomain Tool에 적용할 영상 intensity 파라미터 domain.
		 * @return 새 Tool 인스턴스. Factory가 없으면 nullptr이다.
		 */
		PipelineToolPtr createTool(const String& toolTypeId, PipelineImageIntensityParameterDomain imageIntensityParameterDomain) const;

		/**
		 * @brief 등록된 모든 Factory 목록을 반환한다.
		 * @return Factory 목록.
		 */
		std::vector<PipelineToolFactoryPtr> getFactories() const;

		/**
		 * @brief 지정한 category에 속한 Factory 목록을 반환한다.
		 * @param category 조회할 Tool category.
		 * @return category가 일치하는 Factory 목록.
		 */
		std::vector<PipelineToolFactoryPtr> getFactoriesByCategory(const String& category) const;

		/**
		 * @brief predicate를 만족하는 Factory만 포함한 레지스트리 복사본을 생성한다.
		 * @param predicate 포함 여부를 결정하는 함수.
		 * @return 필터링된 새 레지스트리.
		 */
		PipelineToolRegistryPtr cloneFiltered(std::function<bool(PipelineToolFactoryPtr)> predicate) const;

	protected:
		PipelineToolRegistry();

	private:
		std::vector<PipelineToolFactoryPtr> m_factories;
	};
}
