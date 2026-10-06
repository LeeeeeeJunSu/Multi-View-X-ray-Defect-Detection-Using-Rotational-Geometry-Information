#pragma once

#include "RigelUI/RgD2DControl.h"

#include <memory>

/**
 * @file RgD2DIconButton.h
 * @brief toolbar 등에서 사용하는 아이콘 버튼 control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DIconButton);

		/**
		 * @brief D2DIconButton이 그릴 수 있는 기본 icon 종류이다.
		 * @ingroup Pipeline
		 */
		enum class D2DIconKind
		{
			/// icon 없음.
			None = 0,
			/// list icon.
			List = 1,
			/// run/play icon.
			Run = 2,
			/// timing icon.
			Timing = 3,
			/// delete icon.
			Delete = 4,
			/// bypass icon.
			Bypass = 5,
			/// minus icon.
			Minus = 6,
			/// input terminal icon.
			InputTerminal = 7,
			/// output terminal icon.
			OutputTerminal = 8,
			/// add/plus icon.
			Add = 9,
			/// load/open icon.
			Load = 10,
			/// rename/edit icon.
			Rename = 11,
			/// visibility/eye icon.
			Visibility = 12,
			/// Job 컨테이너를 나타내는 의미 아이콘.
			Job = 13,
			/// 개별 Pipeline Tool을 나타내는 의미 아이콘.
			Tool = 14,
			/// ToolGroup을 나타내는 의미 아이콘.
			ToolGroup = 15,
			/// Category 계층을 나타내는 의미 아이콘.
			Category = 16,
			/// ToolPalette를 나타내는 의미 아이콘.
			Palette = 17,
			/// RVS Profile을 나타내는 의미 아이콘.
			Profile = 18
		};

		/**
		 * @brief 목록 행의 의미 아이콘을 일관된 glyph와 식별 색상으로 렌더링합니다.
		 * @details Job, Tool, ToolGroup, Category, Palette, Profile 아이콘과 기존 vector 아이콘의
		 * 목록 렌더링 진입점을 제공합니다.
		 * @ingroup Pipeline
		 */
		class RIGELUI_API D2DListIconRenderer
		{
		public:
			/** @brief 목록 아이콘 renderer를 생성합니다. */
			D2DListIconRenderer();
			/** @brief 목록 아이콘 renderer를 소멸합니다. */
			~D2DListIconRenderer();

			/**
			 * @brief renderer의 복사 생성을 금지합니다.
			 * @note 삭제된 함수이므로 호출할 수 없습니다.
			 */
			D2DListIconRenderer(const D2DListIconRenderer&) = delete;
			/**
			 * @brief renderer의 복사 대입을 금지합니다.
			 * @note 삭제된 함수이므로 호출할 수 없습니다.
			 */
			D2DListIconRenderer& operator=(const D2DListIconRenderer&) = delete;

			/**
			 * @brief 지정한 종류가 의미 목록 아이콘인지 판정합니다.
			 * @param iconKind 판정할 아이콘 종류입니다.
			 * @return Job, Tool, ToolGroup, Category, Palette, Profile 중 하나이면 true입니다.
			 */
			static bool isSemantic(D2DIconKind iconKind);
			/**
			 * @brief 아이콘 종류와 활성 상태에 대응하는 표준 배경색을 반환합니다.
			 * @param iconKind 색상을 조회할 아이콘 종류입니다.
			 * @param enabled 활성 상태이면 true입니다.
			 * @return 의미 아이콘의 식별 색상이며, 비활성 상태 또는 의미 아이콘이 아니면 중립색입니다.
			 */
			static D2D1_COLOR_F semanticColor(D2DIconKind iconKind, bool enabled);
			/**
			 * @brief 의미 아이콘 또는 기존 vector 아이콘을 목록 영역에 그립니다.
			 * @param renderTarget 그리기를 수행할 Direct2D render target입니다.
			 * @param iconKind 그릴 아이콘 종류입니다.
			 * @param enabled 행이 활성 상태이면 true입니다.
			 * @param fallbackBrush 의미 아이콘이 아닌 기존 vector 아이콘에 사용할 brush입니다.
			 * @param rect 아이콘을 그릴 bounds입니다.
			 * @note renderTarget이 nullptr이거나 iconKind가 None이면 아무 것도 그리지 않습니다.
			 * 의미 아이콘이 아닌 경우 fallbackBrush가 nullptr이면 아무 것도 그리지 않습니다.
			 * renderTarget과 fallbackBrush의 소유권은 호출자에게 있으며 호출 동안 유효해야 합니다.
			 * 이 함수는 두 객체의 소유권을 이전하지 않습니다.
			 */
			void draw(ID2D1RenderTarget* renderTarget, D2DIconKind iconKind,
				bool enabled, ID2D1Brush* fallbackBrush, const D2D1_RECT_F& rect);

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};

		/**
		 * @brief text 없이 아이콘만 표시하고 click event를 발생시키는 button control이다.
		 */
		class RIGELUI_API D2DIconButton : public D2DControl
		{
		public:
			using Self = D2DIconButton;
			using Pointer = D2DIconButtonPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DIconButton);

			~D2DIconButton() override;

			/**
			 * @brief 표시할 icon 종류를 설정한다.
			 * @param iconKind 새 icon 종류.
			 */
			void setIconKind(D2DIconKind iconKind);

			/**
			 * @brief 현재 icon 종류를 반환한다.
			 * @return icon 종류.
			 */
			D2DIconKind getIconKind() const;

			/**
			 * @brief active 상태를 설정한다.
			 * @param active active 상태이면 true.
			 */
			void setActive(bool active);

			/**
			 * @brief active 상태를 반환한다.
			 * @return active 상태이면 true.
			 */
			bool isActive() const;

			/**
			 * @brief tooltip text를 설정한다.
			 * @param text tooltip text.
			 */
			void setTooltipText(const String& text);

			/**
			 * @brief tooltip text를 반환한다.
			 * @return tooltip text 참조.
			 */
			const String& getTooltipText() const;

			/**
			 * @brief button corner radius를 설정한다.
			 * @param radius corner radius.
			 */
			void setCornerRadius(float radius);

			/**
			 * @brief button corner radius를 반환한다.
			 * @return corner radius.
			 */
			float getCornerRadius() const;

			/**
			 * @brief 지정 좌표의 tooltip text를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return tooltip text.
			 */
			String getTooltipText(float x, float y) const override;

			/**
			 * @brief mouse down 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief mouse move 입력으로 hover 상태를 갱신한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 상태가 변경되었으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up 입력을 처리하고 필요 시 click을 발생시킨다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;

			/**
			 * @brief Space/Enter key 입력으로 click을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief 현재 theme으로 icon button을 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief 명시 brush 묶음으로 icon button을 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param normalFillBrush normal fill brush.
			 * @param hoverFillBrush hover fill brush.
			 * @param pressedFillBrush pressed fill brush.
			 * @param activeBorderBrush active border brush.
			 * @param iconBrush normal icon brush.
			 * @param activeIconBrush active icon brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				ID2D1Brush* normalFillBrush,
				ID2D1Brush* hoverFillBrush,
				ID2D1Brush* pressedFillBrush,
				ID2D1Brush* activeBorderBrush,
				ID2D1Brush* iconBrush,
				ID2D1Brush* activeIconBrush) const;

			/**
			 * @brief 지정 icon kind를 지정 rect 안에 그린다.
			 * @param renderTarget Direct2D render target.
			 * @param iconKind 그릴 icon 종류.
			 * @param active active 상태이면 true.
			 * @param brush icon brush.
			 * @param rect icon bounds.
			 */
			static void drawIconKind(ID2D1RenderTarget* renderTarget, D2DIconKind iconKind, bool active, ID2D1Brush* brush, const D2D1_RECT_F& rect);

			/// button click 시 발생하는 signal이다.
			RgFastSignal<void(D2DIconButton*)> ClickedEvent;

		protected:
			D2DIconButton();

		private:
			void drawIcon(ID2D1RenderTarget* renderTarget, ID2D1Brush* brush, const D2D1_RECT_F& rect) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
