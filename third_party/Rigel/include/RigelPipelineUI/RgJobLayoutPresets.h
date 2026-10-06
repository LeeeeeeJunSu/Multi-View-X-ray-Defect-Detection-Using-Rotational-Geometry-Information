#pragma once
#include "RgToolPanelTabsControl.h"
#include "RgToolWorkspaceLayouts.h"
#include "RigelUI/RgD2DWindow.h"
#include <cstdint>
#include <memory>

namespace rg
{
	namespace pipelineui
	{
		namespace layout
		{
			rgPointerDeclaration(JobLayoutPresetInstance);

			enum class JobLayoutPresetKind
			{
				// Deprecated legacy numeric value. No factory creates this kind.
				AnalysisThreeColumn = 0,
				ToolAware = 1,
				TwoColumn = 2,
				ToolAwareAnalysis = ToolAware,
				SingleColumnToolPanel = TwoColumn
			};

			struct RIGELPIPELINEUI_API JobLayoutPresetOptions
			{
				String JobEditorTitle = L"Job Editor";
				float JobEditorExpandedSize = 440.0f;
				float JobEditorCollapsedSize = 30.0f;
				float JobEditorHeaderHeight = 30.0f;
				uint32_t JobEditorAnimationDurationMs = 140;
				float ToolPanelWidth = 420.0f;
				float ProcessingSidePanelWidth = 440.0f;
				float ProcessingToolPanelHeight = 300.0f;
				D2DThickness JobEditorMargin = { 10.0f, 10.0f, 5.0f, 10.0f };
				D2DThickness ToolPanelMargin = { 5.0f, 10.0f, 5.0f, 10.0f };
				D2DThickness ToolDisplayMargin = { 5.0f, 10.0f, 10.0f, 10.0f };
			};

			class RIGELPIPELINEUI_API JobLayoutPresetInstance : public Object
			{
			public:
				using Self = JobLayoutPresetInstance;
				using Pointer = JobLayoutPresetInstancePtr;

				rgClassNameMacro(JobLayoutPresetInstance);

				~JobLayoutPresetInstance() override;

				D2DControlPtr getRootControl() const;
				ToolWorkspacePtr getWorkspace() const;
				ToolWorkspaceViewPartsPtr getViewParts() const;
				JobLayoutPresetKind getPresetKind() const;
				D2DCollapsiblePanePtr getJobEditorPane() const;
				ToolPanelTabsControlPtr getToolPanelTabsControl() const;
				ToolPanelTabsControlPtr getWorkspaceBottomPanelTabsControl() const;

				bool attachToWindow(D2DWindowPtr window);
				void detachNativeChildren();

				// Converts owner WM_CONTEXTMENU over the expanded JobEditor into
				// ToolWorkspace::showJobEditorContextMenu(...), then routes panel/parts messages.
				bool handleOwnerMessage(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam, LRESULT& result);

			private:
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateToolAwareWorkspace(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateTwoColumnWorkspace(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateGenericWorkspace(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateRuntimeTuningSingleColumn(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImage2DAnalysis(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateToolAwareAnalysis(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImage2DProcessing(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);
				friend RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImageSequenceAnalysis(
					ToolWorkspacePtr workspace,
					const JobLayoutPresetOptions& options);

				JobLayoutPresetInstance(
					ToolWorkspacePtr workspace,
					ToolWorkspaceViewPartsPtr parts,
					D2DControlPtr root,
					D2DCollapsiblePanePtr jobEditorPane,
					ToolPanelTabsControlPtr panelTabs,
					ToolPanelTabsControlPtr workspaceBottomPanelTabs,
					D2DGridPanelPtr displayColumnGrid,
					JobLayoutPresetKind presetKind);

				struct State;
				std::unique_ptr<State> m_state;
			};

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateToolAwareWorkspace(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateTwoColumnWorkspace(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			// Deprecated compatibility wrappers. Use the canonical factories above.
			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateGenericWorkspace(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateRuntimeTuningSingleColumn(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImage2DAnalysis(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateToolAwareAnalysis(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImage2DProcessing(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());

			RIGELPIPELINEUI_API JobLayoutPresetInstancePtr CreateImageSequenceAnalysis(
				ToolWorkspacePtr workspace,
				const JobLayoutPresetOptions& options = JobLayoutPresetOptions());
		}
	}
}
