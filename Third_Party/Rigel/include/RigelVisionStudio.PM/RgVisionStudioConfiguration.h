#pragma once

#include "RigelVisionStudio/RgVisionStudioConfiguration.h"
#include "RigelCore/RgSignal.hpp"
#include "RigelPipelineUI/RgToolUiService.h"
#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DStringResolver.h"

#include <memory>
#include <vector>

namespace rg
{
	namespace rvs
	{
		enum class StudioConfigurationSection
		{
			General,
			Devices,
			/// 화면 배율, 테마와 기본 글꼴 설정 화면이다.
			Appearance
		};

		/** @brief Studio 화면 설정에서 선택할 수 있는 테마 항목이다. */
		struct RIGELVISIONSTUDIO_PM_API StudioAppearanceThemeOption
		{
			/// 영구 저장에 사용하는 안정적인 테마 식별자이다.
			String Id;
			/// 지역화 문자열 키이다.
			String DisplayKey;
			/// 지역화 문자열이 없을 때 표시할 영문 이름이다.
			String FallbackText;
		};

		/** @brief 테마 식별자를 지원되는 값으로 정규화한다. @param themePresetId 테마 식별자. @return 지원되는 식별자이며 알 수 없는 값은 ModeDefault이다. */
		RIGELVISIONSTUDIO_PM_API String NormalizeStudioThemePresetId(const String& themePresetId);
		/** @brief 설정 화면에 노출할 테마 항목을 반환한다. @return 노출 순서의 테마 항목 목록. */
		RIGELVISIONSTUDIO_PM_API std::vector<StudioAppearanceThemeOption> GetStudioAppearanceThemeOptions();

		rgPointerDeclaration(StudioConfigurationPM);

		class RIGELVISIONSTUDIO_PM_API StudioConfigurationPM : public Object
		{
		public:
			using Self = StudioConfigurationPM;
			using Pointer = StudioConfigurationPMPtr;

			rgClassNameMacro(StudioConfigurationPM);

			static StudioConfigurationPMPtr New(
				const StudioConfigurationSnapshot& snapshot,
				StudioConfigurationRepositoryPtr repository,
				const String& activeLocaleId = L"");
			/** @brief 부팅 시 적용한 글꼴까지 지정해 설정 PM을 만든다. @param snapshot 편집할 설정. @param repository 저장소. @param activeLocaleId 현재 언어. @param bootFontFamily 부팅 시 적용한 글꼴. @return 새 PM. */
			static StudioConfigurationPMPtr New(
				const StudioConfigurationSnapshot& snapshot,
				StudioConfigurationRepositoryPtr repository,
				const String& activeLocaleId,
				const String& bootFontFamily);
			~StudioConfigurationPM() override;

			const StudioConfigurationSnapshot& getSnapshot() const;
			const StudioConfigurationSnapshot& getAppliedSnapshot() const;
			StudioConfigurationSection getSelectedSection() const;
			const String& getDiagnostic() const;
			bool isDirty() const;
			bool shouldClose() const;
			bool isRestartRequired() const;
			const String& getActiveLocaleId() const;

			void selectSection(StudioConfigurationSection section);
			void setLogLevel(RgLogLevel level);
			void setLogDirectory(const String& directory);
			void setRetentionDays(int days);
			void setPromptDeployShortcutAfterExport(bool prompt);
			void setLocaleId(const String& localeId);
			bool setGpuEnabled(int deviceId, bool enabled);
			void setMemoryPercentage(int percentage);
			void setMemoryType(StudioDeviceMemoryType memoryType);
			/** @brief 사용자 UI 배율을 변경한다. @param uiScale 새 배율. */
			void setUiScale(float uiScale);
			/** @brief 화면 테마 식별자를 변경한다. @param themePresetId 새 테마 식별자. */
			void setThemePreset(const String& themePresetId);
			/** @brief 다음 실행부터 적용할 기본 글꼴을 변경한다. @param fontFamily 글꼴 이름. */
			void setFontFamily(const String& fontFamily);

			bool apply();
			bool ok();
			void cancel();

			RgFastSignal<void()> StateChanged;
			RgFastSignal<void(const StudioConfigurationSnapshot&, const StudioConfigurationChangeSet&)> ConfigurationApplied;

		protected:
			/** @brief 부팅 상태를 포함한 설정 PM을 초기화한다. @param snapshot 편집할 설정. @param repository 저장소. @param activeLocaleId 현재 언어. @param bootFontFamily 부팅 시 적용한 글꼴. */
			StudioConfigurationPM(
				const StudioConfigurationSnapshot& snapshot,
				StudioConfigurationRepositoryPtr repository,
				const String& activeLocaleId,
				const String& bootFontFamily);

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
			static StudioConfigurationViewPtr New(
				StudioConfigurationPMPtr pm,
				pipelineui::D2DStringResolver stringResolver);
			~StudioConfigurationView() override;

			StudioConfigurationPMPtr getPM() const;
			pipelineui::D2DControlPtr getRootControl() const;
			void setToolUiService(pipelineui::ToolUiServicePtr toolUiService);
			void refresh();

		protected:
			explicit StudioConfigurationView(StudioConfigurationPMPtr pm);
			StudioConfigurationView(
				StudioConfigurationPMPtr pm,
				pipelineui::D2DStringResolver stringResolver);

		private:
			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
