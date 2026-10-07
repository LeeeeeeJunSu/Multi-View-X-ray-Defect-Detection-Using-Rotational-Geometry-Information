#pragma once

#include "RigelVisionStudio/RgVisionStudioJobTemplateConfiguration.h"
#include "RgVisionStudioShortcutIcon.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelUI/RgD2DButton.h"
#include "RigelUI/RgD2DCheckBox.h"
#include "RigelUI/RgD2DComboBox.h"
#include "RigelUI/RgD2DItemList.h"
#include "RigelUI/RgD2DLabel.h"
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DOutlineList.h"
#include "RigelUI/RgD2DStringResolver.h"
#include "RigelUI/RgD2DTabControl.h"
#include "RigelUI/RgD2DTextBox.h"

#include <cstdint>
#include <functional>

namespace rg
{
	namespace rvs
	{
		using StudioJobTemplateConfigurationRowKey = uint64_t;
		static constexpr StudioJobTemplateConfigurationRowKey InvalidStudioJobTemplateConfigurationRowKey = 0;

		enum class StudioJobTemplateProfile
		{
			CTReconstruction,
			XrayImageProcessing,
			ImageAnalysis,
			AutomaticXrayInspection
		};

		struct RIGELVISIONSTUDIO_PM_API StudioJobTemplateConfigurationRow
		{
			StudioJobTemplateConfigurationRowKey Key = InvalidStudioJobTemplateConfigurationRowKey;
			StudioJobTemplateDefinition Definition;
			bool SystemTemplate = false;
			bool Persisted = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioToolPaletteOutlineRow
		{
			String Key;
			String ToolTypeId;
			String Text;
			String Metadata;
			int IndentLevel = 0;
			bool Category = false;
			bool HasExpander = false;
			bool Expanded = false;
		};

		RIGELVISIONSTUDIO_PM_API std::vector<StudioToolPaletteOutlineRow>
			ProjectStudioToolPaletteOutline(
				const std::vector<StudioToolPaletteToolCandidate>& candidates,
				const std::vector<String>& paletteToolTypeIds,
				bool paletteTools,
				const std::vector<String>& expandedCategoryPaths);

		/** @brief 저장 후 검증된 catalog의 런타임 반영 상태입니다. @ingroup Pipeline */
		enum class StudioJobTemplateConfigurationApplyStatus
		{
			/// 실행 중인 Studio에 즉시 반영되었습니다.
			LiveApplied,
			/// 저장은 완료되었지만 반영하려면 재시작해야 합니다.
			RestartRequired
		};

		/** @brief 저장 후 런타임 반영 상태와 사용자 진단입니다. @ingroup Pipeline */
		struct RIGELVISIONSTUDIO_PM_API StudioJobTemplateConfigurationApplyResult
		{
			/// 런타임 반영 상태입니다.
			StudioJobTemplateConfigurationApplyStatus Status =
				StudioJobTemplateConfigurationApplyStatus::RestartRequired;
			/// 사용자에게 표시할 반영 진단입니다.
			String Diagnostic;
		};

		rgPointerDeclaration(StudioJobTemplateConfigurationPM);

		class RIGELVISIONSTUDIO_PM_API StudioJobTemplateConfigurationPM : public Object
		{
		public:
			using Self = StudioJobTemplateConfigurationPM;
			using Pointer = StudioJobTemplateConfigurationPMPtr;
			/**
			 * @brief 파일 저장 뒤 검증된 template catalog의 런타임 반영 결과를 반환하는 handler입니다.
			 * @details handler는 저장 직전 검증에 성공한 동일 catalog를 받아 즉시 반영 여부와
			 * 사용자에게 표시할 진단을 반환합니다.
			 * @note handler 호출 전에 설정 파일 저장은 완료됩니다. handler 실패 또는 예외는 저장을
			 * 되돌리지 않으며 재시작 필요 상태로 처리됩니다.
			 * @ingroup Pipeline
			 */
			using CatalogApplyHandler = std::function<StudioJobTemplateConfigurationApplyResult(
				std::shared_ptr<const StudioTemplateCatalog>)>;

			rgClassNameMacro(StudioJobTemplateConfigurationPM);

