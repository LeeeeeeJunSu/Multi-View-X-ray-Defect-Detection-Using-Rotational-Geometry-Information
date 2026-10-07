#pragma once
#include "RigelPipeline/RgJobTemplate.h"
#include "RigelPipeline/RgPipelineRecipe.h"

#include <cstdint>
#include <memory>
#include <vector>

namespace rg
{
	// 실행 환경 값이라 헤더에서는 전방선언만 한다. 정의는 .cpp 에서 include 한다.
	// RgPipelineTool.h 의 같은 선언에 얹히지 않고 이 헤더가 직접 선언한다 — include 경로가
	// 바뀌면 조용히 컴파일이 깨진다.
	rgPointerDeclaration(ComputationDevices);

	namespace rvs
	{
		struct StudioOptions;
		class StudioQaMonitorSessionService;

		using StudioJobId = uint64_t;
		static constexpr StudioJobId InvalidStudioJobId = 0;

		enum class StudioMode
		{
			Authoring,
			RuntimeTuning
		};

		/** @brief Studio JobTemplate의 런타임 입력 공급 방식을 나타낸다. */
		enum class StudioInputSourceCapability
		{
			None, ///< 외부 입력이 없다.
			ExternalImage2D, ///< 외부 단일 또는 복수 2D 입력을 사용한다.
			ExternalSequence, ///< 외부 2D sequence 입력을 사용한다.
			ExternalImage3D, ///< 외부 단일 RAW 3D 볼륨 입력을 사용한다.
			ExternalImage2DFolder, ///< 저장된 폴더 경로를 사용하며 외부 파일 주입은 받지 않는다.
			ToolManaged, ///< Tool 자체가 입력을 관리한다.
		};

		RIGELVISIONSTUDIO_API StudioInputSourceCapability ResolveStudioInputSourceCapability(
			const String& inputToolTypeId);

		struct RIGELVISIONSTUDIO_API StudioJobInfo
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
			bool IsValid = false;
		};

		enum class StudioJobTemplateLayoutPreset
		{
			ToolAware,
			TwoColumn
		};

		struct RIGELVISIONSTUDIO_API StudioJobPresentation
		{
			StudioJobTemplateLayoutPreset LayoutPreset = StudioJobTemplateLayoutPreset::ToolAware;
			std::vector<String> ToolTypeIds;
			bool UseAllTools = false;
			bool AllowAdditionalImageSources = false;
			bool AllowRename = true;
			JobEditorPolicy Policy = JobEditorPolicy::Unrestricted();
		};

		struct RIGELVISIONSTUDIO_API StudioJobTemplateProvenance
		{
			String TemplateId;
			int CompatibilityVersion = 1;
		};

		struct RIGELVISIONSTUDIO_API StudioJobRecordSnapshot
		{
			StudioJobId JobId = InvalidStudioJobId;
			String DisplayName;
			PipelineJobPtr Job;
			StudioJobPresentation Presentation;
			StudioJobTemplateProvenance TemplateProvenance;
			bool TemplatePresentationRestored = false;
			bool IsValid = false;
		};

		struct RIGELVISIONSTUDIO_API StudioJobInputSourceCandidate
		{
			PipelineToolNodeId NodeId = InvalidPipelineToolNodeId;
			StudioInputSourceCapability Capability = StudioInputSourceCapability::None;
			String Diagnostic;
		};

		RIGELVISIONSTUDIO_API std::vector<StudioJobInputSourceCandidate> DiscoverStudioInputSources(
			PipelineJobPtr job);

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
			int CompatibilityVersion = 1;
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
			int CompatibilityVersion = 1;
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
		/** @param service 앱이 소유하는 QA 서비스. @return 재개방에도 동일 weak binding을 적용하는 registry. */
		RIGELVISIONSTUDIO_API PipelineToolRegistryPtr CreateStudioPipelineToolRegistry(std::weak_ptr<StudioQaMonitorSessionService> service);
		RIGELVISIONSTUDIO_API bool TryCreateStudioJobTemplate(
			const String& jobKindId,
			const StudioOptions& studioOptions,
			JobTemplate& jobTemplate);
		RIGELVISIONSTUDIO_API StudioRecipeDocumentDiagnostic ValidateStudioRecipePackage(
			const String& folder,
			PipelineToolRegistryPtr registry);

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
			StudioJobPresentation getBaseJobPresentation(StudioJobId jobId) const;
			StudioJobTemplateProvenance getJobTemplateProvenance(StudioJobId jobId) const;
			bool isJobTemplatePresentationRestored(StudioJobId jobId) const;
			StudioJobRecordSnapshot captureJobRecord(StudioJobId jobId) const;
			bool insertJobRecord(size_t index, const StudioJobRecordSnapshot& snapshot);

			PipelineRecipePtr toPipelineRecipe() const;
			StudioRecipeDocumentDiagnostic loadFromPipelineRecipe(PipelineRecipePtr recipe);
			StudioRecipeDocumentDiagnostic savePackage(const String& folder) const;
			StudioRecipeDocumentDiagnostic loadPackage(
				const String& folder,
				PipelineToolRegistryPtr registry);
			StudioRecipeDocumentDiagnostic loadPackage(
				const String& folder,
				PipelineToolRegistryPtr registry,
				const StudioOptions& studioOptions);
			StudioRecipeDocumentDiagnostic saveDeploySchema(const String& folder) const;
			StudioRecipeDocumentDiagnostic loadDeploySchema(
				const String& folder,
				PipelineToolRegistryPtr registry);
			StudioRecipeDocumentDiagnostic saveRuntimeParameters(const String& fileName) const;
			StudioRecipeDocumentDiagnostic loadRuntimeParameters(const String& fileName);

			/**
			 * @brief 이 문서의 Job 들이 사용할 계산 디바이스 집합을 지정한다.
			 * @details 앱이 소유하는 실행 환경 값이다. 이미 문서에 있는 Job 에 즉시 적용하고, 이후
			 * 문서에 들어오는 Job(템플릿 생성·recipe load·undo/redo 재삽입)에도 같은 값을 준다.
			 * @param devices 사용할 디바이스 집합. nullptr 은 "지정 없음"이며 Job 을 건드리지 않는다.
			 */
			void setComputationDevices(ComputationDevicesPtr devices);
			/**
			 * @brief 이 문서에 지정된 계산 디바이스 집합을 반환한다.
			 * @return 지정된 디바이스 집합. 지정이 없으면 nullptr 이다.
			 */
			ComputationDevicesPtr getComputationDevices() const;

		protected:
			StudioRecipeDocument();

		private:
			/// 문서에 들어오는 Job 에 현재 디바이스 집합을 적용한다. 지정이 없으면 아무것도 하지 않는다.
			void applyComputationDevices(const PipelineJobPtr& job) const;

			struct State;
			std::unique_ptr<State> m_state;
			// State 밖에 둔다. loadFromPipelineRecipe 가 State 를 통째로 교체하므로 안에 두면
			// recipe 를 한 번 읽는 것만으로 앱이 지정한 디바이스가 사라진다.
			ComputationDevicesPtr m_computationDevices;
		};
	}
}
