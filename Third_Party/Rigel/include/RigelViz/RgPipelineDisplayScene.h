#pragma once
#include "RigelCore/RgImage.h"
#include "RgGraphicCollection.h"
#include <vector>

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(PipelineDisplayScene);

		/// @ingroup VizClass
		/// @brief `PipelineDisplayScene` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class RIGELVIZ_API PipelineDisplayScene : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = PipelineDisplayScene;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = PipelineDisplayScenePtr;

			rgNewMacro(Self);
			rgClassNameMacro(PipelineDisplayScene);

		public:
			/// @brief `PipelineDisplayScene` 객체가 보유한 리소스를 정리합니다.
			~PipelineDisplayScene() override;

			/// @brief `getImage` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			BufferedImage2Ptr getImage() const;
			/// @brief `setImage` 값을 설정합니다.
			/// @param image `image` 이미지 객체 또는 이미지 데이터를 전달합니다.
			void setImage(BufferedImage2Ptr image);

			/// @brief `getGraphics` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollectionPtr getGraphics() const;
			/// @brief `setGraphics` 값을 설정합니다.
			/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
			void setGraphics(GraphicCollectionPtr graphics);

			/// @brief `addBinaryOverlay` 대상 객체를 추가합니다.
			/// @param overlay `overlay` 인자를 전달합니다.
			void addBinaryOverlay(RgImage2bPtr overlay);
			/// @brief `getBinaryOverlays` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const std::vector<RgImage2bPtr>& getBinaryOverlays() const;
			/// @brief `numberOfBinaryOverlays` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numberOfBinaryOverlays() const;
			/// @brief `empty` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool empty() const;

		protected:
			PipelineDisplayScene();

		private:
			BufferedImage2Ptr m_image;
			GraphicCollectionPtr m_graphics;
			std::vector<RgImage2bPtr> m_binaryOverlays;
		};
	}
}
