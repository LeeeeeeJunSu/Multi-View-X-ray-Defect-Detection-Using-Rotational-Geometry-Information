#pragma once
#include "RigelLearning/RgImageInferenceTool.h"
#include "RigelLearning/RgTrainingAugmentationTool.h"
#include "RigelLearning/RgTrainingPipelineToolBase.h"
#include "RigelLearningCommon/RgLearningParam.h"
#include "RigelLearningCommon/RgLearningType.h"
#include "RigelLearningCommon/RgTrainingStatistics.h"
#include "RigelPipeline/RgImageSourceTool.h"
#include "RigelPipeline/RgPipelineImageProviderDataObject.h"
#include "RigelPipeline/RgPipelineToolGroup.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include <memory>
#include <vector>

namespace rg
{
	rgPointerDeclaration(Image2DEnhancementTrainingTool);
	rgPointerDeclaration(Image2DEnhancementTrainingToolFactory);

	namespace learning_internal
	{
		rgPointerDeclaration(EnhancementTrainingExecutorTool);
	}

	class RIGELLEARNING_API TrainingMetricReport
	{
	public:
		TrainingMetricReport();
		TrainingMetricReport(const TrainingMetricReport& other);
		~TrainingMetricReport();
		TrainingMetricReport& operator=(const TrainingMetricReport& other);

		void clear();
		bool empty() const;
		size_t numberOfSeries() const;
		bool findSeries(TrainingMode mode, const String& metricName, size_t& seriesIndex) const;
		bool getSeriesMode(size_t seriesIndex, TrainingMode& mode) const;
		String getSeriesMetricName(size_t seriesIndex) const;
		String getSeriesDisplayName(size_t seriesIndex) const;
		size_t numberOfPoints(size_t seriesIndex) const;
		bool getPoint(size_t seriesIndex, size_t pointIndex, size_t& epoch, double& value) const;
		size_t getRevision() const;
		void addStatistics(TrainingMode mode, TrainingStatisticsPtr statistics);

	private:
		friend class Image2DEnhancementTrainingTool;
		struct Storage;
		size_t revision() const;
		std::shared_ptr<Storage> m_storage;
	};

	class RIGELLEARNING_API Image2DEnhancementTrainingTool
		: public PipelineToolGroup, public PipelineProgressPreviewProvider
	{
	public:
		using Self = Image2DEnhancementTrainingTool;
		using Pointer = Image2DEnhancementTrainingToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEnhancementTrainingTool);

	public:
		~Image2DEnhancementTrainingTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		float estimateProgressWeight() const override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;
		bool saveExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) const override;
		bool loadExternalAssets(const PipelineSerializationContext& context,
			String* errorMessage = nullptr) override;

		TrainingPipelineParameters trainingParameters();
		ConstTrainingPipelineParameters trainingParameters() const;

		Image2DSourceToolPtr getLabelSourceTool() const;
		PipelineToolGroupPtr getLossWeightMapTool() const;
		PipelineToolPtr getRegistrationTool() const;
		Image2DTrainingAugmentationToolPtr getAugmentationTool() const;
		Image2DEnhancementInferenceToolPtr getInferenceTool() const;
		const TrainingMetricReport& getTrainingMetricReport() const;
		PipelineProgressPreviewSnapshotPtr getProgressPreviewSnapshot() const override;
		PipelineProgressPreviewRuntimeControlPtr getProgressPreviewRuntimeControl() const override;

	protected:
		Image2DEnhancementTrainingTool();
		explicit Image2DEnhancementTrainingTool(
			learning_internal::EnhancementTrainingExecutorToolPtr trainingExecutor);
		bool onGraphRestored() override;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);

		template <typename Archive>
		static void load_and_construct(Archive& archive, cereal::construct<Image2DEnhancementTrainingTool>& construct, const uint version);

		void ensureDefaultGraph();
		learning_internal::EnhancementTrainingExecutorToolPtr trainingExecutor() const;
		void syncRootParametersToExecutor() const;
		void syncExecutorParametersToRoot();

	private:
		mutable learning_internal::EnhancementTrainingExecutorToolPtr m_trainingExecutor;
		mutable TrainingMetricReport m_trainingMetricReport;
	};



	class RIGELLEARNING_API Image2DEnhancementTrainingToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DEnhancementTrainingToolFactory;
		using Pointer = Image2DEnhancementTrainingToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DEnhancementTrainingToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DEnhancementTrainingToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DEnhancementTrainingToolFactory();
	};

	RIGELLEARNING_API Image2DEnhancementTrainingToolPtr createImage2DEnhancementTrainingTool();
}

rgRegisterSerializableClass(rg::Image2DEnhancementTrainingTool, rg::PipelineToolGroup, 1);