			static Pointer New(
				StudioJobTemplateConfigurationEditorSessionPtr session,
				const StudioJobTemplateConfigurationEditorOpenResult& opened,
				bool restartRequired = false);
			~StudioJobTemplateConfigurationPM() override;

			const StudioJobTemplateConfiguration& getConfiguration() const;
			const StudioJobTemplateConfiguration& getAppliedConfiguration() const;
			const std::vector<StudioJobTemplateConfigurationRow>& getRows() const;
			StudioJobTemplateConfigurationRowKey getSelectedRowKey() const;
			const StudioJobTemplateConfigurationRow* getSelectedRow() const;
			const String& getPath() const;
			const StudioJobTemplateConfigurationFileFingerprint& getFingerprint() const;
			const std::vector<StudioToolPaletteToolCandidate>& getToolPaletteCandidates() const;
			/**
			 * @brief 도구 후보가 ToolGroup인지 확인합니다.
			 * @param toolTypeId discovery에 등록된 도구 형식 ID입니다.
			 * @return ToolGroup factory에서 발견된 후보이면 true입니다.
			 * @note 후보 DTO 형식은 변경하지 않고 현재 configuration session의 discovery cache를 조회합니다.
			 * @ingroup Pipeline
			 */
			bool isToolGroupCandidate(const String& toolTypeId) const;
			const std::vector<StudioToolPaletteDefinition>& getToolPalettes() const;
			size_t getSelectedToolPaletteIndex() const;
			const StudioToolPaletteDefinition* getSelectedToolPalette() const;
			const std::vector<StudioInputSourceCandidate>& getInputSourceCandidates() const;
			std::vector<JobTemplateInputSourcePolicy> getSelectedInputSourcePolicyCandidates() const;
			std::vector<StudioJobTemplateLayoutPreset> getSelectedLayoutPresetCandidates() const;
			bool getSelectedAllowAdditionalImageSources() const;
			const std::vector<StudioLinearConnectionPolicyCandidate>&
				getSelectedLinearConnectionPolicyCandidates() const;
			String getSelectedLinearConnectionPolicyStableKey() const;
			String getSelectedLinearConnectionPolicySummary() const;
			String getSelectedLinearConnectionPolicySummary(
				const pipelineui::D2DStringResolver& strings) const;
			String getSelectedLinearConnectionPolicyWarning() const;
			String getSelectedLinearConnectionPolicyWarning(
				const pipelineui::D2DStringResolver& strings) const;
			const std::vector<String>& getDiscoveryWarnings() const;
			const std::vector<String>& getConfigurationWarnings() const;
			const std::vector<StudioJobTemplateProfileDefinition>& getProfiles() const;
			size_t getSelectedProfileIndex() const;
			const StudioJobTemplateProfileDefinition* getSelectedProfile() const;
			String getSelectedProfileIconFileName() const;
			const std::vector<String>& getProfileAssignments(const String& profileId) const;
			const std::vector<String>& getProfileAssignments(StudioJobTemplateProfile profile) const;
			const std::vector<String>& getSelectedTemplateToolPaletteIds() const;
			String getSelectedTemplateDeleteBlockerDiagnostic() const;
			String getSelectedToolPaletteDeleteBlockerDiagnostic() const;
			const String& getDiagnostic() const;
			bool isDirty() const;
			bool shouldClose() const;
			bool isRestartRequired() const;
			bool isReopenRequired() const;
			bool canEditSelectedId() const;
			bool canEditSelectedStructure() const;
			bool canEditSelectedPresentation() const;
			bool canAddTemplate() const;
			bool canDuplicateSelectedTemplate() const;
			bool canDeleteSelectedTemplate() const;
			bool canMoveSelectedTemplateUp() const;
			bool canMoveSelectedTemplateDown() const;
			bool canEditSelectedToolPaletteId() const;
			bool canEditSelectedToolPalettePresentation() const;
			bool canDeleteSelectedToolPalette() const;
			bool canAddSelectedToolPaletteToolTypeId(const String& toolTypeId) const;
			/**
			 * @brief 선택 팔레트에 범주와 모든 하위 범주의 도구를 추가할 수 있는지 확인합니다.
			 * @param categoryPath 점으로 구분한 범주 경로입니다. 후보의 빈 범주는 `Other` 경로로 지정합니다.
			 * @return 유효한 범주에 아직 포함되지 않은 도구가 하나 이상 있으면 true입니다.
			 * @note 존재하지 않는 범주와 unavailable sentinel은 거부합니다.
			 * @ingroup Pipeline
			 */
			bool canAddSelectedToolPaletteCategory(const String& categoryPath) const;
			bool canRemoveSelectedToolPaletteToolTypeId(const String& toolTypeId) const;
			bool canAddSelectedTemplateToolPalette(const String& paletteId) const;
			bool canRemoveSelectedTemplateToolPalette(size_t index) const;
			bool canMoveSelectedTemplateToolPaletteUp(size_t index) const;
			bool canMoveSelectedTemplateToolPaletteDown(size_t index) const;
			bool canAddProfile() const;
			bool canDuplicateSelectedProfile() const;
			bool canDeleteSelectedProfile() const;
			bool canMoveSelectedProfileUp() const;
			bool canMoveSelectedProfileDown() const;
			bool canEditSelectedProfileId() const;
			bool canEditSelectedProfilePresentation() const;
			bool canAddProfileAssignment(const String& profileId, const String& templateId) const;
			bool canRemoveProfileAssignment(const String& profileId, size_t index) const;
			bool canMoveProfileAssignmentUp(const String& profileId, size_t index) const;
			bool canMoveProfileAssignmentDown(const String& profileId, size_t index) const;
			bool canAddProfileAssignment(
				StudioJobTemplateProfile profile, const String& templateId) const;
			bool canRemoveProfileAssignment(
				StudioJobTemplateProfile profile, size_t index) const;
			bool canMoveProfileAssignmentUp(
				StudioJobTemplateProfile profile, size_t index) const;
			bool canMoveProfileAssignmentDown(
				StudioJobTemplateProfile profile, size_t index) const;
			bool canValidate() const;
			bool canApply() const;

