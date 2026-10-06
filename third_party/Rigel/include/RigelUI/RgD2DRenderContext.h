#pragma once
#include <d2d1.h>
#include <dwrite.h>

/**
 * @file RgD2DRenderContext.h
 * @brief RigelUI Direct2D 렌더링 context와 theme brush 묶음을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief D2DHwndHost에 적용할 수 있는 기본 theme preset이다.
		 */
		enum class D2DThemePreset
		{
			/// 밝은 cool-teal theme이다.
			CoolTealLight,
			/// 어두운 navy theme이다.
			DarkNavy,
			/// 중간 명도의 slate theme이다.
			SlateDim
		};

		/**
		 * @brief RigelUI control들이 공유하는 Direct2D brush theme이다.
		 *
		 * D2DHwndHost가 생성한 brush 포인터를 담는 얕은 참조 구조체이며, control은 이 값을
		 * 소유하지 않는다. 각 brush는 렌더링 pass 동안 유효해야 한다.
		 */
		struct RIGELUI_API D2DTheme
		{
			/// 전체 배경 brush이다.
			ID2D1Brush* BackgroundBrush = nullptr;
			/// 일반 panel 배경 brush이다.
			ID2D1Brush* PanelBrush = nullptr;
			/// header 영역 배경 brush이다.
			ID2D1Brush* HeaderBrush = nullptr;
			/// 기본 row 배경 brush이다.
			ID2D1Brush* RowBrush = nullptr;
			/// 교차 row 배경 brush이다.
			ID2D1Brush* AlternateRowBrush = nullptr;
			/// hover 상태 배경 brush이다.
			ID2D1Brush* HoverBrush = nullptr;
			/// selected/pressed 상태 배경 brush이다.
			ID2D1Brush* SelectedBrush = nullptr;
			/// 일반 border brush이다.
			ID2D1Brush* BorderBrush = nullptr;
			/// 기본 text brush이다.
			ID2D1Brush* TextBrush = nullptr;
			/// 보조 text brush이다.
			ID2D1Brush* MutedTextBrush = nullptr;
			/// focus 상태 border brush이다.
			ID2D1Brush* FocusedBorderBrush = nullptr;
			/// 주요 강조색 brush이다.
			ID2D1Brush* PrimaryBrush = nullptr;
			/// 보조 강조색 brush이다.
			ID2D1Brush* SecondaryBrush = nullptr;
			/// 성공 의미 brush이다.
			ID2D1Brush* SuccessBrush = nullptr;
			/// 위험/오류 의미 brush이다.
			ID2D1Brush* DangerBrush = nullptr;
			/// 비활성 상태 brush이다.
			ID2D1Brush* DisabledBrush = nullptr;
			/// 흰색 brush이다.
			ID2D1Brush* WhiteBrush = nullptr;
			/// 비활성 상태 text/icon 전경 brush이다. nullptr이면 기존 비활성 전경 fallback을 사용한다.
			ID2D1Brush* DisabledForegroundBrush = nullptr;
		};

		/**
		 * @brief 일반 control 구현에서 사용할 수 있도록 D2DTheme을 의미별 token으로 재분류한 값이다.
		 *
		 * 새 drawing code는 theme brush를 직접 고르기보다 이 token을 통해 normal/hover/pressed,
		 * text/icon/track/thumb 같은 control 의미에 맞는 brush를 선택한다.
		 */
		struct RIGELUI_API D2DControlThemeTokens
		{
			/// normal 상태 fill brush이다.
			ID2D1Brush* NormalFillBrush = nullptr;
			/// 전체 배경 brush이다.
			ID2D1Brush* BackgroundBrush = nullptr;
			/// hover 상태 fill brush이다.
			ID2D1Brush* HoverFillBrush = nullptr;
			/// pressed 또는 selected 상태 fill brush이다.
			ID2D1Brush* PressedFillBrush = nullptr;
			/// active/focused 상태 border brush이다.
			ID2D1Brush* ActiveBorderBrush = nullptr;
			/// normal 상태 border brush이다.
			ID2D1Brush* NormalBorderBrush = nullptr;
			/// 기본 text brush이다.
			ID2D1Brush* TextBrush = nullptr;
			/// 보조 text brush이다.
			ID2D1Brush* MutedTextBrush = nullptr;
			/// 보조 icon brush이다.
			ID2D1Brush* MutedIconBrush = nullptr;
			/// active icon brush이다.
			ID2D1Brush* ActiveIconBrush = nullptr;
			/// disabled 상태 brush이다.
			ID2D1Brush* DisabledBrush = nullptr;
			/// disabled 상태 text/icon 전경 brush이다.
			ID2D1Brush* DisabledForegroundBrush = nullptr;
			/// secondary brush이다.
			ID2D1Brush* SecondaryBrush = nullptr;
			/// white brush이다.
			ID2D1Brush* WhiteBrush = nullptr;
			/// success brush이다.
			ID2D1Brush* SuccessBrush = nullptr;
			/// danger brush이다.
			ID2D1Brush* DangerBrush = nullptr;
			/// scroll/slider track brush이다.
			ID2D1Brush* TrackBrush = nullptr;
			/// scroll/slider thumb brush이다.
			ID2D1Brush* ThumbBrush = nullptr;
			/// panel 영역 fill brush이다.
			ID2D1Brush* PanelFillBrush = nullptr;
			/// header 영역 fill brush이다.
			ID2D1Brush* HeaderFillBrush = nullptr;
			/// footer 영역 fill brush이다.
			ID2D1Brush* FooterFillBrush = nullptr;
			/// editor 영역 fill brush이다.
			ID2D1Brush* EditorFillBrush = nullptr;
			/// row fill brush이다.
			ID2D1Brush* RowFillBrush = nullptr;
			/// alternate row fill brush이다.
			ID2D1Brush* AlternateRowFillBrush = nullptr;
			/// selection fill brush이다.
			ID2D1Brush* SelectionFillBrush = nullptr;

			/**
			 * @brief D2DTheme에서 control theme token 묶음을 만든다.
			 * @param theme 변환할 기본 theme.
			 * @return 의미별 brush token 묶음.
			 */
			static D2DControlThemeTokens fromTheme(const D2DTheme& theme)
			{
				D2DControlThemeTokens tokens;
				tokens.NormalFillBrush = theme.PanelBrush;
				tokens.BackgroundBrush = theme.BackgroundBrush;
				tokens.HoverFillBrush = theme.HoverBrush;
				tokens.PressedFillBrush = theme.SelectedBrush;
				tokens.ActiveBorderBrush = theme.FocusedBorderBrush ? theme.FocusedBorderBrush : theme.PrimaryBrush;
				tokens.NormalBorderBrush = theme.BorderBrush;
				tokens.TextBrush = theme.TextBrush;
				tokens.MutedTextBrush = theme.MutedTextBrush;
				tokens.MutedIconBrush = theme.MutedTextBrush;
				tokens.ActiveIconBrush = theme.PrimaryBrush;
				tokens.DisabledBrush = theme.DisabledBrush;
				tokens.DisabledForegroundBrush = theme.DisabledForegroundBrush;
				tokens.SecondaryBrush = theme.SecondaryBrush;
				tokens.WhiteBrush = theme.WhiteBrush;
				tokens.SuccessBrush = theme.SuccessBrush;
				tokens.DangerBrush = theme.DangerBrush;
				tokens.TrackBrush = theme.HoverBrush ? theme.HoverBrush : theme.BorderBrush;
				tokens.ThumbBrush = theme.MutedTextBrush ? theme.MutedTextBrush : theme.BorderBrush;
				tokens.PanelFillBrush = theme.PanelBrush ? theme.PanelBrush : theme.BackgroundBrush;
				tokens.HeaderFillBrush = theme.HeaderBrush ? theme.HeaderBrush : (theme.PanelBrush ? theme.PanelBrush : theme.BackgroundBrush);
				tokens.FooterFillBrush = theme.PanelBrush ? theme.PanelBrush : theme.BackgroundBrush;
				tokens.EditorFillBrush = theme.BackgroundBrush ? theme.BackgroundBrush : theme.PanelBrush;
				tokens.RowFillBrush = theme.RowBrush ? theme.RowBrush : (theme.PanelBrush ? theme.PanelBrush : theme.BackgroundBrush);
				tokens.AlternateRowFillBrush = theme.AlternateRowBrush ? theme.AlternateRowBrush : (theme.BackgroundBrush ? theme.BackgroundBrush : theme.PanelBrush);
				tokens.SelectionFillBrush = theme.SelectedBrush ? theme.SelectedBrush : theme.HoverBrush;
				return tokens;
			}

			/**
			 * @brief control fill 상태에 맞는 brush를 선택한다.
			 * @param selected 선택 상태이면 true.
			 * @param hovered hover 상태이면 true.
			 * @param pressed pressed 상태이면 true.
			 * @param active active 상태이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 fill brush. 배경을 그리지 않으면 nullptr.
			 */
			ID2D1Brush* resolveFillBrush(bool selected, bool hovered, bool pressed, bool active, bool enabled) const
			{
				if (false == enabled)
					return DisabledBrush ? DisabledBrush : NormalFillBrush;
				if (pressed)
					return PressedFillBrush ? PressedFillBrush : (HoverFillBrush ? HoverFillBrush : NormalFillBrush);
				if (selected)
					return PressedFillBrush ? PressedFillBrush : (HoverFillBrush ? HoverFillBrush : NormalFillBrush);
				if (hovered)
					return HoverFillBrush ? HoverFillBrush : NormalFillBrush;
				if (active)
					return NormalFillBrush;
				return nullptr;
			}

			/**
			 * @brief icon 상태에 맞는 brush를 선택한다.
			 * @param active active 상태이면 true.
			 * @param hovered hover 상태이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 icon brush.
			 */
			ID2D1Brush* resolveIconBrush(bool active, bool hovered, bool enabled) const
			{
				if (false == enabled)
					return DisabledForegroundBrush ? DisabledForegroundBrush : (DisabledBrush ? DisabledBrush : MutedIconBrush);
				if ((active || hovered) && ActiveIconBrush)
					return ActiveIconBrush;
				return MutedIconBrush ? MutedIconBrush : TextBrush;
			}

			/**
			 * @brief active/focus 상태 border brush를 선택한다.
			 * @param active active 상태이면 true.
			 * @param focused focus 상태이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 border brush. 강조 border가 없으면 nullptr.
			 */
			ID2D1Brush* resolveBorderBrush(bool active, bool focused, bool enabled) const
			{
				if (false == enabled)
					return nullptr;
				if ((active || focused) && ActiveBorderBrush)
					return ActiveBorderBrush;
				return nullptr;
			}

			/**
			 * @brief 기본 border brush를 선택한다.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 border brush.
			 */
			ID2D1Brush* resolveDefaultBorderBrush(bool enabled) const
			{
				if (false == enabled)
					return DisabledBrush ? DisabledBrush : NormalBorderBrush;
				return NormalBorderBrush;
			}

			/**
			 * @brief text 상태에 맞는 brush를 선택한다.
			 * @param muted 보조 text이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 text brush.
			 */
			ID2D1Brush* resolveTextBrush(bool muted, bool enabled) const
			{
				if (false == enabled)
					return DisabledForegroundBrush ? DisabledForegroundBrush : (DisabledBrush ? DisabledBrush : (muted ? MutedTextBrush : TextBrush));
				return muted && MutedTextBrush ? MutedTextBrush : TextBrush;
			}

			/**
			 * @brief track 상태에 맞는 brush를 선택한다.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 track brush.
			 */
			ID2D1Brush* resolveTrackBrush(bool enabled) const
			{
				if (false == enabled)
					return DisabledBrush ? DisabledBrush : TrackBrush;
				return TrackBrush;
			}

			/**
			 * @brief thumb 상태에 맞는 brush를 선택한다.
			 * @param active active 상태이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 thumb brush.
			 */
			ID2D1Brush* resolveThumbBrush(bool active, bool enabled) const
			{
				if (false == enabled)
					return DisabledBrush ? DisabledBrush : ThumbBrush;
				if (active && ActiveIconBrush)
					return ActiveIconBrush;
				return ThumbBrush;
			}

			/**
			 * @brief 성공/위험 의미 상태에 맞는 brush를 선택한다.
			 * @param success 성공 의미이면 true.
			 * @param danger 위험 의미이면 true.
			 * @param enabled enabled 상태이면 true.
			 * @return 선택된 semantic brush.
			 */
			ID2D1Brush* resolveSemanticBrush(bool success, bool danger, bool enabled) const
			{
				if (false == enabled)
					return DisabledForegroundBrush ? DisabledForegroundBrush : DisabledBrush;
				if (danger && DangerBrush)
					return DangerBrush;
				if (success && SuccessBrush)
					return SuccessBrush;
				return ActiveIconBrush ? ActiveIconBrush : TextBrush;
			}
		};

		/**
		 * @brief control draw/measure에 전달되는 Direct2D 렌더링 context이다.
		 *
		 * D2DHwndHost가 보유한 Direct2D/DWrite 리소스와 현재 theme, DPI scale을 묶어
		 * control tree에 전달한다. 포인터들은 호출 중에만 유효한 비소유 참조이다.
		 */
		struct RIGELUI_API D2DRenderContext
		{
			/// Direct2D factory이다.
			ID2D1Factory* Factory = nullptr;
			/// 현재 render target이다.
			ID2D1RenderTarget* RenderTarget = nullptr;
			/// DirectWrite factory이다.
			IDWriteFactory* WriteFactory = nullptr;
			/// 기본 text format이다.
			IDWriteTextFormat* TextFormat = nullptr;
			/// 현재 theme brush 묶음이다.
			D2DTheme Theme;
			/// X축 DPI scale이다.
			float DpiScaleX = 1.0f;
			/// Y축 DPI scale이다.
			float DpiScaleY = 1.0f;
		};
	}
}
