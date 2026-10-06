#pragma once
#include "RigelCore/RgObject.h"
#include "RigelUI/RgD2DLayout.h"
#include <functional>
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineRunResult);
	struct PipelineProgressSnapshot;

	namespace pipelineui
	{
		enum class ToolEditorPanelPhase
		{
			BeforeRun,
			AfterRun,
			Always
		};

		enum class ToolEditorPanelKind
		{
			Input,
			Result,
			ImageDisplay,
			Chart,
			Table,
			Diagnostic,
			Custom
		};

		enum class ToolEditorPanelPlacement
		{
			ToolPanel,
			Workspace,
			WorkspaceBottom
		};

		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API ToolEditorPanelDescriptor
		{
			String Id;
			String Title;
			ToolEditorPanelPhase Phase = ToolEditorPanelPhase::Always;
			ToolEditorPanelKind Kind = ToolEditorPanelKind::Custom;
			ToolEditorPanelPlacement Placement = ToolEditorPanelPlacement::ToolPanel;
			int Order = 0;
			std::function<D2DControlPtr()> ClaimControl;
			std::function<void(bool)> Activate;
			std::function<void(PipelineRunResultPtr)> UpdateFromRunResult;
			std::function<void(const PipelineProgressSnapshot&)> UpdateFromProgress;

			static ToolEditorPanelDescriptor ForControl(
				const String& id,
				const String& title,
				D2DControlPtr control,
				ToolEditorPanelPhase phase = ToolEditorPanelPhase::Always,
				ToolEditorPanelKind kind = ToolEditorPanelKind::Custom,
				int order = 0);

			D2DControlPtr claimControl() const;
			D2DControlPtr reusableControl() const;
			void activate(bool active) const;
			void updateFromRunResult(PipelineRunResultPtr result) const;
			void updateFromProgress(const PipelineProgressSnapshot& snapshot) const;

		private:
			D2DControlPtr m_control;
		};

		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API ToolEditorPanelCollection
		{
			std::vector<ToolEditorPanelDescriptor> Panels;
			std::function<void()> BeforeNativeChildrenAttached;
			std::function<void()> NativeChildrenAttached;

			void updateFromRunResult(PipelineRunResultPtr result) const;
			void updateFromProgress(const PipelineProgressSnapshot& snapshot) const;
		};
	}
}