			bool selectTemplate(StudioJobTemplateConfigurationRowKey key);
			bool addTemplate(const String& id);
			bool duplicateSelectedTemplate(const String& id);
			bool deleteSelectedTemplate();
			bool moveSelectedTemplateUp();
			bool moveSelectedTemplateDown();
			bool setSelectedId(const String& id);
			bool setSelectedInputToolTypeId(const String& inputToolTypeId);
			bool setSelectedInputSourcePolicy(JobTemplateInputSourcePolicy policy);
			bool setSelectedLayoutPreset(StudioJobTemplateLayoutPreset preset);
			bool setSelectedAllowAdditionalImageSources(bool allow);
			bool setSelectedIntensityDomain(PipelineImageIntensityParameterDomain domain);
			bool setSelectedGraphConnectionMode(JobGraphConnectionMode mode);
			bool setSelectedLinearConnectionPolicy(const String& stableKey);
			bool hasIncompleteLinearDraft() const;
			JobGraphConnectionMode getSelectedGraphConnectionModeForEditing() const;
			bool setSelectedDisplayName(const String& displayName);
			bool setSelectedDescription(const String& description);

			bool selectToolPalette(size_t index);
			bool addToolPalette(const String& id, const String& displayName);
			bool duplicateSelectedToolPalette(const String& id);
			bool deleteSelectedToolPalette();
			bool moveSelectedToolPaletteUp();
			bool moveSelectedToolPaletteDown();
			bool setSelectedToolPaletteId(const String& id);
			bool setSelectedToolPaletteDisplayName(const String& displayName);
			bool addSelectedToolPaletteToolTypeId(const String& toolTypeId);
			/**
			 * @brief 선택 팔레트에 범주와 모든 하위 범주의 도구를 정렬해 일괄 추가합니다.
			 * @param categoryPath 점으로 구분한 범주 경로입니다. 후보의 빈 범주는 `Other` 경로로 지정합니다.
			 * @return 범주가 유효하여 요청을 처리했으면 true입니다.
			 * @note 모든 도구가 이미 포함된 경우에도 성공 no-op이며 dirty, 선택, 펼침 상태와
			 * StateChanged 알림을 변경하지 않습니다. 실제 추가는 한 번의 알림으로 게시됩니다.
			 * @ingroup Pipeline
			 */
			bool addSelectedToolPaletteCategory(const String& categoryPath);
			bool removeSelectedToolPaletteToolTypeId(const String& toolTypeId);
			bool addSelectedTemplateToolPalette(const String& paletteId);
			bool removeSelectedTemplateToolPalette(size_t index);
			bool moveSelectedTemplateToolPaletteUp(size_t index);
			bool moveSelectedTemplateToolPaletteDown(size_t index);

