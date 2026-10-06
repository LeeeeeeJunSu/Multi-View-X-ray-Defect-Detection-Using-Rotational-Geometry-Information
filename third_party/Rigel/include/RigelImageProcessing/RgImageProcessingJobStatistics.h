#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelPipeline/RgPipelineRunResult.h"
#include <memory>

namespace rg
{
	namespace imageprocessing
	{
		rgPointerDeclaration(ImageProcessingJobStatisticsTracker);

		enum class ImageProcessingStatisticsFeature
		{
			None,
			MinMax,
			AllStatistics
		};

		struct RIGELIMAGEPROCESSING_API ImageProcessingFrameStatistics
		{
			bool Valid = false;
			float Min = 0.0f;
			float Max = 0.0f;
			float Mean = 0.0f;
			float LogMean = 0.0f;
			float PercentileMin = 0.0f;
			float PercentileMax = 0.0f;
		};

		class RIGELIMAGEPROCESSING_API ImageProcessingJobStatisticsTracker : public Object
		{
		public:
			using Self = ImageProcessingJobStatisticsTracker;
			using Pointer = ImageProcessingJobStatisticsTrackerPtr;

			rgNewMacro(Self);
			rgClassNameMacro(ImageProcessingJobStatisticsTracker);

		public:
			RgFastSignal<void()> StatisticsChangedEvent;

		public:
			~ImageProcessingJobStatisticsTracker() override;

			void setStatisticalFeatures(ImageProcessingStatisticsFeature feature);
			ImageProcessingStatisticsFeature getStatisticalFeatures() const;

			void setMaxFrames(uint maxFrames);
			uint maxFrames() const;
			uint numFrames() const;
			void reset();

			double getInputFps() const;
			double getOutputFps() const;
			double getAvgProcessingTime() const;

			ImageProcessingFrameStatistics getFrameStatistics(uint index) const;
			float getMin(uint index) const;
			float getMax(uint index) const;
			float getMean(uint index) const;
			float getLogMean(uint index) const;
			float getPercentileMin(uint index) const;
			float getPercentileMax(uint index) const;

			void recordInputSubmitted();
			void recordRunStarted(BufferedImage2Ptr image);
			void recordRunFinished(PipelineRunResultPtr result, double elapsedMilliseconds);

		protected:
			ImageProcessingJobStatisticsTracker();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
