#pragma once

#include "RgVisionStudioShortcutIcon.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelUI/RgD2DButton.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DStringResolver.h"
#include "RigelUI/RgD2DLabel.h"
#include "RigelUI/RgD2DTextBox.h"

#include <functional>
#include <memory>

namespace rg
{
	namespace rvs
	{
		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutSnapshot
		{
			String SchemaFolder;
			String ProfileId;
			String ProfileDisplayName;
			String ProfileIconFileName;
			String ConfigurationPath;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutNameValidation
		{
			String NormalizedBaseName;
			String FileName;
			String Diagnostic;
			bool Succeeded = false;
		};

		RIGELVISIONSTUDIO_PM_API StudioDeployShortcutNameValidation
			ValidateStudioDeployShortcutName(const String& name);
		RIGELVISIONSTUDIO_PM_API String MakeStudioDeployShortcutDefaultName(
			const String& schemaFolder);

		enum class StudioDeployShortcutExportStatus
		{
			Succeeded,
			TargetExists,
			Blocked,
			Failed
		};

		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutBrowseResult
		{
			String FolderPath;
			String Diagnostic;
			bool Succeeded = false;
			bool Cancelled = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutExportRequest
		{
			String ShortcutPath;
			String SchemaFolder;
			String ProfileId;
			String ProfileDisplayName;
			String IconFileName;
			String ConfigurationPath;
			bool AllowOverwrite = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutExportResult
		{
			StudioDeployShortcutExportStatus Status = StudioDeployShortcutExportStatus::Failed;
			String ShortcutPath;
			String Diagnostic;

			bool succeeded() const;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioDeployShortcutExportCallbacks
		{
			std::function<StudioProfileIconPreview(const String&)> LoadPreview;
			std::function<StudioProfileIconImportResult()> ChooseIcon;
			std::function<StudioDeployShortcutBrowseResult()> BrowseLocation;
			std::function<String(const String&)> ValidateLocation;
			std::function<bool(const String&)> ConfirmOverwrite;
			std::function<StudioDeployShortcutExportResult(
				const StudioDeployShortcutExportRequest&)> ExportShortcut;
		};

		rgPointerDeclaration(StudioDeployShortcutExportPM);

		class RIGELVISIONSTUDIO_PM_API StudioDeployShortcutExportPM : public Object
		{
		public:
			using Self = StudioDeployShortcutExportPM;
			using Pointer = StudioDeployShortcutExportPMPtr;

			rgClassNameMacro(StudioDeployShortcutExportPM);

			static StudioDeployShortcutExportPMPtr New(
				const StudioDeployShortcutSnapshot& snapshot,
				const String& defaultLocation,
				const StudioDeployShortcutExportCallbacks& callbacks,
				const String& initialDiagnostic = String());
			~StudioDeployShortcutExportPM() override;

			const StudioDeployShortcutSnapshot& getSnapshot() const;
			const String& getShortcutName() const;
			const String& getLocation() const;
			const String& getIconFileName() const;
			const StudioProfileIconPreview& getPreview() const;
			String getIconSourceText() const;
			const String& getDiagnostic() const;
			void setStringResolver(pipelineui::D2DStringResolver strings);
			const pipelineui::D2DStringResolver& getStringResolver() const;
			bool canExport() const;
			bool shouldClose() const;
			bool wasExported() const;

			void setShortcutName(const String& name);
			void setLocation(const String& location);
			bool browseLocation();
			bool chooseIcon();
			void useProfileIcon();
			bool exportShortcut();
			void cancel();

			RgFastSignal<void()> StateChanged;

		protected:
			StudioDeployShortcutExportPM(
				const StudioDeployShortcutSnapshot& snapshot,
				const String& defaultLocation,
				const StudioDeployShortcutExportCallbacks& callbacks,
				const String& initialDiagnostic);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioDeployShortcutExportView);

		class RIGELVISIONSTUDIO_PM_API StudioDeployShortcutExportView : public Object
		{
		public:
			using Self = StudioDeployShortcutExportView;
			using Pointer = StudioDeployShortcutExportViewPtr;

			rgClassNameMacro(StudioDeployShortcutExportView);

			static StudioDeployShortcutExportViewPtr New(StudioDeployShortcutExportPMPtr pm);
			static StudioDeployShortcutExportViewPtr New(
				StudioDeployShortcutExportPMPtr pm,
				pipelineui::D2DStringResolver strings);
			~StudioDeployShortcutExportView() override;

			StudioDeployShortcutExportPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::D2DTextBoxPtr getShortcutNameEdit() const;
			pipelineui::D2DTextBoxPtr getLocationEdit() const;
			pipelineui::D2DControlPtr getIconPreviewControl() const;
			pipelineui::D2DLabelPtr getIconSourceLabel() const;
			pipelineui::D2DButtonPtr getBrowseButton() const;
			pipelineui::D2DButtonPtr getChooseIconButton() const;
			pipelineui::D2DButtonPtr getUseProfileIconButton() const;
			pipelineui::D2DButtonPtr getExportButton() const;
			pipelineui::D2DButtonPtr getCancelButton() const;
			pipelineui::D2DLabelPtr getDiagnosticLabel() const;
			void refresh();

		protected:
			explicit StudioDeployShortcutExportView(StudioDeployShortcutExportPMPtr pm);
			explicit StudioDeployShortcutExportView(
				StudioDeployShortcutExportPMPtr pm,
				pipelineui::D2DStringResolver strings);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
