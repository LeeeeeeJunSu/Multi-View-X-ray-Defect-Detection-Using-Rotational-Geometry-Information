#pragma once

/**
 * @file RgD2DMetrics.h
 * @brief RigelUI의 공통 크기 token과 사용자 UI scale 정규화 API를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief RigelUI control이 공유하는 크기 token 값 객체이다.
		 *
		 * @details 모든 값의 단위는 96 DPI 기준 DIP이며 float 정밀도를 유지한다. `base()`는
		 * 기존 화면 크기와 같은 1.0 배율 기준값을 제공하고, `scaled()`는 OS DPI와 독립된
		 * 사용자 UI scale만 적용한다. 픽셀 정렬과 정수 변환은 각 소비처가 담당한다.
		 * @ingroup Pipeline
		 */
		struct RIGELUI_API D2DMetrics
		{
			/// 본문 글꼴 크기이다.
			float fontSizeBody = 0.0f;
			/// 제목 글꼴 크기이다.
			float fontSizeTitle = 0.0f;
			/// 보조 설명 글꼴 크기이다.
			float fontSizeCaption = 0.0f;
			/// 작은 icon의 기준 크기이다.
			float iconSizeSmall = 0.0f;
			/// 중간 icon의 기준 크기이다.
			float iconSizeMedium = 0.0f;
			/// 표준 row 높이이다.
			float rowHeight = 0.0f;
			/// 표준 header 높이이다.
			float headerHeight = 0.0f;
			/// 작은 간격이다.
			float spacingS = 0.0f;
			/// 중간 간격이다.
			float spacingM = 0.0f;
			/// 큰 간격이다.
			float spacingL = 0.0f;
			/// 표준 모서리 반경이다.
			float cornerRadius = 0.0f;

			/**
			 * @brief 지정 사용자 UI scale을 모든 token에 비례 적용한다.
			 * @param uiScale 사용자 UI scale. 유한하지 않으면 1.0, 유한하면 허용 범위로 제한한다.
			 * @return 정규화한 scale이 적용된 새 metrics 값.
			 */
			D2DMetrics scaled(float uiScale) const;

			/**
			 * @brief 기존 화면 크기와 같은 1.0 배율 기준 metrics를 반환한다.
			 * @return 프로세스 수명 동안 유효한 읽기 전용 기준 metrics.
			 */
			static const D2DMetrics& base();

			/**
			 * @brief 허용되는 최소 사용자 UI scale을 반환한다.
			 * @return 최소 scale 0.5.
			 */
			static float minimumUiScale();

			/**
			 * @brief 허용되는 최대 사용자 UI scale을 반환한다.
			 * @return 최대 scale 3.0.
			 */
			static float maximumUiScale();

			/**
			 * @brief 사용자 UI scale을 공통 허용 범위로 정규화한다.
			 * @param uiScale 정규화할 값.
			 * @return NaN과 무한대이면 1.0, 그 외에는 0.5~3.0으로 제한한 값.
			 */
			static float normalizeUiScale(float uiScale);
		};
	}
}
