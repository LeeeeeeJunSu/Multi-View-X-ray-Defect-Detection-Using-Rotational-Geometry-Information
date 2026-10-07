#pragma once

#include "RigelUI/RgD2DWindow.h"
#include "RgVisionStudioShortcutIcon.h"

#include <limits>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		class D2DPopupService;
	}

	namespace rvs
	{
		struct StudioWindowChromeViewAccess;
		constexpr size_t InvalidStudioMenuMnemonicIndex = (std::numeric_limits<size_t>::max)();

		/** @brief 메뉴 표시 문자열을 label, shortcut, mnemonic으로 분해한 값이다. */
		struct RIGELVISIONSTUDIO_PM_API StudioWindowMenuText
		{
			String DisplayText;
			String ShortcutText;
			wchar_t Mnemonic = 0;
			size_t MnemonicIndex = InvalidStudioMenuMnemonicIndex;
		};

		/** @brief custom Studio 메뉴 항목 snapshot이다. */
		struct RIGELVISIONSTUDIO_PM_API StudioWindowMenuItemSnapshot
		{
			UINT_PTR Id = 0;
			String Text;
			bool Enabled = true;
			bool Separator = false;
		};

		/** @brief custom Studio 메뉴 그룹 snapshot이다. */
		struct RIGELVISIONSTUDIO_PM_API StudioWindowMenuGroupSnapshot
		{
			String Text;
			std::vector<StudioWindowMenuItemSnapshot> Items;
		};

		/** @brief RVS main window chrome의 표시 snapshot이다. */
		struct RIGELVISIONSTUDIO_PM_API StudioWindowChromeSnapshot
		{
			String Title;
			StudioProfileIconPreview AppIcon;
			std::vector<StudioWindowMenuGroupSnapshot> MenuGroups;
		};

		enum class StudioWindowMenuMouseAction
		{
			None,
			CloseActiveGroup,
			SwitchGroup
		};

		RIGELVISIONSTUDIO_PM_API StudioWindowMenuText ParseStudioWindowMenuText(const String& text);
		RIGELVISIONSTUDIO_PM_API UINT_PTR FindStudioWindowMenuItemByMnemonic(
			const StudioWindowMenuGroupSnapshot& group,
			wchar_t mnemonic);

		rgPointerDeclaration(StudioWindowChromeView);

		/**
		 * @brief 기존 StudioShellView root를 자식으로 감싸는 RVS 전용 title/menu chrome view이다.
		 *
		 * HWND와 Win32 message는 소유하지 않으며, App이 제공한 popup service와 정규화된
		 * client-frame state만 소비한다.
		 */
		class RIGELVISIONSTUDIO_PM_API StudioWindowChromeView
			: public Object
			, public pipelineui::D2DClientFrameProvider
		{
		public:
			using Self = StudioWindowChromeView;
			using Pointer = StudioWindowChromeViewPtr;

			rgClassNameMacro(StudioWindowChromeView);
			static StudioWindowChromeViewPtr New(pipelineui::D2DControlPtr content, float uiScale = 1.0f);
			~StudioWindowChromeView() override;

			pipelineui::D2DControlPtr getRootControl() const;
			pipelineui::D2DControlPtr getContentControl() const;
			void setSnapshot(const StudioWindowChromeSnapshot& snapshot);
			const StudioWindowChromeSnapshot& getSnapshot() const;
			bool setUiScale(float uiScale);
			float getUiScale() const;
			void setPopupService(pipelineui::D2DPopupService* popupService);
			bool toggleAccessKeyMode();
			bool activateAccessKey(wchar_t mnemonic);
			bool handleMenuKey(WPARAM key);
			bool requestCommandAfterPopup(UINT_PTR commandId);
			bool completePendingPopupAction();
			bool isAccessKeyMode() const;
			bool isMenuPopupOpen() const;
			bool isMenuInteractionPoint(D2D1_POINT_2F clientPointDip) const;
			bool requestMenuGroupSwitchAtPoint(D2D1_POINT_2F clientPointDip);
			StudioWindowMenuMouseAction routeMenuMouseDownAtPoint(
				D2D1_POINT_2F clientPointDip);

			pipelineui::D2DClientFrameHitTarget hitTest(
				const pipelineui::D2DClientFrameHitTestInput& input) const override;
			void updatePointerState(
				const pipelineui::D2DClientFramePointerState& state) override;

			RgFastSignal<void(UINT_PTR)> CommandInvokedEvent;
			RgFastSignal<void()> PopupOpenedEvent;
			RgFastSignal<void()> KeyboardPopupOpenedEvent;
			RgFastSignal<void()> PopupActionReadyEvent;

		private:
			friend struct StudioWindowChromeViewAccess;
			explicit StudioWindowChromeView(pipelineui::D2DControlPtr content, float uiScale);
			void rebuildLayout();
			void rebuildMenuButtons();
			bool openMenu(size_t groupIndex, bool keyboardOpened = false);
			void closeMenu(bool leaveAccessKeyMode);
			void handlePopupClosed();
			bool deferMenuCommand(UINT_PTR commandId);
			bool deferMenuGroup(size_t groupIndex);
			void applyPointerState();
			size_t activeGroupForTest() const;
			bool chromeButtonsAreNotTabStopsForTest() const;
			std::vector<float> menuButtonWidthsForTest() const;
			bool hasAppIconForTest() const;
			bool hasCachedAppIconBitmapForTest() const;
			RgBox2f titleBoundsForTest() const;
			RgBox2f minimizeBoundsForTest() const;
			float popupPreferredWidthForTest() const;
			std::vector<float> captionGlyphExtentsForTest() const;
			std::vector<float> captionGlyphStrokeWidthsForTest() const;
			std::vector<RgBox2f> captionButtonBoundsForTest() const;
			std::vector<RgBox2f> restoreBackSegmentsForTest() const;
			RgBox2f restoreFrontBoundsForTest() const;
			bool captionGlyphsWereDrawnForTest() const;
			bool maximizeShowsRestoreForTest() const;
			float lastTitleFontSizeForTest() const;

			struct State;
			std::unique_ptr<State> m_state;
		};
	}
}
