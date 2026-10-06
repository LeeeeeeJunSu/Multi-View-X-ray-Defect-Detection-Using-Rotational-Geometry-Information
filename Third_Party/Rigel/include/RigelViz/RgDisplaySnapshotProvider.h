#pragma once
#include "RgDisplayRenderer.h"
#include "RgDisplayCoordinatePolicy.h"
#include "RgImageDrawingSource.h"

namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `IDisplaySnapshotProvider` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class IDisplaySnapshotProvider
		{
		public:
			/// @brief `IDisplaySnapshotProvider` 객체가 보유한 리소스를 정리합니다.
			virtual ~IDisplaySnapshotProvider() = default;

			/// @brief `copyDisplayImage` 작업을 수행합니다.
			/// @param displaySource `displaySource` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param imageSize `imageSize` 이미지 객체 또는 이미지 데이터를 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual RgImage2rgbaPtr copyDisplayImage(const ImageDrawingSourcePtr& displaySource,
				IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				const RgSize2u& imageSize, RgMemType memType) const = 0;

			/// @brief `copyDisplayImageRoi` 작업을 수행합니다.
			/// @param displaySource `displaySource` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param imageSize `imageSize` 이미지 객체 또는 이미지 데이터를 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual RgImage2rgbaPtr copyDisplayImageRoi(const ImageDrawingSourcePtr& displaySource,
				IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				const RgSize2u& imageSize, int x, int y, int width, int height, RgMemType memType) const = 0;

			/// @brief `readDisplayPixels` 작업을 수행합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual RgImage2rgbaPtr readDisplayPixels(IDisplayRenderer& renderer,
				const IDisplayCoordinatePolicy& coordinatePolicy, const RgSize2f& viewportSize,
				int x, int y, int width, int height, RgMemType memType) const = 0;

			/// @brief `captureImage` 작업을 수행합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderTarget `renderTarget` 인자를 전달합니다.
			/// @param renderType `renderType` 인자를 전달합니다.
			virtual void captureImage(IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				RgImage2rgbaPtr renderTarget, OffscreenRenderType renderType) const = 0;
		};

		/// @ingroup VizClass
		/// @brief `DisplaySnapshotProvider` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class DisplaySnapshotProvider : public IDisplaySnapshotProvider
		{
		public:
			/// @brief `copyDisplayImage` 작업을 수행합니다.
			/// @param displaySource `displaySource` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param imageSize `imageSize` 이미지 객체 또는 이미지 데이터를 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr copyDisplayImage(const ImageDrawingSourcePtr& displaySource,
				IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				const RgSize2u& imageSize, RgMemType memType) const override;

			/// @brief `copyDisplayImageRoi` 작업을 수행합니다.
			/// @param displaySource `displaySource` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param imageSize `imageSize` 이미지 객체 또는 이미지 데이터를 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr copyDisplayImageRoi(const ImageDrawingSourcePtr& displaySource,
				IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				const RgSize2u& imageSize, int x, int y, int width, int height, RgMemType memType) const override;

			/// @brief `readDisplayPixels` 작업을 수행합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr readDisplayPixels(IDisplayRenderer& renderer,
				const IDisplayCoordinatePolicy& coordinatePolicy, const RgSize2f& viewportSize,
				int x, int y, int width, int height, RgMemType memType) const override;

			/// @brief `captureImage` 작업을 수행합니다.
			/// @param renderer `renderer` 렌더링 또는 표시 객체를 전달합니다.
			/// @param coordinateSpaceTree `coordinateSpaceTree` 좌표 값을 전달합니다.
			/// @param coordinatePolicy `coordinatePolicy` 좌표 값을 전달합니다.
			/// @param displayVerticalFlip `displayVerticalFlip` 렌더링 또는 표시 객체를 전달합니다.
			/// @param renderTarget `renderTarget` 인자를 전달합니다.
			/// @param renderType `renderType` 인자를 전달합니다.
			void captureImage(IDisplayRenderer& renderer, CoordinateSpaceTree<2>& coordinateSpaceTree,
				const IDisplayCoordinatePolicy& coordinatePolicy, bool displayVerticalFlip,
				RgImage2rgbaPtr renderTarget, OffscreenRenderType renderType) const override;

		private:
			static RgImage2rgbaPtr copyRoiFromImage(RgImage2rgbaPtr image, int x, int y, int width, int height, RgMemType memType);
		};
	}
}
