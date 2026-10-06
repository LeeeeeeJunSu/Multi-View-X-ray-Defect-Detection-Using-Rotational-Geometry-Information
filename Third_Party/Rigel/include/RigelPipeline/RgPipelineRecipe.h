#pragma once
#include "RgJobTemplate.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineRecipe);

	enum class PipelineRecipePackageStatus
	{
		Succeeded,
		MissingPackageFolder,
		PackageFolderCreateFailed,
		AssetsFolderCreateFailed,
		RecipeFileWriteFailed,
		RecipeFileReadFailed,
		MissingRegistry,
		InvalidRecipeState,
		UnknownJobKind,
		JobTemplateMismatch,
		JobSaveFailed,
		JobLoadFailed
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipePackageDiagnostic
	{
		PipelineRecipePackageStatus Status;
		String Message;
		String Path;

		PipelineRecipePackageDiagnostic();
		PipelineRecipePackageDiagnostic(PipelineRecipePackageStatus status,
			const String& message = String(), const String& path = String());
		bool succeeded() const;
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipePackageLoadResult
	{
		PipelineRecipePackageDiagnostic Diagnostic;
		PipelineRecipePtr Recipe;

		PipelineRecipePackageLoadResult();
		PipelineRecipePackageLoadResult(const PipelineRecipePackageDiagnostic& diagnostic,
			PipelineRecipePtr recipe = nullptr);
		bool succeeded() const;
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipeJobState
	{
		String JobKindId;
		PipelineJobPtr Job;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("jobKindId", JobKindId),
				rgMakeNvp2("job", Job));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipeState
	{
		uint32_t Version;
		String Name;
		std::vector<PipelineRecipeJobState> Jobs;

		PipelineRecipeState()
			: Version(1)
		{
		}

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(
				rgMakeNvp2("version", Version),
				rgMakeNvp2("name", Name),
				rgMakeNvp2("jobs", Jobs));
		}
	};

	/// @ingroup Pipeline
	class RIGELPIPELINE_API PipelineRecipe : public Object
	{
	public:
		using Self = PipelineRecipe;
		using Pointer = PipelineRecipePtr;

		static Pointer New();
		rgClassNameMacro(PipelineRecipe);

		~PipelineRecipe() override;

		const String& getName() const;
		void setName(const String& name);

		using JobTemplateResolver = std::function<bool(const String&, JobTemplate&)>;
		bool addJob(const JobTemplate& jobTemplate, PipelineJobPtr job);
		void clearJobs();
		size_t numberOfJobs() const;
		const String& getJobKindId(size_t index) const;
		PipelineJobPtr getJob(size_t index) const;
		JobEditorPolicy getJobEditorPolicy(size_t index) const;

		PipelineRecipePackageDiagnostic savePackage(const String& folder) const;
		PipelineRecipePackageDiagnostic loadPackage(
			const String& folder,
			PipelineToolRegistryPtr registry,
			const JobTemplateResolver& jobTemplateResolver);
		static PipelineRecipePackageLoadResult LoadPackage(
			const String& folder,
			PipelineToolRegistryPtr registry,
			const JobTemplateResolver& jobTemplateResolver);

		PipelineParameterOperationResult saveSchema(const String& folder) const;
		PipelineParameterOperationResult loadSchema(
			const String& folder,
			PipelineToolRegistryPtr registry,
			const JobTemplateResolver& jobTemplateResolver);
		PipelineParameterOperationResult saveParameter(const String& fileName) const;
		PipelineParameterOperationResult loadParameter(const String& fileName);

	protected:
		PipelineRecipe();

	private:
		bool rebindJobsToStoredTemplates();
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};
}
