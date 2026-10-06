#pragma once

#include "RigelUI/RgD2DControl.h"

#include <memory>

/**
 * @file RgD2DLabel.h
 * @brief 단순 text label control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DLabel);

		/**
		 * @brief 읽기 전용 text를 표시하는 label control이다.
		 *
		 * muted/bold/word-wrap 옵션으로 정보성 text, 보조 text, 제목 text를 표현한다.
		 */
		class RIGELUI_API D2DLabel : public D2DControl
		{
		public:
			using Self = D2DLabel;
			using Pointer = D2DLabelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DLabel);

			~D2DLabel() override;

			/**
			 * @brief label text를 설정한다.
			 * @param text 표시할 문자열.
			 */
			void setText(const String& text);

			/**
			 * @brief label text를 반환한다.
			 * @return text 참조.
			 */
			const String& getText() const;

			/**
			 * @brief muted text 표시 여부를 설정한다.
			 * @param muted muted text이면 true.
			 */
			void setMuted(bool muted);

			/**
			 * @brief muted text 표시 여부를 반환한다.
			 * @return muted 상태이면 true.
			 */
			bool isMuted() const;

			/**
			 * @brief bold text 표시 여부를 설정한다.
			 * @param bold bold text이면 true.
			 */
			void setBold(bool bold);

			/**
			 * @brief bold text 표시 여부를 반환한다.
			 * @return bold 상태이면 true.
			 */
			bool isBold() const;

			/**
			 * @brief word wrap 사용 여부를 설정한다.
			 * @param wordWrap word wrap을 사용하면 true.
			 */
			void setWordWrap(bool wordWrap);

			/**
			 * @brief word wrap 사용 여부를 반환한다.
			 * @return word wrap 사용 중이면 true.
			 */
			bool getWordWrap() const;

			/**
			 * @brief 영역을 넘는 text를 줄임표로 잘라 표시할지 설정한다.
			 *
			 * 기본값은 true다. false로 두면 text가 글자 중간에서 잘리고 잘렸다는 표시가 남지 않는다.
			 *
			 * @param ellipsis 줄임표를 사용하면 true.
			 */
			void setEllipsis(bool ellipsis);

			/**
			 * @brief 줄임표 사용 여부를 반환한다.
			 * @return 줄임표를 사용 중이면 true.
			 */
			bool getEllipsis() const;

			/**
			 * @brief text 표시 크기를 기준으로 desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief label text를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief 표시 영역을 넘어 잘린 경우에 한해 전체 text를 tooltip으로 반환한다.
			 *
			 * 잘리지 않았으면 화면에 이미 다 보이므로 빈 문자열을 반환한다.
			 * 잘림 여부는 마지막 draw 시점의 bounds를 기준으로 판단하므로, 그린 적이 없으면
			 * tooltip도 나오지 않는다.
			 *
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 잘렸으면 전체 text, 아니면 빈 문자열.
			 */
			String getTooltipText(float x, float y) const override;

		protected:
			D2DLabel();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
