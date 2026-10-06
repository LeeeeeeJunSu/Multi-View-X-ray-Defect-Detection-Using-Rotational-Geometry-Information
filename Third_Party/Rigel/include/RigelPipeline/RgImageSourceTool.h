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
		bool estimateOutputShape() override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

		void setInputMode(Image2DSourceInputMode mode);
		Image2DSourceInputMode getInputMode() const;
		void setInputModeReadOnly(bool readOnly);
		bool isInputModeReadOnly() const;

		void setLoadingMode(Image2DSourceLoadingMode mode);
		Image2DSourceLoadingMode getLoadingMode() const;
		void setLoadingModeReadOnly(bool readOnly);
		bool isLoadingModeReadOnly() const;

		void setPath(const String& path);
		const String& getPath() const;
		/** @brief Path 파라미터의 runtime presentation 편집 가능 여부를 설정한다. @param readOnly 읽기 전용이면 true. @note 이 값은 cereal에 저장되지 않으며 JobTemplate 생성 또는 package reconcile에서 다시 적용해야 한다. @ingroup Pipeline */
		void setPathReadOnly(bool readOnly);
		/** @brief 현재 runtime presentation에서 Path가 읽기 전용인지 반환한다. @return 읽기 전용이면 true. @note 직렬화 계약에는 포함되지 않는다. @ingroup Pipeline */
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
		PipelineImage2DProviderPtr getRuntimeProvider() const;
		void clearRuntimeProvider();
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
			const bool inputModeReadOnly = isInputModeReadOnly();
			const bool loadingModeReadOnly = isLoadingModeReadOnly();
			archive(rgMakeNvp2("inputModeReadOnly", inputModeReadOnly));
			archive(rgMakeNvp2("loadingModeReadOnly", loadingModeReadOnly));
		}

		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			UNREFERENCED_PARAMETER(version);
			rgSerializeBaseObject(archive, "pipelineTool", rg::PipelineTool);
			bool inputModeReadOnly = false;
			bool loadingModeReadOnly = false;
			archive(rgMakeNvp2("inputModeReadOnly", inputModeReadOnly));
			archive(rgMakeNvp2("loadingModeReadOnly", loadingModeReadOnly));
			setInputModeReadOnly(inputModeReadOnly);
			setLoadingModeReadOnly(loadingModeReadOnly);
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
		void updateInputParameterPresentation();

		PipelineImage2DProviderPtr m_runtimeProvider;
		std::vector<String> m_runtimeImageFiles;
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
