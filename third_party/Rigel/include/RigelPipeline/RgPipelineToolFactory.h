#pragma once
#include "RgPipelineTool.h"
// 값을 갖지 않는 매크로 전용 헤더다(include 없음). 파생 Factory 가
// rgToolRequiresFeatures() 를 쓰려면 필요하므로 여기서 한 번만 끌어둔다.
#include "RigelCore/RgToolFeatureMacro.h"

namespace rg
{
	rgPointerDeclaration(PipelineToolFactory);

	/**
	 * @brief PipelineTool 인스턴스를 타입 ID 기반으로 생성하는 추상 Factory.
	 *
	 * PipelineToolFactory는 ToolRegistry에 등록되어 저장된 Job을 복원하거나 UI Tool 목록에서
	 * 새 Tool을 만들 때 사용된다. 파생 Factory는 고유한 Tool type ID를 제공하고, create()에서
	 * 실행 가능한 Tool 인스턴스를 생성해야 한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineToolFactory : public Object
	{
	public:
		using Self = PipelineToolFactory;
		using Pointer = PipelineToolFactoryPtr;

		rgClassNameMacro(PipelineToolFactory);

	public:
		/**
		 * @brief Tool Factory를 소멸한다.
		 */
		~PipelineToolFactory() override;

		/**
		 * @brief 이 Factory가 생성하는 Tool 타입 ID를 반환한다.
		 * @return 저장/복원과 레지스트리 조회에 사용하는 Tool 타입 ID.
		 */
		virtual String getToolTypeId() const = 0;

		/**
		 * @brief 기본 intensity parameter domain으로 Tool을 생성한다.
		 * @return 새 Tool 인스턴스.
		 */
		virtual PipelineToolPtr create() const = 0;

		/**
		 * @brief 지정한 intensity parameter domain으로 Tool을 생성한다.
		 * @param imageIntensityParameterDomain Tool에 적용할 영상 intensity 파라미터 domain.
		 * @return 새 Tool 인스턴스.
		 */
		virtual PipelineToolPtr create(PipelineImageIntensityParameterDomain imageIntensityParameterDomain) const;

		/**
		 * @brief UI 표시와 메타데이터 조회에 사용할 prototype Tool을 생성한다.
		 * @return prototype Tool 인스턴스.
		 */
		virtual PipelineToolPtr createPrototype() const;
		virtual bool isVisibleInToolList() const;

		/**
		 * @brief 현재 라이선스에서 이 Factory 가 만드는 Tool 이 가용한지 반환한다.
		 *
		 * @details 순수 가상이다 — 새 Factory 에서 빠뜨리면 컴파일이 실패한다. 기본 구현을 두면
		 * 선언을 잊은 Factory 가 조용히 "항상 가용"으로 흘러가고, 그 누락은 라이선스가 없는
		 * 고객 장비에서만 드러난다.
		 *
		 * @note 이 계층은 집행이 아니라 **메타데이터**다. 실제 집행은 알고리즘 진입점의
		 * rgSupportFeature() 게이트가 한다. 여기 선언이 틀려도(너무 넓거나 너무 좁아도)
		 * 알고리즘 게이트가 막으므로 라이선스가 새지 않는다. 이 값은 UI 가 "왜 못 쓰는지"를
		 * 미리 보여 주기 위한 것이다.
		 *
		 * @return 현재 라이선스로 실행 가능하면 true 이다.
		 */
		virtual bool isAvailableUnderCurrentLicense() const = 0;

		/**
		 * @brief 미가용 사유를 사용자 표시용 문자열로 반환한다.
		 * @return 미가용 사유. 가용하거나 사유를 제공하지 않으면 빈 문자열이다.
		 */
		virtual String getLicenseRequirementMessage() const;

	protected:
		PipelineToolFactory();
	};
}
