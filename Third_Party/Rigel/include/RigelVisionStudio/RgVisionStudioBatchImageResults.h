#pragma once
#include "RgVisionStudioApplication.h"
#include "RigelCore/RgThreadSync.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"

#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioBatchImageItemStatus
		{
			Succeeded,
			RunFailed,
			CacheFailed,
			Canceled
		};

		enum class StudioBatchImageExportFormat
		{
			Raw,
			Tiff,
			Png,
			Bmp,
			Jpg
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageTarget
		{
			PipelineToolNodeId ToolNodeId = InvalidPipelineToolNodeId;
			String OutputTerminalId;
			String ToolName;
			String DisplayName;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageItemResult
		{
			size_t ItemIndex = 0;
			String RunId;
			String SourceName;
			String SourceExtension;
			StudioBatchImageItemStatus Status = StudioBatchImageItemStatus::RunFailed;
			String Message;
			String RawPath;
			String MetadataPath;
			RgSize2u Size;
			RgVec2f Spacing;
			ImageFormat PixelFormat = ImageFormat::UnsignedChar;
			std::uint64_t ByteCount = 0;
			bool Exported = false;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageRunResult
		{
			String RunId;
			String JobName;
			String TargetName;
			String StartedAt;
			bool Canceled = false;
			std::vector<StudioBatchImageItemResult> Items;

			size_t succeededItemCount() const;
			bool hasUnsavedItems() const;
			std::uint64_t retainedByteCount() const;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageExportOptions
		{
			String OutputFolder;
			StudioBatchImageExportFormat Format = StudioBatchImageExportFormat::Raw;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageExportItemResult
		{
			size_t ItemIndex = 0;
			String SourceName;
			bool Succeeded = false;
			String Message;
			std::vector<String> Files;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageExportResult
		{
			bool Succeeded = false;
			bool Canceled = false;
			String Message;
			std::vector<String> Files;
			std::vector<StudioBatchImageExportItemResult> Items;
		};

		struct RIGELVISIONSTUDIO_API StudioBatchImageProgress
		{
			enum class Phase
			{
				Running,
				Caching,
				Exporting
			};

			Phase CurrentPhase = Phase::Running;
			size_t ItemIndex = 0;
			size_t ItemCount = 0;
			String SourceName;
		};

		using StudioBatchImageProgressCallback = std::function<void(const StudioBatchImageProgress&)>;

		RIGELVISIONSTUDIO_API StudioBatchImageExportFormat
			DefaultStudioBatchImageExportFormat(const StudioBatchImageRunResult& result);

		RIGELVISIONSTUDIO_API std::vector<StudioBatchImageTarget>
			DiscoverStudioBatchImageTargets(const PipelineJobPtr& job);

		class RIGELVISIONSTUDIO_API StudioBatchImageResultSession
		{
		public:
			using Pointer = std::shared_ptr<StudioBatchImageResultSession>;

			static Pointer New();
			~StudioBatchImageResultSession();

			const StudioBatchImageRunResult& result() const;
			PipelineImage2DDataObjectPtr loadItem(size_t index, String& message) const;
			PipelineImage2DDataObjectPtr preparePreviewItem(
				size_t index, StudioBatchImageExportFormat format, String& message) const;
			bool canExport(StudioBatchImageExportFormat format, String& message) const;
			PipelineImage2DDataObjectPtr prepareExportItem(
				size_t index, StudioBatchImageExportFormat format, String& message) const;
			StudioBatchImageExportResult exportItems(
				const StudioBatchImageExportOptions& options, Win32Event& stopEvent,
				const StudioBatchImageProgressCallback& onProgress = StudioBatchImageProgressCallback());
			void clear();

		private:
			StudioBatchImageResultSession();
			friend RIGELVISIONSTUDIO_API StudioBatchImageResultSession::Pointer RunStudioBatchImageResults(
				const PipelineJobPtr&, PipelineToolNodeId,
				const std::vector<StudioImage2DProviderItem>&, const StudioBatchImageTarget&,
				Win32Event&, const StudioBatchImageProgressCallback&);

			String m_root;
			StudioBatchImageRunResult m_result;
		};

		RIGELVISIONSTUDIO_API StudioBatchImageResultSession::Pointer RunStudioBatchImageResults(
			const PipelineJobPtr& job,
			PipelineToolNodeId inputNodeId,
			const std::vector<StudioImage2DProviderItem>& items,
			const StudioBatchImageTarget& target,
			Win32Event& stopEvent,
			const StudioBatchImageProgressCallback& onProgress = StudioBatchImageProgressCallback());

		class RIGELVISIONSTUDIO_API StudioBatchImageController
		{
		public:
			using Pointer = std::shared_ptr<StudioBatchImageController>;

			static Pointer New(StudioApplicationControllerPtr application);
			~StudioBatchImageController();
			std::vector<StudioBatchImageTarget> targets() const;
			bool canRun() const;
			bool start(const StudioBatchImageTarget& target,
				const StudioBatchImageProgressCallback& onProgress = StudioBatchImageProgressCallback());
			bool isInProgress() const;
			void requestCancel();
			bool wait(DWORD milliseconds = INFINITE);
			bool startExport(const StudioBatchImageExportOptions& options,
				const StudioBatchImageProgressCallback& onProgress = StudioBatchImageProgressCallback());
			StudioBatchImageExportResult lastExportResult() const;
			bool run(const StudioBatchImageTarget& target, Win32Event& stopEvent,
				const StudioBatchImageProgressCallback& onProgress = StudioBatchImageProgressCallback());
			StudioBatchImageResultSession::Pointer retainedSession() const;
			StudioBatchImageExportResult exportRetained(
				const StudioBatchImageExportOptions& options, Win32Event& stopEvent);
			void discardRetained();

		private:
			explicit StudioBatchImageController(StudioApplicationControllerPtr application);
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
