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
		class D2DTextFormatCache;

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
		 * @brief Direct2D theme 색상 하나와 색상 존재 여부를 함께 보관하는 값이다.
		 *
		 * HasColor가 false이면 Color는 사용하지 않으며, host는 해당 theme slot의 기존
		 * fallback을 유지한다. render target에 종속된 brush를 소유하지 않는다.
		 * @ingroup Pipeline
		 */
		struct RIGELUI_API D2DThemeColor
		{
			/// 이 slot에 적용할 색상이 있으면 true이다.
			bool HasColor = false;
			/// HasColor가 true일 때 적용할 RGBA 색상이다.
			D2D1_COLOR_F Color = {};
		};

		/**
		 * @brief D2DTheme의 18개 brush 의미와 일치하는 render-target 독립 색상 묶음이다.
		 *
		 * 각 필드 이름은 D2DTheme과 동일하며, 색상이 없는 slot은 D2DThemeColor::HasColor를
		 * false로 둔다. 실제 brush 생성과 수명 관리는 D2DHwndHost가 담당한다.
		 * @ingroup Pipeline
		 */
		struct RIGELUI_API D2DThemeColors
		{
			/// 전체 배경 색상이다.
			D2DThemeColor BackgroundBrush;
			/// 일반 panel 배경 색상이다.
			D2DThemeColor PanelBrush;
			/// header 영역 배경 색상이다.
			D2DThemeColor HeaderBrush;
			/// 기본 row 배경 색상이다.
			D2DThemeColor RowBrush;
			/// 교차 row 배경 색상이다.
			D2DThemeColor AlternateRowBrush;
			/// hover 상태 배경 색상이다.
			D2DThemeColor HoverBrush;
			/// selected/pressed 상태 배경 색상이다.
			D2DThemeColor SelectedBrush;
			/// 일반 border 색상이다.
			D2DThemeColor BorderBrush;
			/// 기본 text 색상이다.
			D2DThemeColor TextBrush;
			/// 보조 text 색상이다.
			D2DThemeColor MutedTextBrush;
			/// focus 상태 border 색상이다.
			D2DThemeColor FocusedBorderBrush;
			/// 주요 강조 색상이다.
			D2DThemeColor PrimaryBrush;
			/// 보조 강조 색상이다.
			D2DThemeColor SecondaryBrush;
			/// 성공 의미 색상이다.
			D2DThemeColor SuccessBrush;
			/// 위험/오류 의미 색상이다.
			D2DThemeColor DangerBrush;
			/// 비활성 상태 색상이다.
			D2DThemeColor DisabledBrush;
			/// 흰색이다.
			D2DThemeColor WhiteBrush;
			/// 비활성 상태 text/icon 전경 색상이다.
			D2DThemeColor DisabledForegroundBrush;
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
		 * @brief 공유 IDWriteTextFormat의 정렬과 줄바꿈 상태를 draw scope 동안 보존한다.
		 *
		 * 전달된 text format은 소유하지 않으며 이 객체보다 오래 유효해야 한다. nullptr은 허용되고
		 * 아무 작업도 하지 않는다. 같은 UI/draw thread에서 공유 format을 임시 변경하는 짧은 scope에만
		 * 사용해야 하며, thread 간 동기화나 text format의 수명 연장을 제공하지 않는다.
		 * @ingroup Pipeline
		 */
		class ScopedTextFormatState
		{
		public:
			/**
			 * @brief 현재 text alignment, paragraph alignment, word wrapping을 저장한다.
			 * @param textFormat 상태를 보존할 비소유 text format 포인터. nullptr이면 no-op이다.
			 */
			explicit ScopedTextFormatState(IDWriteTextFormat* textFormat) noexcept
				: m_textFormat(textFormat)
				, m_textAlignment(textFormat ? textFormat->GetTextAlignment() : DWRITE_TEXT_ALIGNMENT_LEADING)
				, m_paragraphAlignment(textFormat ? textFormat->GetParagraphAlignment() : DWRITE_PARAGRAPH_ALIGNMENT_NEAR)
				, m_wordWrapping(textFormat ? textFormat->GetWordWrapping() : DWRITE_WORD_WRAPPING_WRAP)
			{
			}

			/**
			 * @brief 생성 시 저장한 세 상태를 원래 text format에 복원한다.
			 */
			~ScopedTextFormatState() noexcept
			{
				if (nullptr == m_textFormat)
					return;
				m_textFormat->SetTextAlignment(m_textAlignment);
				m_textFormat->SetParagraphAlignment(m_paragraphAlignment);
				m_textFormat->SetWordWrapping(m_wordWrapping);
			}

			/** @brief 저장한 복원 책임이 중복되지 않도록 복사 생성을 허용하지 않는다. */
			ScopedTextFormatState(const ScopedTextFormatState&) = delete;
			/** @brief 저장한 복원 책임이 중복되지 않도록 복사 대입을 허용하지 않는다. */
			ScopedTextFormatState& operator=(const ScopedTextFormatState&) = delete;
			/** @brief scope와 복원 대상을 고정하기 위해 이동 생성을 허용하지 않는다. */
			ScopedTextFormatState(ScopedTextFormatState&&) = delete;
			/** @brief scope와 복원 대상을 고정하기 위해 이동 대입을 허용하지 않는다. */
			ScopedTextFormatState& operator=(ScopedTextFormatState&&) = delete;

		private:
			IDWriteTextFormat* m_textFormat;
			DWRITE_TEXT_ALIGNMENT m_textAlignment;
			DWRITE_PARAGRAPH_ALIGNMENT m_paragraphAlignment;
			DWRITE_WORD_WRAPPING m_wordWrapping;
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
			/// D2DHwndHost가 소유하는 text format cache의 비소유 포인터이다.
			D2DTextFormatCache* TextFormatCache = nullptr;
			/// OS DPI와 독립적으로 control metrics에 적용할 사용자 UI scale이다.
			float UiScale = 1.0f;

			/**
			 * @brief 요청 속성에 맞는 text format을 소유 참조로 반환한다.
			 * @param family font family 이름.
			 * @param weight font weight.
			 * @param style font style.
			 * @param stretch font stretch.
			 * @param size 양수인 font size.
			 * @param locale locale 이름.
			 * @param out AddRef된 결과를 받을 포인터.
			 * @return 요청 포맷이면 S_OK, 기본 포맷 fallback이면 S_FALSE, 결과가 없으면 실패 HRESULT.
			 * @details TextFormatCache를 사용하는 경우 같은 key의 결과는 공유되는 mutable COM 객체다.
			 * 기본 text format fallback 역시 공유될 수 있다. Cache 없이 WriteFactory를 사용하는 경로는
			 * 새 format을 만들 수 있다. 반환 포인터는 AddRef된 소유 참조이지만, 공유 결과에 영구적인
			 * Set* 변경을 적용하면 안 된다. 임시 변경에는 ScopedTextFormatState를 사용한다.
			 */
			HRESULT getTextFormat(
				const wchar_t* family,
				DWRITE_FONT_WEIGHT weight,
				DWRITE_FONT_STYLE style,
				DWRITE_FONT_STRETCH stretch,
				float size,
				const wchar_t* locale,
				IDWriteTextFormat** out) const;
		};
	}
}
