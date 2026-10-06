#pragma once

#include "RigelVisionStudio/RgVisionStudioConfiguration.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipelineUI/RgToolUiService.h"
#include "RigelUI/RgD2DControl.h"

#include <memory>

namespace rg
{
	namespace rvs
	{
		enum class StudioConfigurationSection
		{
			General,
			Devices
		};

		rgPointerDeclaration(StudioConfigurationPM);

		class RIGELVISIONSTUDIO_PM_API StudioConfigurationPM : public Object
		{
		public:
			using Self = StudioConfigurationPM;
			using Pointer = StudioConfigurationPMPtr;

			rgClassNameMacro(StudioConfigurationPM);

			static StudioConfigurationPMPtr New(
				const StudioConfigurationSnapshot& snapshot,
				StudioConfigurationRepositoryPtr repository);
			~StudioConfigurationPM() override;

			const StudioConfigurationSnapshot& getSnapshot() const;
			const StudioConfigurationSnapshot& getAppliedSnapshot() const;
			StudioConfigurationSection getSelectedSection() const;
			const String& getDiagnostic() const;
			bool isDirty() const;
			bool shouldClose() const;

			void selectSection(StudioConfigurationSection section);
			void setLogLevel(RgLogLevel level);
			void setLogDirectory(const String& directory);
			void setRetentionDays(int days);
			void setPromptDeployShortcutAfterExport(bool prompt);
			bool setGpuEnabled(int deviceId, bool enabled);
			void setMemoryPercentage(int percentage);
			void setMemoryType(StudioDeviceMemoryType memoryType);

			bool apply();
			bool ok();
			void cancel();

			RgFastSignal<void()> StateChanged;
			RgFastSignal<void(const StudioConfigurationSnapshot&, const StudioConfigurationChangeSet&)> ConfigurationApplied;

		protected:
			StudioConfigurationPM(
				const StudioConfigurationSnapshot& snapshot,
				StudioConfigurationRepositoryPtr repository);

		private:
			void markDirtyFromSnapshotChange(const StudioConfigurationSnapshot& previous);
			StudioConfigurationSnapshot normalize(const StudioConfigurationSnapshot& snapshot) const;
			void setSnapshot(const StudioConfigurationSnapshot& snapshot);
			void updateDirty();

			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioConfigurationView);

		class RIGELVISIONSTUDIO_PM_API StudioConfigurationView : public Object
		{
		public:
			using Self = StudioConfigurationView;
			using Pointer = StudioConfigurationViewPtr;

			rgClassNameMacro(StudioConfigurationView);

			static StudioConfigurationViewPtr New(StudioConfigurationPMPtr pm);
			~StudioConfigurationView() override;

			StudioConfigurationPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			void setToolUiService(pipelineui::ToolUiServicePtr toolUiService);
			void refresh();

		protected:
			explicit StudioConfigurationView(StudioConfigurationPMPtr pm);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
