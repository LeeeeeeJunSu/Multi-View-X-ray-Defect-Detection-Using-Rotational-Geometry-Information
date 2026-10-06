#pragma once
#include "RgPipelineImageDataObject.h"
#include "RgPipelineTool.h"
#include "RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(InputImage3DTool);
	rgPointerDeclaration(InputImage3DToolFactory);

	/**
	 * @brief 애플리케이션 런타임에서 주입한 단일 3D 볼륨을 source 출력으로 제공하는 Tool.
	 *
	 * InputImage3DTool은 런타임 주입 볼륨과 영속 또는 런타임 RAW 파일을 단일 source 계약으로
	 * 제공한다. 크기와 기하 정보를 검증한 뒤 spacing/origin/direction을 적용하며, 성공적으로
	 * 준비된 런타임 입력은 hasPreparedRuntimeInput()으로 확인할 수 있다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API InputImage3DTool : public PipelineTool
	{
	public:
		using Self = InputImage3DTool;
		using Pointer = InputImage3DToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputImage3DTool);

	public:
		/**
		 * @brief Tool registry와 직렬화에서 사용하는 고정 Tool type ID를 반환한다.
		 * @return `rigel.pipeline.inputImage3D`.
		 */
		static const String& ToolTypeId();

		/** @brief 기대 크기 파라미터 경로를 반환한다. */
		static const String& ExpectedSizeParameterPath();
		/** @brief voxel spacing 파라미터 경로를 반환한다. */
		static const String& SpacingParameterPath();
		/** @brief 원점 파라미터 경로를 반환한다. */
		static const String& OriginParameterPath();
		/** @brief X축 방향 파라미터 경로를 반환한다. */
		static const String& DirectionXParameterPath();
		/** @brief Y축 방향 파라미터 경로를 반환한다. */
		static const String& DirectionYParameterPath();
		/** @brief Z축 방향 파라미터 경로를 반환한다. */
		static const String& DirectionZParameterPath();
		/** @brief 영속 RAW 파일명 파라미터 경로를 반환한다. */
		static const String& FileNameParameterPath();
		/** @brief 영속 RAW 크기 파라미터 경로를 반환한다. */
		static const String& RawSizeParameterPath();
		/** @brief 영속 RAW pixel format 파라미터 경로를 반환한다. */
		static const String& RawFormatParameterPath();

		/**
		 * @brief 3D 입력 볼륨 Tool을 소멸한다.
		 */
		~InputImage3DTool() override;

		/**
		 * @brief 주입된 3D 볼륨을 검증/준비해 출력으로 내보낸다.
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
		 * @brief 다른 3D 입력 Tool의 영속 설정을 복사하고 런타임 입력을 비운다.
		 * @param rhs 복사할 Tool. 다른 형식이면 복사하지 않는다.
		 */
		void copyFrom(const PipelineTool* rhs) override;
		/**
		 * @brief 파라미터 편집 후 준비된 런타임 입력 cache를 무효화한다.
		 * @param indexPath 편집된 파라미터의 index 경로.
		 */
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

		/**
		 * @brief 주입된 3D 볼륨 데이터의 dimension으로 출력 shape를 채운다.
		 * @return 데이터가 있으면 true이다.
		 */
		bool estimateOutputShape() override;

		/**
		 * @brief 기대 3D 볼륨 크기를 설정한다.
		 * @param size 기대 width/height/depth. 0 값은 해당 크기 검증을 비활성화한다.
		 */
		void setExpectedSize(const RgSize3u& size);

		/**
		 * @brief 기대 3D 볼륨 크기를 반환한다.
		 * @return 기대 width/height/depth.
		 */
		RgSize3u getExpectedSize() const;

		/**
		 * @brief 기대 voxel spacing을 설정한다.
		 * @param spacing 기대 3D spacing.
		 */
		void setSpacing(const RgVec3f& spacing);

		/**
		 * @brief 기대 voxel spacing을 반환한다.
		 * @return 기대 3D spacing.
		 */
		RgVec3f getSpacing() const;

		/**
		 * @brief 기대 원점을 설정한다.
		 * @param origin 기대 3D origin.
		 */
		void setOrigin(const RgPoint3f& origin);

		/**
		 * @brief 기대 원점을 반환한다.
		 * @return 기대 3D origin.
		 */
		RgPoint3f getOrigin() const;

		/**
		 * @brief 기대 3D 방향 벡터를 설정한다.
		 * @param directionX X축 방향 벡터.
		 * @param directionY Y축 방향 벡터.
		 * @param directionZ Z축 방향 벡터.
		 */
		void setDirection(const RgVec3f& directionX, const RgVec3f& directionY, const RgVec3f& directionZ);

		/**
		 * @brief 기대 X축 방향 벡터를 반환한다.
		 * @return X축 방향 벡터.
		 */
		RgVec3f getDirectionX() const;

		/**
		 * @brief 기대 Y축 방향 벡터를 반환한다.
		 * @return Y축 방향 벡터.
		 */
		RgVec3f getDirectionY() const;

		/**
		 * @brief 기대 Z축 방향 벡터를 반환한다.
		 * @return Z축 방향 벡터.
		 */
		RgVec3f getDirectionZ() const;

		/** @brief 영속 RAW 파일 경로를 설정한다. @param fileName RAW 파일 경로. */
		void setFileName(const String& fileName);
		/** @brief 영속 RAW 파일 경로를 반환한다. @return RAW 파일 경로. */
		const String& getFileName() const;
		/**
		 * @brief 영속 RAW 크기와 pixel format을 설정한다.
		 * @param size RAW width, height, depth.
		 * @param format RAW pixel format.
		 */
		void setRawImageInfo(const RgSize3u& size, ImageFormat format);
		/** @brief 영속 RAW 크기를 반환한다. @return RAW width, height, depth. */
		RgSize3u getRawSize() const;
		/** @brief 영속 RAW pixel format을 반환한다. @return RAW pixel format. */
		ImageFormat getRawFormat() const;

		/**
		 * @brief 직렬화되지 않는 런타임 RAW 입력 descriptor를 설정한다.
		 * @param fileName RAW 파일 경로.
		 * @param size RAW width, height, depth.
		 * @param format RAW pixel format.
		 * @param spacing RAW voxel spacing.
		 */
		void setRuntimeFile(const String& fileName, const RgSize3u& size,
			ImageFormat format, const RgVec3f& spacing);

		/** @brief 실행 준비된 런타임 볼륨 또는 RAW cache가 있는지 반환한다. @return 준비되었으면 true. */
		bool hasPreparedRuntimeInput() const;

		/**
		 * @brief 출력할 3D 입력 데이터를 설정한다.
		 * @param data 주입할 3D 볼륨 데이터.
		 */
		void setVolumeData(PipelineImage3DDataObjectPtr data);

		/**
		 * @brief 설정된 3D 입력 데이터를 반환한다.
		 * @return 3D 볼륨 데이터.
		 */
		PipelineImage3DDataObjectPtr getVolumeData() const;

		/**
		 * @brief 설정된 3D 입력 데이터를 제거한다.
		 */
		void clearInputData();

		rgPipelineToolDefaultSerialization(InputImage3DTool);

	protected:
		/** @brief 기본 파라미터를 가진 3D 입력 Tool을 생성한다. */
		InputImage3DTool();

	private:
		void invalidateTransientInput();
		PipelineImage3DDataObjectPtr m_volumeData;
		String m_runtimeFileName;
		RgSize3u m_runtimeRawSize = rgSize3u(0, 0, 0);
		ImageFormat m_runtimeRawFormat = ImageFormat::UnsignedShort;
		RgVec3f m_runtimeRawSpacing = rgVec3f(1.0f, 1.0f, 1.0f);
		bool m_hasRuntimeFile = false;
		bool m_runtimeVolumePrepared = false;
		PipelineImage3DDataObjectPtr m_preparedRuntimeRawData;
	};

	/**
	 * @brief InputImage3DTool을 생성하는 Factory.
	 *
	 * 이 Factory는 런타임 주입 볼륨과 RAW 파일 입력을 단일 source로 노출하는 Tool을 생성한다.
	 * 애플리케이션과 직렬화 로더는 ToolTypeId()를 통해 같은 canonical 형식을 생성한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API InputImage3DToolFactory : public PipelineToolFactory
	{
	public:
		using Self = InputImage3DToolFactory;
		using Pointer = InputImage3DToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(InputImage3DToolFactory);

	public:
		/**
		 * @brief 3D 입력 볼륨 Tool Factory를 소멸한다.
		 */
		~InputImage3DToolFactory() override;

		/**
		 * @brief Factory가 생성하는 Tool type ID를 반환한다.
		 * @return 3D 입력 볼륨 Tool type ID.
		 */
		String getToolTypeId() const override;

		/**
		 * @brief 3D 입력 볼륨 Tool을 생성한다.
		 * @return 새 InputImage3DTool.
		 */
		PipelineToolPtr create() const override;

		/// 라이선스 요구가 없는 core plumbing Tool 이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		InputImage3DToolFactory();
	};
}

rgRegisterSerializableClass(rg::InputImage3DTool, rg::PipelineTool, 0);
