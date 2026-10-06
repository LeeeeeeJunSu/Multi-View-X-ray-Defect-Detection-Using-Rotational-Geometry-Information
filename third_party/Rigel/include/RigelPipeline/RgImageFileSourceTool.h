#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include "RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image3DFileSourceTool);
	rgPointerDeclaration(Image3DFileSourceToolFactory);

	/**
	 * @brief 단일 3D 영상 파일을 PipelineImage3DDataObject로 읽어오는 source Tool.
	 *
	 * Image3DFileSourceTool은 raw 볼륨 파일을 사용자가 지정한 3D 크기, pixel format, spacing으로
	 * 해석해 3D image 출력 터미널에 전달한다.
	 * @ingroup Pipeline
	 * @deprecated 새 구성에서는 InputImage3DTool을 사용한다. 기존 직렬화 자산 복원을 위해서만 유지한다.
	 */
	class RIGELPIPELINE_API Image3DFileSourceTool : public PipelineTool
	{
	public:
		using Self = Image3DFileSourceTool;
		using Pointer = Image3DFileSourceToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DFileSourceTool);

	public:
		/**
		 * @brief 3D 파일 source Tool을 소멸한다.
		 */
		~Image3DFileSourceTool() override;

		/**
		 * @brief 설정된 파일에서 3D 영상을 읽어 실행 결과로 반환한다.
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
		 * @brief 읽을 파일 이름을 설정한다.
		 * @param fileName 입력 볼륨 파일 이름.
		 */
		void setFileName(const String& fileName);

		/**
		 * @brief 읽을 파일 이름을 반환한다.
		 * @return 입력 볼륨 파일 이름.
		 */
		const String& getFileName() const;

		/**
		 * @brief raw 3D 볼륨 파일 해석 정보를 설정한다.
		 * @param size raw 볼륨의 width/height/depth.
		 * @param format raw voxel format.
		 * @param spacing raw 볼륨 voxel spacing.
		 */
		void setRawImageInfo(const RgSize3u& size, ImageFormat format, const RgVec3f& spacing);

		/**
		 * @brief raw 3D 볼륨 크기를 반환한다.
		 * @return raw 볼륨 크기.
		 */
		RgSize3u getRawSize() const;

		/**
		 * @brief raw 3D 볼륨 voxel format을 반환한다.
		 * @return raw voxel format.
		 */
		ImageFormat getRawFormat() const;

		/**
		 * @brief raw 3D 볼륨 voxel spacing을 반환한다.
		 * @return raw voxel spacing.
		 */
		RgVec3f getRawSpacing() const;

		/**
		 * @brief raw 모드일 때 설정된 raw 볼륨 크기로 출력 shape를 채운다.
		 * @details standard 모드는 header를 읽지 않으므로 false(fallback)를 반환한다.
		 * @return raw 모드에서 크기가 유효하면 true이다.
		 */
		bool estimateOutputShape() override;

		rgPipelineToolDefaultSerialization(Image3DFileSourceTool);

	protected:
		Image3DFileSourceTool();

	private:
	};

	/**
	 * @brief Image3DFileSourceTool을 생성하는 Factory.
	 *
	 * 이 Factory는 raw 3D 볼륨 파일을 읽는 source Tool을 생성한다. Tool 목록 UI와 Job 복원 코드는
	 * Factory가 제공하는 Tool type ID와 create() API만으로 볼륨 source Tool을 구성할 수 있다.
	 * @ingroup Pipeline
	 * @deprecated 기존 Image3DFileSourceTool 자산 복원 전용 Factory이다.
	 */
	class RIGELPIPELINE_API Image3DFileSourceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image3DFileSourceToolFactory;
		using Pointer = Image3DFileSourceToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image3DFileSourceToolFactory);

	public:
		/**
		 * @brief 3D 파일 source Tool Factory를 소멸한다.
		 */
		~Image3DFileSourceToolFactory() override;

		/**
		 * @brief Factory가 생성하는 Tool type ID를 반환한다.
		 * @return 3D 파일 source Tool type ID.
		 */
		String getToolTypeId() const override;

		/**
		 * @brief 3D 파일 source Tool을 생성한다.
		 * @return 새 Image3DFileSourceTool.
		 */
		PipelineToolPtr create() const override;
		bool isVisibleInToolList() const override;

		/// 라이선스 요구가 없는 core plumbing Tool 이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		Image3DFileSourceToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image3DFileSourceTool, rg::PipelineTool, 0);
