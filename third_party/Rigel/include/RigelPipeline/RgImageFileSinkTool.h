#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include "RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DFileSinkToolFactory);
	rgPointerDeclaration(Image3DFileSinkToolFactory);

	/**
	 * @brief 영상 파일 sink Tool이 출력 파일을 저장하는 방식이다.
	 */
	enum class PipelineImageFileSinkMode
	{
		StandardImage, ///< 파일 포맷 writer를 사용해 일반 영상 파일로 저장한다.
		Raw ///< 별도 header 없는 raw pixel buffer로 저장한다.
	};

	/**
	 * @brief 입력 2D 영상을 파일로 저장하는 sink Tool.
	 *
	 * Image2DFileSinkTool은 입력 image 터미널의 PipelineImage2DDataObject를 받아 지정한 파일로
	 * 저장한다. 저장 모드는 표준 이미지 파일과 raw buffer를 지원한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image2DFileSinkTool : public PipelineTool
	{
	public:
		using Self = Image2DFileSinkTool;
		using Pointer = Image2DFileSinkToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFileSinkTool);

	public:
		/**
		 * @brief 2D 파일 sink Tool을 소멸한다.
		 */
		~Image2DFileSinkTool() override;

		/**
		 * @brief 입력 2D 영상을 지정한 파일로 저장한다.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return 실행 결과.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;

		/**
		 * @brief 현재 Tool 설정을 복사한 새 Tool을 생성한다.
		 * @return 복사된 Tool.
		 */
		PipelineToolPtr copy() const override;

		/**
		 * @brief 저장할 파일 이름을 설정한다.
		 * @param fileName 출력 영상 파일 이름.
		 */
		void setFileName(const String& fileName);

		/**
		 * @brief 저장할 파일 이름을 반환한다.
		 * @return 출력 영상 파일 이름.
		 */
		const String& getFileName() const;

		/**
		 * @brief sink 저장 모드를 설정한다.
		 * @param mode 표준 이미지 또는 raw 저장 모드.
		 */
		void setSinkMode(PipelineImageFileSinkMode mode);

		/**
		 * @brief sink 저장 모드를 반환한다.
		 * @return 현재 sink 모드.
		 */
		PipelineImageFileSinkMode getSinkMode() const;

		rgPipelineToolDefaultSerialization(Image2DFileSinkTool);

	protected:
		Image2DFileSinkTool();

	private:
	};

	/**
	 * @brief Image2DFileSinkTool을 생성하는 Factory.
	 *
	 * 이 Factory는 2D 영상 저장 Tool type ID를 레지스트리에 제공하고, 요청 시 새 sink Tool을 만든다.
	 * Job 로드와 UI Tool 추가 흐름에서 파일 저장 Tool의 생성 책임을 캡슐화한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image2DFileSinkToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DFileSinkToolFactory;
		using Pointer = Image2DFileSinkToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DFileSinkToolFactory);

	public:
		/**
		 * @brief 2D 파일 sink Tool Factory를 소멸한다.
		 */
		~Image2DFileSinkToolFactory() override;

		/**
		 * @brief Factory가 생성하는 Tool type ID를 반환한다.
		 * @return 2D 파일 sink Tool type ID.
		 */
		String getToolTypeId() const override;

		/**
		 * @brief 2D 파일 sink Tool을 생성한다.
		 * @return 새 Image2DFileSinkTool.
		 */
		PipelineToolPtr create() const override;

		/// 라이선스 요구가 없는 core plumbing Tool 이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		Image2DFileSinkToolFactory();
	};

	/**
	 * @brief 입력 3D 영상을 파일로 저장하는 sink Tool.
	 *
	 * Image3DFileSinkTool은 입력 image 터미널의 PipelineImage3DDataObject를 받아 지정한 파일로
	 * 저장한다. 현재 공개 설정은 출력 파일 이름으로 구성된다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image3DFileSinkTool : public PipelineTool
	{
	public:
		using Self = Image3DFileSinkTool;
		using Pointer = Image3DFileSinkToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DFileSinkTool);

	public:
		/**
		 * @brief 3D 파일 sink Tool을 소멸한다.
		 */
		~Image3DFileSinkTool() override;

		/**
		 * @brief 입력 3D 영상을 지정한 파일로 저장한다.
		 * @param stopEvent 실행 취소 요청을 확인할 이벤트.
		 * @return 실행 결과.
		 */
		PipelineRunResultPtr run(Win32Event& stopEvent) override;

		/**
		 * @brief 현재 Tool 설정을 복사한 새 Tool을 생성한다.
		 * @return 복사된 Tool.
		 */
		PipelineToolPtr copy() const override;

		/**
		 * @brief 저장할 파일 이름을 설정한다.
		 * @param fileName 출력 볼륨 파일 이름.
		 */
		void setFileName(const String& fileName);

		/**
		 * @brief 저장할 파일 이름을 반환한다.
		 * @return 출력 볼륨 파일 이름.
		 */
		const String& getFileName() const;

		rgPipelineToolDefaultSerialization(Image3DFileSinkTool);

	protected:
		Image3DFileSinkTool();

	private:
	};

	/**
	 * @brief Image3DFileSinkTool을 생성하는 Factory.
	 *
	 * 이 Factory는 3D 볼륨 저장 Tool을 생성하는 레지스트리 항목이다. PipelineJob serialization은
	 * 저장된 Tool type ID를 이 Factory에 매핑해 sink Tool 인스턴스를 재구성한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API Image3DFileSinkToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DFileSinkToolFactory;
		using Pointer = Image3DFileSinkToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DFileSinkToolFactory);

	public:
		/**
		 * @brief 3D 파일 sink Tool Factory를 소멸한다.
		 */
		~Image3DFileSinkToolFactory() override;

		/**
		 * @brief Factory가 생성하는 Tool type ID를 반환한다.
		 * @return 3D 파일 sink Tool type ID.
		 */
		String getToolTypeId() const override;

		/**
		 * @brief 3D 파일 sink Tool을 생성한다.
		 * @return 새 Image3DFileSinkTool.
		 */
		PipelineToolPtr create() const override;

		/// 라이선스 요구가 없는 core plumbing Tool 이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		Image3DFileSinkToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DFileSinkTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image3DFileSinkTool, rg::PipelineTool, 0);
