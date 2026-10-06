#pragma once
#include "RgPipelineRunResult.h"
#include <memory>
#include <vector>

namespace rg
{
	/**
	 * @brief 진행 중인 Tool preview의 순서가 보존되는 메타데이터 항목이다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineProgressPreviewProperty
	{
		String Key; ///< 프로그램에서 식별할 안정적인 key.
		String DisplayName; ///< UI에 표시할 이름.
		String Value; ///< UI에 표시할 값.
	};

	/**
	 * @brief 진행 중인 Tool이 발행한 최신 표시 payload와 문맥을 보관한다.
	 *
	 * Generation은 실행 세대를, Revision은 같은 실행 안의 변경 순서를 식별한다.
	 * 발행자는 snapshot, ToolDisplayItem payload wrapper와 참조 데이터를 발행 후 수정하지
	 * 않아야 한다. 새 내용은 새 wrapper와 새 snapshot으로 발행한다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineProgressPreviewSnapshot
	{
		size_t Generation = 0; ///< 실행 세대.
		size_t Revision = 0; ///< 세대 안에서 단조 증가하는 revision.
		String Description; ///< preview 설명.
		std::vector<PipelineProgressPreviewProperty> Properties; ///< 표시 순서가 보존되는 속성.
		std::vector<ToolDisplayItem> DisplayItems; ///< transient 표시 항목.
	};

	using PipelineProgressPreviewSnapshotPtr = std::shared_ptr<const PipelineProgressPreviewSnapshot>;

	/**
	 * @brief 실행 중인 progress preview의 사용자 조정 옵션이다.
	 *
	 * 이 값은 runtime 상태이며 Tool parameter 저장, 복사, 직렬화 대상이 아니다.
	 * @ingroup Pipeline
	 */
	struct RIGELPIPELINE_API PipelineProgressPreviewRuntimeOptions
	{
		bool Enabled = false; ///< preview 발행을 사용하면 true이다.
		size_t UpdateInterval = 10; ///< 유효 callback 기준 발행 주기. 구현은 최소 1을 보장한다.
	};

	/**
	 * @brief 실행 중인 preview 옵션을 thread-safe하게 조회하고 변경하는 capability이다.
	 *
	 * UI 호출은 training worker를 기다리거나 무거운 변환을 수행하지 않아야 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineProgressPreviewRuntimeControl
	{
	public:
		virtual ~PipelineProgressPreviewRuntimeControl() = default;

		virtual PipelineProgressPreviewRuntimeOptions getOptions() const = 0;
		virtual void setOptions(const PipelineProgressPreviewRuntimeOptions& options) = 0;
	};

	using PipelineProgressPreviewRuntimeControlPtr = std::shared_ptr<PipelineProgressPreviewRuntimeControl>;

	/**
	 * @brief PipelineTool의 최신 progress preview를 제공하는 선택적 capability이다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineProgressPreviewProvider
	{
	public:
		virtual ~PipelineProgressPreviewProvider() = default;

		/**
		 * @brief 최신 불변 preview snapshot을 반환한다.
		 * @return 발행된 preview가 없으면 nullptr이다.
		 */
		virtual PipelineProgressPreviewSnapshotPtr getProgressPreviewSnapshot() const = 0;

		/**
		 * @brief 실행 중 조정 가능한 preview 옵션 capability를 반환한다.
		 * @return 지원하지 않으면 nullptr이다.
		 */
		virtual PipelineProgressPreviewRuntimeControlPtr getProgressPreviewRuntimeControl() const
		{
			return nullptr;
		}
	};
}