			bool selectProfile(size_t index);
			bool addProfile(const String& id, const String& displayName);
			bool duplicateSelectedProfile(const String& id);
			bool deleteSelectedProfile();
			bool moveSelectedProfileUp();
			bool moveSelectedProfileDown();
			bool setSelectedProfileId(const String& id);
			bool setSelectedProfileDisplayName(const String& displayName);
			bool setSelectedProfileIconFileName(const String& iconFileName);
			bool resetSelectedProfileIcon();
			bool addProfileAssignment(const String& profileId, const String& templateId);
			bool removeProfileAssignment(const String& profileId, size_t index);
			bool moveProfileAssignmentUp(const String& profileId, size_t index);
			bool moveProfileAssignmentDown(const String& profileId, size_t index);
			bool addProfileAssignment(StudioJobTemplateProfile profile, const String& templateId);
			bool removeProfileAssignment(StudioJobTemplateProfile profile, size_t index);
			bool moveProfileAssignmentUp(StudioJobTemplateProfile profile, size_t index);
			bool moveProfileAssignmentDown(StudioJobTemplateProfile profile, size_t index);

			bool validate();
			bool apply();
			bool ok();
			void cancel();
			/**
			 * @brief 파일 저장 뒤 검증된 catalog를 런타임에 반영할 선택 handler를 설정합니다.
			 * @param handler 저장 성공 뒤 호출할 handler입니다. 빈 handler는 런타임 반영을
			 * 비활성화하고 이후 적용을 재시작 필요로 처리합니다.
			 * @note handler는 validation/stale 판정 전의 draft가 아니라 검증 완료 catalog를 받습니다.
			 * 한 번 설정된 재시작 필요 상태는 handler 교체나 live apply로 해제되지 않습니다.
			 * @ingroup Pipeline
			 */
			void setCatalogApplyHandler(CatalogApplyHandler handler);

			RgFastSignal<void()> StateChanged;
			RgFastSignal<void(const StudioJobTemplateConfiguration&)> ConfigurationApplied;

		protected:
			StudioJobTemplateConfigurationPM(
				StudioJobTemplateConfigurationEditorSessionPtr session,
				const StudioJobTemplateConfigurationEditorOpenResult& opened,
				bool restartRequired);

		private:
			friend class StudioJobTemplateConfigurationView;
			/**
			 * @brief 선택 팔레트에서 범주와 모든 하위 범주의 도구를 제거할 수 있는지 확인합니다.
			 * @param categoryPath 점으로 구분한 범주 경로입니다. 후보의 빈 범주는 `Other` 경로로 지정합니다.
			 * @return 선택 팔레트에 제거 대상 도구가 하나 이상 포함되어 있으면 true입니다.
			 * @note 빈 경로, 존재하지 않는 범주와 unavailable sentinel은 거부합니다.
			 * @ingroup Pipeline
			 */
			bool canRemoveSelectedToolPaletteCategory(const String& categoryPath) const;
			/**
			 * @brief 선택 팔레트에서 범주와 모든 하위 범주의 도구를 일괄 제거합니다.
			 * @param categoryPath 점으로 구분한 범주 경로입니다. 후보의 빈 범주는 `Other` 경로로 지정합니다.
			 * @return 범주가 유효하여 요청을 처리했으면 true입니다.
			 * @note 유효한 범주에 포함된 도구가 없으면 성공 no-op이며 dirty, 선택, 펼침 상태와
			 * StateChanged 알림을 변경하지 않습니다. 실제 제거는 기존 도구 순서를 보존하고
			 * 한 번의 StateChanged 알림으로 게시됩니다.
			 * @ingroup Pipeline
			 */
			bool removeSelectedToolPaletteCategory(const String& categoryPath);
			StudioJobTemplateConfigurationRow* selectedRow();
			const StudioJobTemplateConfigurationRow* selectedRow() const;
			void rebuildConfiguration();
			void reconcileSelectedLinearPolicyAfterStructureChange();
			bool containsId(const String& id) const;
			bool canMutate() const;
			bool rejectMutation(const String& diagnostic);

