#pragma once
#include "RgPipelineJob.h"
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
		PipelineJobPtr Job;

		template <typename Archive>
		void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("job", Job));
		}
	};

	/// @ingroup Pipeline
	struct RIGELPIPELINE_API PipelineRecipeState
	{
		uint32_t Version;
		String Name;
		std::vector<PipelineRecipeJobState> Jobs;

		PipelineRecipeState()
			: Version(2)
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

		bool addJob(PipelineJobPtr job);
		void clearJobs();
		size_t numberOfJobs() const;
		PipelineJobPtr getJob(size_t index) const;

		PipelineRecipePackageDiagnostic savePackage(const String& folder) const;
		PipelineRecipePackageDiagnostic loadPackage(
			const String& folder,
			PipelineToolRegistryPtr registry);
		static PipelineRecipePackageLoadResult LoadPackage(
			const String& folder,
			PipelineToolRegistryPtr registry);

		PipelineParameterOperationResult saveSchema(const String& folder) const;
		PipelineParameterOperationResult loadSchema(
			const String& folder,
			PipelineToolRegistryPtr registry);
		PipelineParameterOperationResult saveParameter(const String& fileName) const;
		PipelineParameterOperationResult loadParameter(const String& fileName);

	protected:
		PipelineRecipe();

	private:
		struct Impl;
		std::unique_ptr<Impl> m_impl;
	};
}
