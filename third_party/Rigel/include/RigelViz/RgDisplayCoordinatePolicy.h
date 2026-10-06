#pragma once

namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `IDisplayCoordinatePolicy` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class IDisplayCoordinatePolicy
		{
		public:
			/// @brief `IDisplayCoordinatePolicy` 객체가 보유한 리소스를 정리합니다.
			virtual ~IDisplayCoordinatePolicy() = default;

			/// @brief `captureVerticalFlip` 작업을 수행합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool captureVerticalFlip(bool displayVerticalFlip) const = 0;
			/// @brief `readbackOriginY` 작업을 수행합니다.
			/// @param viewportHeight `viewportHeight` 크기 또는 길이 값을 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual int readbackOriginY(int viewportHeight, int y, int height) const = 0;
			/// @brief `readbackNeedsVerticalFlip` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool readbackNeedsVerticalFlip() const = 0;
		};

		/// @ingroup VizClass
		/// @brief `DisplayCoordinatePolicy` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class DisplayCoordinatePolicy : public IDisplayCoordinatePolicy
		{
		public:
			/// @brief `captureVerticalFlip` 작업을 수행합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool captureVerticalFlip(bool displayVerticalFlip) const override;
			/// @brief `readbackOriginY` 작업을 수행합니다.
			/// @param viewportHeight `viewportHeight` 크기 또는 길이 값을 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int readbackOriginY(int viewportHeight, int y, int height) const override;
			/// @brief `readbackNeedsVerticalFlip` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readbackNeedsVerticalFlip() const override;
		};

		/// @ingroup VizClass
		/// @brief `TopDownDisplayCoordinatePolicy` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class TopDownDisplayCoordinatePolicy : public IDisplayCoordinatePolicy
		{
		public:
			/// @brief `captureVerticalFlip` 작업을 수행합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool captureVerticalFlip(bool displayVerticalFlip) const override;
			/// @brief `readbackOriginY` 작업을 수행합니다.
			/// @param viewportHeight `viewportHeight` 크기 또는 길이 값을 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int readbackOriginY(int viewportHeight, int y, int height) const override;
			/// @brief `readbackNeedsVerticalFlip` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool readbackNeedsVerticalFlip() const override;
		};
	}
}