			struct State;
			std::unique_ptr<State> m_state;
		};

		enum class StudioJobTemplateConfigurationTemplateAction
		{
			Add,
			Duplicate,
			Delete,
			MoveUp,
			MoveDown
		};

		enum class StudioJobTemplateConfigurationProfileAction
		{
			Add,
			Duplicate,
			Delete,
			MoveUp,
			MoveDown
		};

		enum class StudioJobTemplateConfigurationOrderedAction
		{
			Add,
			Remove,
			MoveUp,
			MoveDown
		};

		enum class StudioJobTemplateConfigurationControlId
		{
			Root,
			TemplateList,
			IdEdit,
			DisplayNameEdit,
			DescriptionEdit,
			InputSourceCombo,
			InputSourcePolicyCombo,
			LayoutPresetCombo,
			AllowAdditionalImageSourcesCheckBox,
			IntensityDomainCombo,
			GraphModeCombo,
			DeleteButton,
			ApplyButton
		};

		struct RIGELVISIONSTUDIO_PM_API StudioProfileShortcutExportRequest
		{
			String ProfileId;
			String ProfileDisplayName;
			String IconFileName;
			String ConfigurationPath;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioProfileShortcutExportResult
		{
			String ShortcutPath;
			String Diagnostic;
			bool Succeeded = false;
			bool Cancelled = false;
		};

		struct RIGELVISIONSTUDIO_PM_API StudioProfileIconViewCallbacks
		{
			std::function<StudioProfileIconPreview(const String&)> LoadPreview;
			std::function<StudioProfileIconImportResult()> ChooseIcon;
			std::function<bool(const String&)> ConfirmApplyAndExport;
			std::function<StudioProfileShortcutExportResult(
				const StudioProfileShortcutExportRequest&)> ExportShortcut;
		};

		rgPointerDeclaration(StudioJobTemplateConfigurationView);

		class RIGELVISIONSTUDIO_PM_API StudioJobTemplateConfigurationView : public Object
		{
		public:
			using Self = StudioJobTemplateConfigurationView;
			using Pointer = StudioJobTemplateConfigurationViewPtr;
			using DeleteConfirmationHandler =
				std::function<bool(const StudioJobTemplateConfigurationRow&)>;

			rgClassNameMacro(StudioJobTemplateConfigurationView);

			static Pointer New(StudioJobTemplateConfigurationPMPtr pm);
			static Pointer New(
				StudioJobTemplateConfigurationPMPtr pm,
				pipelineui::D2DStringResolver strings);
			~StudioJobTemplateConfigurationView() override;

			StudioJobTemplateConfigurationPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::D2DControlPtr getControl(
				StudioJobTemplateConfigurationControlId id) const;
			pipelineui::D2DItemListPtr getTemplateList() const;
			pipelineui::D2DTextBoxPtr getIdEdit() const;
			pipelineui::D2DTextBoxPtr getDisplayNameEdit() const;
			pipelineui::D2DTextBoxPtr getDescriptionEdit() const;
			pipelineui::D2DComboBoxPtr getInputSourceCombo() const;
			pipelineui::D2DComboBoxPtr getInputSourcePolicyCombo() const;
			pipelineui::D2DComboBoxPtr getLayoutPresetCombo() const;
			pipelineui::D2DCheckBoxPtr getAllowAdditionalImageSourcesCheckBox() const;
			pipelineui::D2DComboBoxPtr getIntensityDomainCombo() const;
			pipelineui::D2DComboBoxPtr getGraphModeCombo() const;
			pipelineui::D2DComboBoxPtr getLinearConnectionPolicyCombo() const;
			pipelineui::D2DLabelPtr getLinearConnectionPolicySummaryLabel() const;
			pipelineui::D2DButtonPtr getTemplateActionButton(
				StudioJobTemplateConfigurationTemplateAction action) const;
			pipelineui::D2DButtonPtr getDeleteButton() const;
			pipelineui::D2DTextBoxPtr getToolPaletteIdEdit() const;
			pipelineui::D2DItemListPtr getToolPaletteList() const;
			pipelineui::D2DOutlineListPtr getAvailableToolPaletteOutline() const;
			pipelineui::D2DOutlineListPtr getSelectedToolPaletteOutline() const;
			pipelineui::D2DButtonPtr getAddToolPaletteToolButton() const;
			pipelineui::D2DButtonPtr getRemoveToolPaletteToolButton() const;
			pipelineui::D2DScrollViewerPtr getToolPaletteDetailsScrollViewer() const;
			pipelineui::D2DItemListPtr getAvailableTemplateToolPaletteList() const;
			pipelineui::D2DItemListPtr getIncludedTemplateToolPaletteList() const;
			pipelineui::D2DButtonPtr getTemplateToolPaletteActionButton(
				StudioJobTemplateConfigurationOrderedAction action) const;
			pipelineui::D2DItemListPtr getProfileMasterList() const;
			pipelineui::D2DTextBoxPtr getProfileIdEdit() const;
			pipelineui::D2DTextBoxPtr getProfileDisplayNameEdit() const;
			pipelineui::D2DControlPtr getProfileIconPreviewControl() const;
			const StudioProfileIconPreview& getSelectedProfileIconPreview() const;
			pipelineui::D2DLabelPtr getProfileIconFileNameLabel() const;
			pipelineui::D2DLabelPtr getProfileIconDiagnosticLabel() const;
			pipelineui::D2DButtonPtr getChooseProfileIconButton() const;
			pipelineui::D2DButtonPtr getResetProfileIconButton() const;
			pipelineui::D2DButtonPtr getExportProfileShortcutButton() const;
			pipelineui::D2DButtonPtr getProfileMasterActionButton(
				StudioJobTemplateConfigurationProfileAction action) const;
			pipelineui::D2DItemListPtr getProfileList() const;
			pipelineui::D2DItemListPtr getProfileCandidateCombo() const;
			pipelineui::D2DButtonPtr getProfileActionButton(
				StudioJobTemplateConfigurationOrderedAction action) const;
			pipelineui::D2DItemListPtr getProfileList(
				StudioJobTemplateProfile profile) const;
			pipelineui::D2DItemListPtr getProfileCandidateCombo(
				StudioJobTemplateProfile profile) const;
			pipelineui::D2DButtonPtr getProfileActionButton(
				StudioJobTemplateProfile profile,
				StudioJobTemplateConfigurationOrderedAction action) const;
			pipelineui::D2DButtonPtr getValidateButton() const;
			pipelineui::D2DButtonPtr getApplyButton() const;
			pipelineui::D2DButtonPtr getOkButton() const;
			pipelineui::D2DButtonPtr getCancelButton() const;
			pipelineui::D2DLabelPtr getDiagnosticLabel() const;
			pipelineui::D2DLabelPtr getDiscoveryWarningLabel() const;
			pipelineui::D2DLabelPtr getRestartNoticeLabel() const;
			pipelineui::D2DTabControlPtr getEditorTabControl() const;
			pipelineui::D2DTabControlPtr getTemplateDetailsTabControl() const;
			pipelineui::D2DTabControlPtr getProfileTabControl() const;
			pipelineui::D2DScrollViewerPtr getDetailsScrollViewer() const;

			void setDeleteConfirmationHandler(DeleteConfirmationHandler handler);
			void setProfileIconCallbacks(StudioProfileIconViewCallbacks callbacks);
			void refresh();

		protected:
			explicit StudioJobTemplateConfigurationView(
				StudioJobTemplateConfigurationPMPtr pm);
			explicit StudioJobTemplateConfigurationView(
				StudioJobTemplateConfigurationPMPtr pm,
				pipelineui::D2DStringResolver strings);

		private:
			String getVisibleDiagnosticText() const;
			bool canExportSelectedProfileShortcut() const;
			void chooseSelectedProfileIcon();
			void resetSelectedProfileIcon();
			void exportSelectedProfileShortcut();
			void applySelectedTabFromSender(
				pipelineui::D2DTabControl* sender, bool editorTabs);
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
