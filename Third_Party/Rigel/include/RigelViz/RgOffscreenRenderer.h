#pragma once
#include "RgImageDisplay.h"
#include "RgPipelineDisplayScene.h"




namespace rg
{

	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `OffscreenRenderer` 클래스는 RigelViz 표시 결과를 렌더링하는 클래스입니다.
		/// @details
		/// 화면 또는 offscreen target에 이미지 레이어와 그래픽 요소를 순서대로 그리도록 렌더링 자원을 조율합니다.
		class RIGELVIZ_API OffscreenRenderer
		{
		public:
			/// @brief `OffscreenRenderer` 객체를 생성합니다.
			OffscreenRenderer();
			/// @brief `OffscreenRenderer` 객체를 생성합니다.
			/// @param engine `engine` 인자를 전달합니다.
			explicit OffscreenRenderer(DisplayEngine engine);
			/// @brief `OffscreenRenderer` 객체가 보유한 리소스를 정리합니다.
			~OffscreenRenderer();

		public:


			/// @brief `setCoordinateSpaceTree` 값을 설정합니다.
			/// @param tree `tree` 인자를 전달합니다.
			void setCoordinateSpaceTree(const CoordinateSpaceTree<2>& tree);


			/// @brief `setBackgroundColor` 값을 설정합니다.
			/// @param backColor `backColor` 표시 색상 값을 전달합니다.
			void setBackgroundColor(const rgba& backColor);

			/// @brief `getDisplayEngine` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			DisplayEngine getDisplayEngine() const;

		public:


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param srcimg `srcimg` 인자를 전달합니다.
			/// @param windowMin `windowMin` 인자를 전달합니다.
			/// @param windowMax `windowMax` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr draw(GraphicCollectionPtr graphics, BufferedImage2Ptr srcimg, float windowMin, float windowMax);

			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param scene `scene` 인자를 전달합니다.
			/// @param windowMin `windowMin` 인자를 전달합니다.
			/// @param windowMax `windowMax` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr draw(PipelineDisplayScenePtr scene, float windowMin, float windowMax);


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param srcimg `srcimg` 인자를 전달합니다.
			/// @param windowMin `windowMin` 인자를 전달합니다.
			/// @param windowMax `windowMax` 인자를 전달합니다.
			/// @param target `target` 인자를 전달합니다.
			void draw(GraphicCollectionPtr graphics, BufferedImage2Ptr srcimg, float windowMin, float windowMax, RgImage2rgbaPtr target);

			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param scene `scene` 인자를 전달합니다.
			/// @param windowMin `windowMin` 인자를 전달합니다.
			/// @param windowMax `windowMax` 인자를 전달합니다.
			/// @param target `target` 인자를 전달합니다.
			void draw(PipelineDisplayScenePtr scene, float windowMin, float windowMax, RgImage2rgbaPtr target);


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param sz `sz` 인자를 전달합니다.
			/// @param memType `memType` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr draw(GraphicCollectionPtr graphics, const RgSize2u& sz, RgMemType memType);


			/// @brief `draw` 렌더링 작업을 수행합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			/// @param target `target` 인자를 전달합니다.
			void draw(GraphicCollectionPtr graphics, RgImage2rgbaPtr target);


			/// @brief `cleanUp` 작업을 수행합니다.
			void cleanUp();

		private:
			void prepareCaptureTarget(RgImage2rgbaPtr target);

		private:
			DisplayEngine m_displayEngine;
			ImageDisplayPtr m_display;
			HWND	m_Hwnd;
			HINSTANCE m_Instance;
			RgImage2rgbaPtr m_image;
		};
	}
}
