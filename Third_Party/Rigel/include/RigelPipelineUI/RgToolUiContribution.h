#pragma once
#include "RgToolEditorPanelCollection.h"
#include "RgToolUiService.h"
#include "RigelUI/RgD2DStringResolver.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelPipeline/RgPipelineRunResult.h"
#include "RigelPipeline/RgPipelineTool.h"
#include <functional>
#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		struct ToolEditorContributionContextAccess;
		struct ToolUiContributionRegistryAccess;

		/**
		 * @brief External Tool editor panel factories receive this safe facade for the live editor session.
		 *
		 * The context is valid on the editor owner/UI thread. Panels may keep a copy, but calls after the
		 * editor session is destroyed return safe defaults and do not expose ToolEditorPM or Internal headers.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolEditorContributionContext
		{
		public:
			ToolEditorContributionContext();
			~ToolEditorContributionContext();
			ToolEditorContributionContext(const ToolEditorContributionContext& rhs);
			ToolEditorContributionContext& operator=(const ToolEditorContributionContext& rhs);

			bool expired() const;
			PipelineToolPtr getTool() const;
			// Returns the live tool parameter group for immediate UI-thread use only.
			// Do not store the returned pointer; keep a context or PipelineToolPtr instead.
			ParameterGroup* getParameters() const;
			PipelineRunResultPtr getLastRunResult() const;
			void notifyParameterChanged() const;
			void requestUpdate() const;
			bool commitParameterEdit(const std::vector<size_t>& indexPath) const;
			bool showOpenFileDialog(
				const ToolOpenFileRequest& request,
				ToolOpenFileResult& result) const;
			bool showFolderDialog(
				const ToolFolderRequest& request,
				ToolFolderResult& result) const;
			bool showMessageBox(
				const ToolMessageBoxRequest& request,
				ToolMessageBoxResult& result) const;
			String resolveString(const String& key, const String& englishFallback) const;
			D2DStringResolver getStringResolver() const;

		private:
			friend struct ToolEditorContributionContextAccess;
			struct State;

			explicit ToolEditorContributionContext(std::shared_ptr<State> state);

			std::shared_ptr<State> m_state;
		};

		using ToolEditorPanelFactory =
			std::function<ToolEditorPanelCollection(const ToolEditorContributionContext&)>;

		/**
		 * @brief Registers additive external Tool editor panels by PipelineTool type id.
		 *
		 * Panel factories are called on the editor owner/UI thread. Register contributions during application
		 * startup before opening Tool editor sessions. Registering the same tool type id again overwrites the
		 * previous factory. Open editor sessions memoize their contribution collection per tool type id, so
		 * register/unregister changes affect newly created sessions or sessions rebound through setPM(...).
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolUiContributionRegistry
		{
		public:
			static void registerPanelFactory(const String& toolTypeId, ToolEditorPanelFactory factory);
			static bool unregisterPanelFactory(const String& toolTypeId);
			static void setAdvancedParameterOptionEnabled(const String& toolTypeId, bool enabled);
			static bool getAdvancedParameterOptionEnabled(const String& toolTypeId);
			static bool clearAdvancedParameterOption(const String& toolTypeId);

		private:
			friend struct ToolUiContributionRegistryAccess;

			static ToolEditorPanelFactory resolvePanelFactory(const String& toolTypeId);
			static void setDefaultAdvancedParameterOptionEnabled(const String& toolTypeId, bool enabled);
		};
	}
}
