#pragma once

#include "RgPipelineDef.h"
#include "RgPipelineImageProvider.h"
#include "RgPipelineTool.h"
#include "RgPipelineToolFactory.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(Image2DSourceTool);
	rgPointerDeclaration(Image2DSourceToolFactory);

	class RIGELPIPELINE_API Image2DSourceTool : public PipelineTool
	{
	public:
		using Self = Image2DSourceTool;
		using Pointer = Image2DSourceToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSourceTool);

	public:
		~Image2DSourceTool() override;

		static const String& ToolTypeId();

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

		bool estimateOutputShape() override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

		void setInputMode(Image2DSourceInputMode mode);
		Image2DSourceInputMode getInputMode() const;
		void setUsage(Image2DSourceUsage usage);
		Image2DSourceUsage getUsage() const;
		void setInputModeReadOnly(bool readOnly);
		bool isInputModeReadOnly() const;

		void setLoadingMode(Image2DSourceLoadingMode mode);
		Image2DSourceLoadingMode getLoadingMode() const;
		void setLoadingModeReadOnly(bool readOnly);
		bool isLoadingModeReadOnly() const;

		void setPath(const String& path);
		const String& getPath() const;
		/** @brief Path 파라미터의 편집 가능 여부를 설정한다. @param readOnly 읽기 전용이면 true. @note 입력 Source 계약으로 직렬화된다. @ingroup Pipeline */
		void setPathReadOnly(bool readOnly);
		/** @brief Path가 읽기 전용인지 반환한다. @return 읽기 전용이면 true. @ingroup Pipeline */
		bool isPathReadOnly() const;

		void setFileType(Image2DSourceFileType fileType);
		Image2DSourceFileType getFileType() const;

		void setPixelFormat(Image2DSourcePixelFormat pixelFormat);
		Image2DSourcePixelFormat getPixelFormat() const;

		void setRawSize(const RgSize2u& size);
		RgSize2u getRawSize() const;

		void setSpacing(const RgVec2f& spacing);
		RgVec2f getSpacing() const;

		void setRuntimeProvider(PipelineImage2DProviderPtr provider);
		/** @brief 저장 목록은 유지하고 provider의 파일 경로를 런타임 목록으로 복원한다. */
		void restoreRuntimeProvider(PipelineImage2DProviderPtr provider);
		PipelineImage2DProviderPtr getRuntimeProvider() const;
		void clearRuntimeProvider();
		void setImageFileList(const std::vector<String>& fileNames);
		void setRuntimeImageFiles(const std::vector<String>& fileNames);
		const std::vector<String>& getRuntimeImageFiles() const;
		void clearRuntimeImageFiles();
		void setRuntimeActiveItemIndex(size_t index);
		size_t getRuntimeActiveItemIndex() const;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const
		{
			UNREFERENCED_PARAMETER(version);
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
		}

		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			UNREFERENCED_PARAMETER(version);
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
			restoreImageFileList();
			setParameterDeployVisible(L"imageFileList", false);
			updateInputParameterPresentation();
		}

		template <typename Archive>
		static void load_and_construct(
			Archive& archive,
			cereal::construct<Image2DSourceTool>& construct,
			const uint version)
		{
			construct();
			construct->load(archive, version);
		}

	protected:
		Image2DSourceTool();

	private:
		void restoreImageFileList();
		void updateInputParameterPresentation();

		PipelineImage2DProviderPtr m_runtimeProvider;
		std::vector<String> m_runtimeImageFiles;
		String m_appliedImageFileList;
		size_t m_runtimeActiveItemIndex = 0;
	};

	class RIGELPIPELINE_API Image2DSourceToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DSourceToolFactory;
		using Pointer = Image2DSourceToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSourceToolFactory);

	public:
		~Image2DSourceToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

		/// 라이선스 요구가 없는 core plumbing Tool 이다.
		bool isAvailableUnderCurrentLicense() const override { return true; }

	protected:
		Image2DSourceToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DSourceTool, rg::PipelineTool, 0);
