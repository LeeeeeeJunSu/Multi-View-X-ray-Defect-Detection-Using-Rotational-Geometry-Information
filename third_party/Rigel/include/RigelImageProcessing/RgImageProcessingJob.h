#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelPipeline/RgPipelineJob.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"
#include "RgImageProcessingJobStatistics.h"
#include <memory>

namespace rg
{
	namespace imageprocessing
	{
		rgPointerDeclaration(ImageProcessingJob);

		enum class ImageProcessingInputMode
		{
			KeepFormat,
			ForceFloat,
			ForceNormalizedFloat
		};

		class RIGELIMAGEPROCESSING_API ImageProcessingJob : public Object
		{
		public:
			using Self = ImageProcessingJob;
			using Pointer = ImageProcessingJobPtr;

			rgNewMacro(Self);
			rgClassNameMacro(ImageProcessingJob);

		public:
			RgFastSignal<void()> JobRunStartedEvent;
			RgFastSignal<void(PipelineRunResultPtr)> JobRunFinishedEvent;
			RgFastSignal<void(const String&)> StatusMessageChangedEvent;

		public:
			~ImageProcessingJob() override;

			void setInputToolSettings(BufferedImage2Ptr image, float inputMin, float inputMax);
			void setInputToolSettings(BufferedImage2Ptr image, float inputMin, float inputMax, bool requestRun);
			void setInputImage(BufferedImage2Ptr image);
			void setInputImage(BufferedImage2Ptr image, bool requestRun);
			BufferedImage2Ptr getInputImage() const;
			float getInputMin() const;
			float getInputMax() const;
			void setInputMode(ImageProcessingInputMode mode);
			ImageProcessingInputMode getInputMode() const;

			void setToolRegistry(PipelineToolRegistryPtr registry);
			PipelineToolRegistryPtr getToolRegistry() const;
			bool addToolFromRegistry(const String& toolTypeId);
			bool addTool(PipelineToolPtr tool);
			bool removeTool(size_t index);
			bool moveTool(size_t fromIndex, size_t toIndex);
			bool setBypassEnabled(size_t index, bool enabled);

			size_t numberOfTools() const;
			PipelineToolPtr getTool(size_t index) const;
			PipelineJobPtr getUserPipelineJob() const;

			bool runAsync();
			void requestAutoRun();
			void stop();
			bool waitForIdle(uint timeoutMilliseconds = INFINITE);
			bool isRunning() const;

			BufferedImage2Ptr getLastOutputImage() const;
			PipelineRunResultPtr getLastRunResult() const;
			String getLastStatusMessage() const;
			double getLastToolElapsedMilliseconds(size_t index) const;
			double getLastTotalElapsedMilliseconds() const;
			void setStatisticsTracker(ImageProcessingJobStatisticsTrackerPtr tracker);
			ImageProcessingJobStatisticsTrackerPtr getStatisticsTracker() const;

			bool savePreset(const String& fileName) const;
			bool loadPreset(const String& fileName, PipelineToolRegistryPtr registry);

		protected:
			ImageProcessingJob();

		private:
			struct Impl;

			void ensureWorkerLocked();
			void workerLoop();
			PipelineRunResultPtr runOnce(Win32Event& stopEvent);
			PipelineJobPtr buildRuntimeJob();
			bool isValidImageProcessingTool(PipelineToolPtr tool) const;
			void setStatusMessage(const String& message);

		private:
			std::unique_ptr<Impl> m_impl;
		};
	}
}
