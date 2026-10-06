#pragma once
#include "RgPipelineDataObject.h"
#include "RigelCore/RgParameterBase.h"

namespace rg
{
	rgPointerDeclaration(PipelineParameterDataObject);

	/**
	 * @brief 도구 파라미터 값을 파이프라인 입력 데이터로 전달한다.
	 *
	 * PipelineParameterDataObject는 ParameterBase 계층의 값을 DataObject로 감싸서 터미널을 통해
	 * 다른 Tool에 전달할 수 있게 한다. 원본 파라미터 포인터를 그대로 보관할 수도 있고,
	 * setParameterCopy()를 통해 값 복사본을 보관하여 외부 파라미터 수명과 분리할 수도 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineParameterDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineParameterDataObject;
		using Pointer = PipelineParameterDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineParameterDataObject);

	public:
		/**
		 * @brief 파라미터 데이터 객체를 소멸한다.
		 */
		~PipelineParameterDataObject() override;

		/**
		 * @brief 보관 중인 파라미터를 반환한다.
		 * @return 파라미터 포인터. 설정되지 않았으면 nullptr이다.
		 */
		ParameterBasePtr getParameter() const;

		/**
		 * @brief 파라미터 포인터를 직접 설정한다.
		 * @param parameter 파이프라인으로 전달할 파라미터 객체.
		 */
		void setParameter(ParameterBasePtr parameter);

		/**
		 * @brief 파라미터 값을 복사해 독립 파라미터 객체로 설정한다.
		 * @param parameter 복사할 원본 파라미터.
		 */
		void setParameterCopy(const ParameterBase& parameter);

	protected:
		PipelineParameterDataObject();

	private:
		ParameterBasePtr m_parameter;
	};
}
