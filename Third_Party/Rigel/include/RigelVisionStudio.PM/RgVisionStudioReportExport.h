#pragma once

#include "RigelVisionStudio/RgVisionStudioApplication.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelUI/RgD2DButton.h"
#include "RigelUI/RgD2DComboBox.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DLabel.h"
#include "RigelUI/RgD2DStringResolver.h"

#include <functional>
#include <memory>

namespace rg
{
	namespace rvs
	{
		struct RIGELVISIONSTUDIO_PM_API StudioReportExportBrowseResult
		{
			String FolderPath;
			String Diagnostic;
			bool Succeeded = false;
			bool Cancelled = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioReportExportStartResult
		{
			StudioReportOperationId OperationId = InvalidStudioReportOperationId;
			String Diagnostic;
			bool Accepted = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioReportExportCancelResult
		{
			String Diagnostic;
			bool Accepted = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioReportExportCallbacks
		{
			std::function<String(const String&, const String&)> ResolveString;
			std::function<StudioReportOperationSnapshot()> GetSnapshot;
			std::function<StudioReportExportBrowseResult()> BrowseFolder;
			std::function<StudioReportExportStartResult(
				StudioReportKind, const String&, ReportOutputFormat)> Start;
			std::function<StudioReportExportCancelResult(
				StudioReportKind, StudioReportOperationId)> Cancel;
		};

		rgPointerDeclaration(StudioReportExportPM);

		class RIGELVISIONSTUDIO_PM_API StudioReportExportPM : public Object
		{
		public:
			using Self = StudioReportExportPM;
			using Pointer = StudioReportExportPMPtr;

			rgClassNameMacro(StudioReportExportPM);

			static StudioReportExportPMPtr New(
				StudioReportKind kind,
				const StudioReportExportCallbacks& callbacks);
			~StudioReportExportPM() override;

			StudioReportKind getKind() const;
			ReportOutputFormat getFormat() const;
			void setFormat(ReportOutputFormat format);
			StudioReportOperationId getTrackedOperationId() const;
			StudioReportPhase getPhase() const;
			StudioReportOutcome getOutcome() const;
			float getProgress() const;
			const String& getStatusText() const;
			const String& getDiagnostic() const;
			bool isRunning() const;
			bool canExport() const;
			bool canCancel() const;
			bool shouldClose() const;

			bool exportReport();
			bool cancel();
			void syncOperation();

			RgFastSignal<void()> StateChanged;

		protected:
			StudioReportExportPM(
				StudioReportKind kind,
				const StudioReportExportCallbacks& callbacks);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};

		rgPointerDeclaration(StudioReportExportView);

		class RIGELVISIONSTUDIO_PM_API StudioReportExportView : public Object
		{
		public:
			using Self = StudioReportExportView;
			using Pointer = StudioReportExportViewPtr;

			rgClassNameMacro(StudioReportExportView);

			static StudioReportExportViewPtr New(StudioReportExportPMPtr pm);
			static StudioReportExportViewPtr New(
				StudioReportExportPMPtr pm,
				pipelineui::D2DStringResolver strings);
			~StudioReportExportView() override;

			StudioReportExportPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::D2DComboBoxPtr getFormatCombo() const;
			pipelineui::D2DButtonPtr getExportButton() const;
			pipelineui::D2DButtonPtr getCancelButton() const;
			pipelineui::D2DLabelPtr getStatusLabel() const;
			pipelineui::D2DLabelPtr getDiagnosticLabel() const;
			pipelineui::D2DControlPtr getProgressControl() const;
			void refresh();

		protected:
			StudioReportExportView(
				StudioReportExportPMPtr pm,
				pipelineui::D2DStringResolver strings);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
