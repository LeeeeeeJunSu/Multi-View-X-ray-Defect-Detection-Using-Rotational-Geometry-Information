#pragma once
#include "RigelPipeline/RgJobTemplate.h"
#include "RigelPipeline/RgPipelineRecipe.h"

#include <cstdint>
#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		struct StudioOptions;

		using StudioJobId = uint64_t;
		static constexpr StudioJobId InvalidStudioJobId = 0;

		/** @brief Studio JobTemplate의 런타임 입력 공급 방식을 나타낸다. */
		enum class StudioInputSourceCapability
		{
			None, ///< 외부 입력이 없다.
			ExternalImage2D, ///< 외부 단일 또는 복수 2D 입력을 사용한다.
			ExternalSequence, ///< 외부 2D sequence 입력을 사용한다.
			ExternalImage3D, ///< 외부 단일 RAW 3D 볼륨 입력을 사용한다.
			ToolManaged, ///< Tool 자체가 입력을 관리한다.
		};

		RIGELVISIONSTUDIO_API StudioInputSourceCapability ResolveStudioInputSourceCapability(
			const String& inputToolTypeId);

		struct RIGELVISIONSTUDIO_API StudioJobInfo
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
			String JobKindId;
			bool IsValid = false;
		};

		struct RIGELVISIONSTUDIO_API StudioJobRecordSnapshot
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
			String JobKindId;
			PipelineJobPtr Job;
			JobEditorPolicy Policy;
			bool IsValid = false;
		};

		enum class StudioJobTemplateLayoutPreset
		{
			ToolAware,
			TwoColumn
		};

		RIGELVISIONSTUDIO_API StudioInputSourceCapability ResolveStudioInputSourceCapability(
			const JobTemplate& jobTemplate);

		struct RIGELVISIONSTUDIO_API StudioTemplateCatalogItem
		{
			JobTemplate Template;
			String JobKindId;
			String DisplayName;
			String Description;
			std::vector<String> ToolPaletteIds;
			StudioJobTemplateLayoutPreset LayoutPreset = StudioJobTemplateLayoutPreset::ToolAware;
			bool AllowAdditionalImageSources = false;
			bool IsEnabled = true;
		};

		struct RIGELVISIONSTUDIO_API StudioResolvedToolPalette
		{
			String Id;
			String DisplayName;
			std::vector<String> ToolTypeIds;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateProfileDefinition
		{
			String Id;
			String DisplayName;
			std::vector<String> TemplateIds;
			String IconFileName;
		};

		struct RIGELVISIONSTUDIO_API StudioTemplateCatalog
		{
			std::vector<StudioTemplateCatalogItem> Templates;
			std::vector<StudioResolvedToolPalette> ToolPalettes;
			std::vector<StudioJobTemplateProfileDefinition> Profiles;
			std::vector<String> CTReconstruction;
			std::vector<String> XrayImageProcessing;
			std::vector<String> ImageAnalysis;
			std::vector<String> AutomaticXrayInspection;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateDefinition
		{
			String Id;
			String DisplayName;
			String Description;
			std::vector<String> ToolPaletteIds;
			String InputToolTypeId;
			rg::PipelineImageIntensityParameterDomain PipelineImageIntensityParameterDomain =
				rg::PipelineImageIntensityParameterDomain::AbsoluteValue;
			rg::JobGraphConnectionMode JobGraphConnectionMode = rg::JobGraphConnectionMode::Manual;
			rg::JobLinearConnectionPolicy JobLinearConnectionPolicy;
			rg::JobTemplateInputSourcePolicy InputSourcePolicy =
				rg::JobTemplateInputSourcePolicy::FactoryDefault;
			StudioJobTemplateLayoutPreset LayoutPreset = StudioJobTemplateLayoutPreset::ToolAware;
			bool AllowAdditionalImageSources = false;
		};

		using StudioJobTemplateList = std::vector<StudioJobTemplateDefinition>;

		struct RIGELVISIONSTUDIO_API StudioToolPaletteDefinition
		{
			String Id;
			String DisplayName;
			std::vector<String> ToolTypeIds;
		};

		using StudioJobTemplateProfileAssignments =
			std::vector<StudioJobTemplateProfileDefinition>;

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfiguration
		{
			int Version = 1;
			StudioJobTemplateList Templates;
			std::vector<StudioToolPaletteDefinition> ToolPalettes;
			StudioJobTemplateProfileAssignments Profiles;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationReadResult
		{
			StudioJobTemplateConfiguration Configuration;
			String Path;
			String Diagnostic;
			std::vector<String> Warnings;
			bool Succeeded = false;
		};

		RIGELVISIONSTUDIO_API bool IsValidStudioProfileIconFileName(
			const String& iconFileName);

		struct RIGELVISIONSTUDIO_API StudioTemplateCatalogBuildResult
		{
			std::shared_ptr<const StudioTemplateCatalog> Catalog;
			String Diagnostic;
			std::vector<String> Warnings;
			bool Succeeded = false;
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationWriteResult
		{
			String Path;
			String Diagnostic;
			std::vector<String> Warnings;
			bool Succeeded = false;
		};

		struct RIGELVISIONSTUDIO_API StudioTemplateCatalogLoadResult
		{
			std::shared_ptr<const StudioTemplateCatalog> Catalog;
			String Diagnostic;
			String Path;
			std::vector<String> Warnings;
			bool Succeeded = false;
		};

		enum class StudioRecipeDocumentStatus
		{
			Succeeded,
			MissingRegistry,
			InvalidRecipe,
			UnsupportedJobKind,
			PackageFailure,
			DeploySchemaFailure
		};

		struct RIGELVISIONSTUDIO_API StudioRecipeDocumentDiagnostic
		{
			StudioRecipeDocumentStatus Status = StudioRecipeDocumentStatus::Succeeded;
			PipelineRecipePackageStatus PackageStatus = PipelineRecipePackageStatus::Succeeded;
			String Message;
			String Path;

			StudioRecipeDocumentDiagnostic();
			StudioRecipeDocumentDiagnostic(
				StudioRecipeDocumentStatus status,
				const String& message = String(),
				const String& path = String(),
				PipelineRecipePackageStatus packageStatus = PipelineRecipePackageStatus::Succeeded);
			bool succeeded() const;
		};

		RIGELVISIONSTUDIO_API const StudioJobTemplateProfileDefinition* ResolveStudioActiveProfile(
			const StudioOptions& studioOptions);
		RIGELVISIONSTUDIO_API std::vector<StudioTemplateCatalogItem> GetStudioTemplateCatalog(const StudioOptions& studioOptions);
		RIGELVISIONSTUDIO_API StudioJobTemplateDefinition GetGenericPipelineSystemTemplateDefinition();
		RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationReadResult ReadStudioJobTemplateConfiguration(
			const String& filePath,
			PipelineToolRegistryPtr registry);
		RIGELVISIONSTUDIO_API StudioTemplateCatalogBuildResult BuildStudioTemplateCatalog(
			const StudioJobTemplateConfiguration& configuration,
			PipelineToolRegistryPtr registry);
		RIGELVISIONSTUDIO_API StudioJobTemplateConfigurationWriteResult WriteStudioJobTemplateConfiguration(
			const String& filePath,
			const StudioJobTemplateConfiguration& configuration,
			PipelineToolRegistryPtr registry);
		RIGELVISIONSTUDIO_API String DefaultStudioJobTemplateConfigPath();
		RIGELVISIONSTUDIO_API StudioTemplateCatalogLoadResult LoadStudioTemplateCatalog(
			const String& filePath,
			PipelineToolRegistryPtr registry);
		RIGELVISIONSTUDIO_API bool IsStudioSupportedJobKind(const String& jobKindId, const StudioOptions& studioOptions);
		RIGELVISIONSTUDIO_API PipelineToolRegistryPtr CreateStudioPipelineToolRegistry();
		RIGELVISIONSTUDIO_API bool TryCreateStudioJobTemplate(
			const String& jobKindId,
			const StudioOptions& studioOptions,
			JobTemplate& jobTemplate);
		RIGELVISIONSTUDIO_API StudioRecipeDocumentDiagnostic ValidateStudioRecipePackage(
			const String& folder,
			PipelineToolRegistryPtr registry,
			const StudioOptions& studioOptions);

		rgPointerDeclaration(StudioRecipeDocument);

		class RIGELVISIONSTUDIO_API StudioRecipeDocument : public Object
		{
		public:
			using Self = StudioRecipeDocument;
			using Pointer = StudioRecipeDocumentPtr;

			rgNewMacro(Self);
			rgClassNameMacro(StudioRecipeDocument);

			~StudioRecipeDocument() override;

			StudioJobInfo addJobFromTemplate(
				const JobTemplate& jobTemplate,
				PipelineToolRegistryPtr registry,
				const StudioOptions& studioOptions);

			bool removeJob(StudioJobId jobId);
			void clear();

			size_t numberOfJobs() const;
			StudioJobInfo getJobInfo(size_t index) const;
			StudioJobInfo getJobInfoById(StudioJobId jobId) const;
			int indexOfJob(StudioJobId jobId) const;

			PipelineJobPtr getJob(StudioJobId jobId) const;
			JobEditorPolicy getJobEditorPolicy(StudioJobId jobId) const;
			StudioJobRecordSnapshot captureJobRecord(StudioJobId jobId) const;
			bool insertJobRecord(size_t index, const StudioJobRecordSnapshot& snapshot);

			PipelineRecipePtr toPipelineRecipe() const;
			StudioRecipeDocumentDiagnostic loadFromPipelineRecipe(PipelineRecipePtr recipe, const StudioOptions& studioOptions);
			StudioRecipeDocumentDiagnostic savePackage(const String& folder) const;
			StudioRecipeDocumentDiagnostic loadPackage(
				const String& folder,
				PipelineToolRegistryPtr registry,
				const StudioOptions& studioOptions);
			StudioRecipeDocumentDiagnostic saveDeploySchema(const String& folder) const;
			StudioRecipeDocumentDiagnostic loadDeploySchema(
				const String& folder,
				PipelineToolRegistryPtr registry,
				const StudioOptions& studioOptions);
			StudioRecipeDocumentDiagnostic saveRuntimeParameters(const String& fileName) const;
			StudioRecipeDocumentDiagnostic loadRuntimeParameters(const String& fileName);

		protected:
			StudioRecipeDocument();

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
