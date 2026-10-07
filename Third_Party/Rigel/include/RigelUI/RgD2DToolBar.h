#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelUI/RgD2DIconButton.h"

#include <dwrite.h>
#include <memory>
#include <vector>

/**
 * @file RgD2DToolBar.h
 * @brief RigelUI 공용 toolbar control과 toolbar item 정의를 제공한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DToolBar);

		enum class D2DToolBarItemType
		{
			Button,
			ToggleButton,
			ComboButton,
			Separator
		};

		enum class D2DToolBarIconType
		{
			None,
			Vector,
			Bitmap,
			Custom
		};

		using D2DToolBarIconDrawCallback = void(*)(
			ID2D1Factory* factory,
			ID2D1RenderTarget* renderTarget,
			IDWriteTextFormat* textFormat,
			const D2D1_RECT_F& rect,
			ID2D1Brush* brush);

		enum class D2DToolBarBitmapPixelFormat
		{
			Bgra32Premultiplied,
			Bgra32Straight,
			Rgba32Straight,
			Bgr24,
			Rgb24
		};

		struct RIGELUI_API D2DToolBarTransparentColor
		{
			bool Enabled = false;
			unsigned char R = 255;
			unsigned char G = 0;
			unsigned char B = 255;
			unsigned char Tolerance = 0;
		};

		struct RIGELUI_API D2DToolBarBitmapOptions
		{
			D2DToolBarBitmapPixelFormat PixelFormat = D2DToolBarBitmapPixelFormat::Bgra32Premultiplied;
			D2DToolBarTransparentColor TransparentColor;
			float Opacity = 1.0f;
		};

		// Stored BGRA32 pixels use premultiplied alpha for Direct2D DrawBitmap.
		struct RIGELUI_API D2DToolBarBitmapIcon
		{
			int Width = 0;
			int Height = 0;
			int Stride = 0;
			std::vector<unsigned char> Bgra32;
			float Opacity = 1.0f;
		};

		struct RIGELUI_API D2DToolBarIcon
		{
			D2DToolBarIconType Type = D2DToolBarIconType::None;
			D2DIconKind VectorIcon = D2DIconKind::None;
			D2DToolBarBitmapIcon BitmapIcon;
			D2DToolBarIconDrawCallback CustomDraw = nullptr;

			static D2DToolBarIcon fromVector(D2DIconKind iconKind);
			static D2DToolBarIcon fromBitmap(int width, int height, int stride, const std::vector<unsigned char>& bgra32);
			static D2DToolBarIcon fromBitmap(int width, int height, int stride, const std::vector<unsigned char>& pixels, const D2DToolBarBitmapOptions& options);
			static D2DToolBarIcon fromCustom(D2DToolBarIconDrawCallback draw);
		};

		struct RIGELUI_API D2DToolBarComboItem
		{
			String Id;
			String Text;
			D2DToolBarIcon Icon;
			bool Enabled = true;
			bool Checked = false;
			bool Visible = true;
		};

		/**
		 * @brief toolbar item의 식별자와 시각/입력 상태이다.
		 */
		struct RIGELUI_API D2DToolBarItem
		{
			/// item 종류이다.
			String Id;
			D2DToolBarItemType Type = D2DToolBarItemType::Button;
			D2DToolBarIcon Icon;
			String Text;
			std::vector<D2DToolBarComboItem> DropDownItems;
			String SelectedComboItemId;
			bool Visible = true;
			bool Checked = false;
			bool Highlighted = false;
			String GroupName;
			/// active/toggled 상태이면 true이다.
			bool Active = false;
			/// enabled 상태이면 true이다.
			bool Enabled = true;
			/// item 뒤에 group gap을 추가하면 true이다.
			bool AddGroupGapAfter = false;
			bool UsePressedFillWhenActive = false;
			bool UseDisabledFillWhenInactive = false;
			bool SuppressActiveBorder = false;
			/// item tooltip text.
			String Tooltip;
		};

		/**
		 * @brief toolbar 렌더링에 사용할 brush 묶음이다.
		 */
		struct RIGELUI_API D2DToolBarTheme
		{
			/// primary brush이다.
			ID2D1Brush* PrimaryBrush = nullptr;
			/// secondary brush이다.
			ID2D1Brush* SecondaryBrush = nullptr;
			/// hover brush이다.
			ID2D1Brush* HoverBrush = nullptr;
			/// pressed brush이다.
			ID2D1Brush* PressedBrush = nullptr;
			/// disabled brush이다.
			ID2D1Brush* DisabledBrush = nullptr;
			/// active border brush이다.
			ID2D1Brush* ActiveBorderBrush = nullptr;
			/// normal icon brush이다.
			ID2D1Brush* IconBrush = nullptr;
			/// active icon brush이다.
			ID2D1Brush* ActiveIconBrush = nullptr;
			ID2D1Brush* TextBrush = nullptr;
			/// status text brush이다.
			ID2D1Brush* StatusTextBrush = nullptr;
		};

		/**
		 * @brief 작은 icon button 목록과 status text를 표시하는 horizontal toolbar control이다.
		 */
		class RIGELUI_API D2DToolBar : public D2DControl
		{
		public:
			using Self = D2DToolBar;
			using Pointer = D2DToolBarPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DToolBar);
			~D2DToolBar();
			void clearItems();

			bool addItem(const D2DToolBarItem& item);

			bool updateItem(const D2DToolBarItem& item);

			bool removeItem(const String& id);

			size_t numberOfItems() const;

			const D2DToolBarItem& getItem(size_t index) const;

			bool itemIndexOf(const String& id, size_t& index) const;

			const D2DToolBarItem* findItem(const String& id) const;

			bool setItemActive(const String& id, bool active);

			bool setItemHighlighted(const String& id, bool highlighted);

			bool setItemEnabled(const String& id, bool enabled);

			bool setItemVisible(const String& id, bool visible);

			bool setItemChecked(const String& id, bool checked);

			bool selectComboItem(const String& itemId, const String& comboItemId);

			bool setItemGroupGapAfter(const String& id, bool addGroupGapAfter);

			bool setItemTooltip(const String& id, const String& tooltip);

			void setStatusText(const String& text);

			const String& getStatusText() const;

			bool hitTestItem(float x, float y, size_t& index) const;

			bool hitTestItemId(float x, float y, String& id) const;
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief item hover 위치에 맞는 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief Return toolbar item tooltip text for the specified point.
			 * @param x control coordinate X.
			 * @param y control coordinate Y.
			 * @return tooltip text or empty string.
			 */
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief toolbar item mouse down 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief toolbar item hover 상태를 갱신한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 상태가 변경되었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief toolbar item mouse up 입력을 처리하고 click을 발생시킨다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief toolbar item mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief toolbar pressed item 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

			/**
			 * @brief 현재 theme으로 toolbar를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief 명시 theme으로 toolbar를 렌더링한다.
			 * @param factory Direct2D factory.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param theme toolbar theme brush 묶음.
			 */
			void draw(
				ID2D1Factory* factory,
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				const D2DToolBarTheme& theme) const;

			/// toolbar item click 시 item id를 전달하는 signal이다.

			RgFastSignal<void(const String&)> ItemInvokedEvent;

			RgFastSignal<void(const String&, const RgBox2f&)> ComboDropDownRequestedEvent;

			RgFastSignal<void(const String&, const String&)> ComboItemSelectedEvent;


		protected:
			D2DToolBar();

		private:
			struct Impl;

			D2D1_RECT_F itemBounds(size_t index) const;
			D2D1_RECT_F comboContentBounds(const D2D1_RECT_F& rect) const;
			D2D1_RECT_F comboDropDownSegmentBounds(const D2D1_RECT_F& rect) const;
			void drawGenericItem(ID2D1Factory* factory, ID2D1RenderTarget* renderTarget, IDWriteTextFormat* textFormat, const D2DToolBarItem& item, const D2D1_RECT_F& rect, ID2D1Brush* iconBrush, ID2D1Brush* textBrush) const;
			void drawCore(ID2D1Factory* factory, ID2D1RenderTarget* renderTarget, IDWriteTextFormat* textFormat, const D2DToolBarTheme& theme, ID2D1Brush* disabledForegroundBrush) const;
			void drawGenericIcon(ID2D1Factory* factory, ID2D1RenderTarget* renderTarget, IDWriteTextFormat* textFormat, const D2DToolBarIcon& icon, const D2D1_RECT_F& rect, ID2D1Brush* brush, bool enabled) const;
			bool isItemVisible(size_t index) const;
			bool isItemFullyInsideBounds(size_t index) const;
			const String& displayText(const D2DToolBarItem& item) const;
			const D2DToolBarIcon& displayIcon(const D2DToolBarItem& item) const;
			bool hasGenericIcon(const D2DToolBarIcon& icon) const;
			static bool isValidBitmapIcon(const D2DToolBarBitmapIcon& icon);
			void updateResolvedGeometry(float uiScale) const;

		private:
			std::unique_ptr<Impl> m_impl;
		};
	}
}
