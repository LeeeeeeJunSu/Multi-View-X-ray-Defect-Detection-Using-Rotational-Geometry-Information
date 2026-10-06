#pragma once

#include "RigelCore/RgImage.h"
#include "RigelCore/RgCoordinateSpaceTree.h"

namespace rg
{
	/// @ingroup VizClass
	/// @brief `DrawingSource` 클래스의 전방 선언입니다.
	class DrawingSource;
	/// @ingroup VizClass
	/// @brief `GraphicDrawingSource` 클래스의 전방 선언입니다.
	class GraphicDrawingSource;
	/// @ingroup VizClass
	/// @brief `ImageDrawingSource` 클래스의 전방 선언입니다.
	class ImageDrawingSource;

	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `IDisplayRenderer` 클래스는 RigelViz 표시 결과를 렌더링하는 클래스입니다.
		/// @details
		/// 화면 또는 offscreen target에 이미지 레이어와 그래픽 요소를 순서대로 그리도록 렌더링 자원을 조율합니다.
		class IDisplayRenderer
		{
		public:
			/// @brief `IDisplayRenderer` 객체가 보유한 리소스를 정리합니다.
			virtual ~IDisplayRenderer() = default;

			/// @brief `setName` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			virtual void setName(const String& name) = 0;
			/// @brief `initialize` 초기화 작업을 수행합니다.
			/// @param hwnd `hwnd` 인자를 전달합니다.
			/// @param viewportSize `viewportSize` 크기 또는 길이 값을 전달합니다.
			virtual void initialize(HWND hwnd, const RgSize2f& viewportSize) = 0;
			/// @brief `cleanUp` 작업을 수행합니다.
			virtual void cleanUp() = 0;

			/// @brief `setBackColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void setBackColor(rgba val) = 0;
			/// @brief `getBackColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual rgba getBackColor() const = 0;
			/// @brief `setPresentSyncEnabled` 값을 설정합니다.
			/// @param enable `enable` 인자를 전달합니다.
			virtual void setPresentSyncEnabled(bool enable) = 0;

			/// @brief `registerImageSource` 작업을 수행합니다.
			/// @param drawingSource `drawingSource` 인자를 전달합니다.
			virtual void registerImageSource(ImageDrawingSource* drawingSource) = 0;
			/// @brief `registerGraphicSource` 작업을 수행합니다.
			/// @param drawingSource `drawingSource` 인자를 전달합니다.
			virtual void registerGraphicSource(GraphicDrawingSource* drawingSource) = 0;
			/// @brief `registerLayerSource` 작업을 수행합니다.
			/// @param drawingSource `drawingSource` 인자를 전달합니다.
			virtual void registerLayerSource(DrawingSource* drawingSource) = 0;
			/// @brief `unregisterDrawingSource` 작업을 수행합니다.
			/// @param drawingSource `drawingSource` 인자를 전달합니다.
			virtual void unregisterDrawingSource(DrawingSource* drawingSource) = 0;

			/// @brief `render` 렌더링 작업을 수행합니다.
			/// @param viewsize `viewsize` 크기 또는 길이 값을 전달합니다.
			/// @param winRect `winRect` 인자를 전달합니다.
			/// @param verticalFlip `verticalFlip` 인자를 전달합니다.
			/// @param spaceTree `spaceTree` 인자를 전달합니다.
			virtual void render(const RgSize2f& viewsize, const RgBox2f& winRect, bool verticalFlip,
				CoordinateSpaceTree<2>& spaceTree) = 0;
			/// @brief `readDisplayPixels` 작업을 수행합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual RgImage2rgbaPtr readDisplayPixels(int x, int y, int width, int height, RgMemType type) = 0;
			/// @brief `supportsGpuReadDisplayPixels` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool supportsGpuReadDisplayPixels() const { return false; }
			/// @brief `copyMappedSourceImageRoi` 작업을 수행합니다.
			/// @param drawingSource `drawingSource` 인자를 전달합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			virtual RgImage2rgbaPtr copyMappedSourceImageRoi(ImageDrawingSource* drawingSource,
				int x, int y, int width, int height, RgMemType type)
			{
				UNREFERENCED_PARAMETER(drawingSource);
				UNREFERENCED_PARAMETER(x);
				UNREFERENCED_PARAMETER(y);
				UNREFERENCED_PARAMETER(width);
				UNREFERENCED_PARAMETER(height);
				UNREFERENCED_PARAMETER(type);
				return nullptr;
			}
			/// @brief `captureImage` 작업을 수행합니다.
			/// @param renderTarget `renderTarget` 인자를 전달합니다.
			/// @param spaceTree `spaceTree` 인자를 전달합니다.
			/// @param verticalFlip `verticalFlip` 인자를 전달합니다.
			/// @param renderingObjectsType `renderingObjectsType` 인자를 전달합니다.
			virtual void captureImage(RgImage2rgbaPtr renderTarget, CoordinateSpaceTree<2>& spaceTree,
				bool verticalFlip, viz::OffscreenRenderType renderingObjectsType) = 0;
			/// @brief `getDebugInfo` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual String getDebugInfo() const { return L""; }

			/// @brief `supportsHardwarePicking` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool supportsHardwarePicking() const { return false; }

			/// @brief `pickGraphicAtPixel` 화면 위치의 선택 대상을 조회합니다.
			/// @param x `x` 인자를 전달합니다.
			/// @param y `y` 인자를 전달합니다.
			/// @param radius `radius` 인자를 전달합니다.
			/// @param graphicSource `graphicSource` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param spaceTree `spaceTree` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual uint32_t pickGraphicAtPixel(int x, int y, int radius, GraphicDrawingSource* graphicSource,
				CoordinateSpaceTree<2>& spaceTree) { return 0; }
		};
	}
}
