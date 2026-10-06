#pragma once
#include "RgPipelineDisplayScene.h"
#include "RigelPipeline/RgToolDisplayItem.h"

namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `PipelineDisplaySceneBuilder` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class RIGELVIZ_API PipelineDisplaySceneBuilder
		{
		public:
			/// @brief `build` 작업을 수행합니다.
			/// @param displayPayload `displayPayload` 렌더링 또는 표시 객체를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PipelineDisplayScenePtr build(Image2DToolDisplayPayloadPtr displayPayload);
		};
	}
}
