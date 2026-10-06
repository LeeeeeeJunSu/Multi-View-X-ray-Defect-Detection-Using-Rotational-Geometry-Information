#pragma once
#include "RigelPipeline/RgPipelineDataObject.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelRad/RgThreeDGeometry.h"

namespace rg
{
	rgPointerDeclaration(PipelineCtGeometryDataObject);
	rgPointerDeclaration(InputCtGeometryTool);
	rgPointerDeclaration(InputCtGeometryToolFactory);

	/**
	 * @brief CT 스캔 기하(ThreeDGeometry)를 파이프라인 데이터로 전달한다.
	 *
	 * payload 는 런타임 전용이며 직렬화하지 않는다(시퀀스 payload 관례와 동일).
	 * 소비 Tool 은 기하를 읽기만 하므로 in-place 실행과 무관하다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PipelineCtGeometryDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineCtGeometryDataObject;
		using Pointer = PipelineCtGeometryDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineCtGeometryDataObject);

	public:
		~PipelineCtGeometryDataObject() override;

		/**
		 * @brief 이 데이터 객체의 dataType 문자열을 반환한다.
		 * @return "CtGeometry".
		 */
		static const String& DataType();

		/**
		 * @brief 보관 중인 스캔 기하를 반환한다.
		 * @return 스캔 기하. 없으면 nullptr이다.
		 */
		rad::ThreeDGeometryPtr getGeometry() const;

		/**
		 * @brief 스캔 기하를 설정한다.
		 * @param geometry 보관할 스캔 기하.
		 */
		void setGeometry(rad::ThreeDGeometryPtr geometry);

		/**
		 * @brief 보관 중인 기하의 뷰(투영) 수를 반환한다.
		 * @return 뷰 수. 기하가 없으면 0이다.
		 */
		size_t numberOfViews() const;

	protected:
		PipelineCtGeometryDataObject();

	private:
		rad::ThreeDGeometryPtr m_geometry;
	};

	/**
	 * @brief 애플리케이션이 준비한 CT 스캔 기하를 파이프라인에 주입하는 Source Tool.
	 *
	 * @note 계약: Job 실행 중에는 애플리케이션이 주입한 geometry 객체를 수정하지 않아야 한다.
	 * 소비 Tool(InternalFDK/SMART)은 raw pointer 로 기하를 참조하며, 데이터 객체가 shared_ptr 로
	 * 수명을 보장한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API InputCtGeometryTool : public PipelineTool
	{
	public:
		using Self = InputCtGeometryTool;
		using Pointer = InputCtGeometryToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputCtGeometryTool);

	public:
		~InputCtGeometryTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		/**
		 * @brief 런타임 스캔 기하를 주입한다. 직렬화 대상이 아니다.
		 * @param geometry 주입할 스캔 기하.
		 */
		void setGeometry(rad::ThreeDGeometryPtr geometry);
		rad::ThreeDGeometryPtr getGeometry() const;
		void clearInputData();

		rgPipelineToolDefaultSerialization(InputCtGeometryTool);

	protected:
		InputCtGeometryTool();

	private:
		rad::ThreeDGeometryPtr m_geometry;
	};

	/// @ingroup RadEx
	class RIGELRADEX_API InputCtGeometryToolFactory : public PipelineToolFactory
	{
	public:
		using Self = InputCtGeometryToolFactory;
		using Pointer = InputCtGeometryToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputCtGeometryToolFactory);

		/// 라이선스 요구가 없다 — 이 Tool 의 실행 경로에 게이트가 없다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	public:
		~InputCtGeometryToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		InputCtGeometryToolFactory();
	};
}

rgRegisterSerializableClass(rg::InputCtGeometryTool, rg::PipelineTool, 0);
