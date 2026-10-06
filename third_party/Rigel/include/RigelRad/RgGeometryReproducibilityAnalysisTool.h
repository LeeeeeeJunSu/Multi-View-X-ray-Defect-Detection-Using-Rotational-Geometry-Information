#pragma once

#include "RgRadApi.h"
#include "RgGeometryReproducibilityAnalysisResult.h"
#include "RigelPipeline/RgPipelineApi.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	namespace rad
	{
		namespace internals
		{
			class GeometrySnapshotStore;
			class GeometryReproducibilityAnalysisToolTestAccess;
		}

		constexpr const wchar_t* ProjectionImageSizeParameter =
			L"projectionImageSize";
		constexpr const wchar_t* DetectorSpacingParameter =
			L"detectorSpacingMm";
		constexpr const wchar_t* GeometryEntriesParameter =
			L"geometryEntries";
		constexpr const wchar_t* AnalysisOutputTerminal =
			L"analysisResults";
		constexpr const char* GeometryReproducibilityToolTypeId =
			"radmetrics.pipeline.geometryReproducibilityAnalysis";

		struct GeometryInputEntry
		{
			String StableId;
			String FileName;
			bool Enabled = true;
			std::string ContentSha256;
			size_t ProjectionCount = 0;
		};

		struct GeometryToolStateSnapshot
		{
			bool Running = false;
			String Status;
			String Message;
			RgSize2u ProjectionImageSize{ 1000, 1000 };
			RgVec2f DetectorSpacingMm{ 0.1f, 0.1f };
			std::vector<GeometryInputEntry> Entries;
			String InputFingerprint;
		};

		struct GeometryFileAddFailure
		{
			String FileName;
			String Message;
		};

		struct GeometryBatchAddResult
		{
			std::vector<String> AddedStableIds;
			std::vector<GeometryFileAddFailure> Failures;
		};

		rgPointerDeclaration(GeometryReproducibilityAnalysisTool);
		rgPointerDeclaration(GeometryReproducibilityAnalysisToolFactory);

		class RIGELRAD_API GeometryReproducibilityAnalysisTool
			: public PipelineTool
		{
		public:
			using Self = GeometryReproducibilityAnalysisTool;
			using Pointer = GeometryReproducibilityAnalysisToolPtr;
			rgNewMacro(Self);
			rgClassNameMacro(GeometryReproducibilityAnalysisTool);

			~GeometryReproducibilityAnalysisTool() override;
			PipelineRunResultPtr run(Win32Event& stopEvent) override;
			PipelineToolPtr copy() const override;
			void copyFrom(const PipelineTool* rhs) override;
			bool equals(const PipelineTool* rhs) const override;
			bool hasInputSnapshotChanged() const override;
			void updateInputSnapshot() override;
			bool saveExternalAssets(
				const PipelineSerializationContext& context,
				String* errorMessage = nullptr) const override;
			bool loadExternalAssets(
				const PipelineSerializationContext& context,
				String* errorMessage = nullptr) override;

			String addGeometryFile(const String& sourcePath);
			GeometryBatchAddResult addGeometryFiles(
				const std::vector<String>& sourcePaths);
			bool removeGeometry(const String& stableId);
			bool clearGeometries();
			bool setGeometryEnabled(
				const String& stableId,
				bool enabled);
			bool setProjectionImageSize(const RgSize2u& value);
			bool setDetectorSpacingMm(const RgVec2f& value);
			RgSize2u getProjectionImageSize() const;
			RgVec2f getDetectorSpacingMm() const;
			std::vector<GeometryInputEntry> getGeometryEntries() const;
			size_t getEnabledGeometryCount() const;
			String getCurrentInputFingerprint() const;
			GeometryToolStateSnapshot getStateSnapshot() const;

		protected:
			GeometryReproducibilityAnalysisTool();

		private:
			friend class cereal::access;
			friend class internals::
				GeometryReproducibilityAnalysisToolTestAccess;

			template <typename Archive>
			void save(Archive& archive, const uint version) const
			{
				UNREFERENCED_PARAMETER(version);
				rgSerializeBaseObject(
					archive, "pipelineTool", PipelineTool);
			}

			template <typename Archive>
			void load(Archive& archive, const uint version)
			{
				if (version < 1)
					throw std::runtime_error(
						"Legacy geometry analysis archives are unsupported.");
				rgSerializeBaseObject(
					archive, "pipelineTool", PipelineTool);
			}

			template <typename Archive>
			static void load_and_construct(
				Archive& archive,
				cereal::construct<
					GeometryReproducibilityAnalysisTool>& construct,
				const uint version)
			{
				if (version < 1)
					throw std::runtime_error(
						"Legacy geometry analysis archives are unsupported.");
				construct();
				construct->load(archive, version);
			}

			void loadEntriesFromParameterLocked();
			void storeEntriesToParameterLocked();
			void invalidateResultsLocked();
			bool beginMutationAttempt();
			String buildFingerprintLocked() const;
			ThreeDGeometryPtr loadCapturedGeometryLocked(
				const GeometryInputEntry& entry) const;

			std::atomic<bool> m_running{ false };
			mutable std::mutex m_mutex;
			std::vector<GeometryInputEntry> m_entries;
			std::shared_ptr<internals::GeometrySnapshotStore>
				m_snapshotStore;
			String m_lastSuccessfulFingerprint;
			String m_status = L"Idle";
			String m_message;
			std::function<void()> m_beforeMutationLockTestHook;
		};

		class RIGELRAD_API
			GeometryReproducibilityAnalysisToolFactory
			: public PipelineToolFactory
		{
		public:
			using Self = GeometryReproducibilityAnalysisToolFactory;
			using Pointer = GeometryReproducibilityAnalysisToolFactoryPtr;
			rgNewMacro(Self);
			rgClassNameMacro(
				GeometryReproducibilityAnalysisToolFactory);

			/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
			rgToolRequiresFeatures();

			~GeometryReproducibilityAnalysisToolFactory() override;
			String getToolTypeId() const override;
			PipelineToolPtr create() const override;

		protected:
			GeometryReproducibilityAnalysisToolFactory();
		};
	}
}

rgRegisterSerializableClass(
	rg::rad::GeometryReproducibilityAnalysisTool,
	rg::PipelineTool,
	1);
