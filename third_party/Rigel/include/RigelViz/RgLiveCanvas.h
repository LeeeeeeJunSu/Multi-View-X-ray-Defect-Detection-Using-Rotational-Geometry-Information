#pragma once
#include <memory>
#include <string>
#include <vector>
#include "RigelCore/RgBufferedImage.h"
#include "RigelViz/RgGraphicCollection.h"

namespace rg {
    namespace viz {
        /// @ingroup VizEnum
        /// @brief `DisplayEngine` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
        enum class DisplayEngine;
        rgPointerDeclaration(LiveCanvas);
        rgPointerDeclaration(MultiLiveCanvas);

        /// @ingroup VizEnum
        /// @brief `MultiCanvasType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
        enum MultiCanvasType
        {
            SingleView, ///< SingleView 옵션을 의미합니다.
            MultiView ///< MultiView 옵션을 의미합니다.
        };

        /// @ingroup VizClass
        /// @brief `LiveCanvas` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
        /// @details
        /// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
        class RIGELVIZ_API LiveCanvas : public Object {
        public:
            /// @brief `Self` 타입 별칭입니다.
            using Self = LiveCanvas;
            rgNewMacro(Self);
            rgClassNameMacro(LiveCanvas);

            /// @brief `LiveCanvas` 객체를 생성합니다.
            LiveCanvas();
            /// @brief `LiveCanvas` 객체가 보유한 리소스를 정리합니다.
            virtual ~LiveCanvas();

            /// @brief `setImage` 값을 설정합니다.
            /// @param img `img` 인자를 전달합니다.
            /// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
            void setImage(BufferedImage2Ptr img, GraphicCollectionPtr graphics = nullptr);

            /// @brief `setImages` 값을 설정합니다.
            /// @param images `images` 이미지 객체 또는 이미지 데이터를 전달합니다.
            /// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
            void setImages(const std::vector<BufferedImage2Ptr>& images,
                const std::vector<GraphicCollectionPtr>& graphics = std::vector<GraphicCollectionPtr>());

            /// @brief `setImage` 값을 설정합니다.
            /// @param img `img` 인자를 전달합니다.
            /// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
            void setImage(BufferedImage<1>::Pointer img, GraphicCollectionPtr graphics = nullptr);

            /// @brief `setImage` 값을 설정합니다.
            /// @param img `img` 인자를 전달합니다.
            /// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
            void setImage(BufferedImage3Ptr img, const std::vector<GraphicCollectionPtr>& graphics = std::vector<GraphicCollectionPtr>());

            /// @brief `setDisplayRange` 값을 설정합니다.
            /// @param min `min` 인자를 전달합니다.
            /// @param max `max` 인자를 전달합니다.
            void setDisplayRange(float min, float max);

            /// @brief `setAutoDisplayRange` 값을 설정합니다.
            void setAutoDisplayRange();

            /// @brief `setDisplayEngine` 값을 설정합니다.
            /// @param engine `engine` 인자를 전달합니다.
            void setDisplayEngine(DisplayEngine engine);
            /// @brief `getDisplayEngine` 값을 반환합니다.
            /// @return 계산되거나 조회된 값을 반환합니다.
            DisplayEngine getDisplayEngine() const;

            /// @brief `setOverlayFileName` 값을 설정합니다.
            /// @param text `text` 인자를 전달합니다.
            void setOverlayFileName(const rg::String& text);

            /// @brief `show` 작업을 수행합니다.
            /// @param width `width` 크기 또는 길이 값을 전달합니다.
            /// @param height `height` 크기 또는 길이 값을 전달합니다.
            /// @param title `title` 인자를 전달합니다.
            void show(int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

         public:
            /// @ingroup VizClass
            /// @brief `impl` 구조체의 전방 선언입니다.
            struct impl;
            /// @brief `m_impl` 값을 저장합니다.
            std::unique_ptr<impl> m_impl;
        };

        /// @ingroup VizClass
        /// @brief `MultiLiveCanvas` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
        /// @details
        /// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
        class RIGELVIZ_API MultiLiveCanvas : public Object {
        public:
            /// @brief `Self` 타입 별칭입니다.
            using Self = MultiLiveCanvas;
            rgNewMacro(Self);
            rgClassNameMacro(MultiLiveCanvas);

            /// @brief `MultiLiveCanvas` 객체를 생성합니다.
            MultiLiveCanvas();
            /// @brief `MultiLiveCanvas` 객체가 보유한 리소스를 정리합니다.
            virtual ~MultiLiveCanvas();

            /// @brief `setImages` 값을 설정합니다.
            /// @param images `images` 이미지 객체 또는 이미지 데이터를 전달합니다.
            /// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
            void setImages(const std::vector<BufferedImage2Ptr>& images,
                const std::vector<GraphicCollectionPtr>& graphics = std::vector<GraphicCollectionPtr>());

            /// @brief `setDisplayRange` 값을 설정합니다.
            /// @param min `min` 인자를 전달합니다.
            /// @param max `max` 인자를 전달합니다.
            void setDisplayRange(float min, float max);
            /// @brief `setAutoDisplayRange` 값을 설정합니다.
            void setAutoDisplayRange();
            /// @brief `setSourceDisplayIndex` 값을 설정합니다.
            /// @param index `index` 인자를 전달합니다.
            void setSourceDisplayIndex(int index);
            /// @brief `setTitles` 값을 설정합니다.
            /// @param titles `titles` 인자를 전달합니다.
            void setTitles(const std::vector<rg::String>& titles);

            /// @brief `show` 작업을 수행합니다.
            /// @param width `width` 크기 또는 길이 값을 전달합니다.
            /// @param height `height` 크기 또는 길이 값을 전달합니다.
            /// @param title `title` 인자를 전달합니다.
            void show(int width = 1400, int height = 900, const rg::String& title = L"MultiLiveCanvas");

        public:
            /// @ingroup VizClass
            /// @brief `impl` 구조체의 전방 선언입니다.
            struct impl;
            /// @brief `m_impl` 값을 저장합니다.
            std::unique_ptr<impl> m_impl;
        };
    }
}


/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage2Ptr img, int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage<1>::Pointer img, int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param coll `coll` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage<1>::Pointer img, rg::viz::GraphicCollectionPtr coll, int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param coll `coll` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage2Ptr img, rg::viz::GraphicCollectionPtr coll,  int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage3Ptr img, int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param img `img` 인자를 전달합니다.
/// @param coll `coll` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(rg::BufferedImage3Ptr img, const std::vector<rg::viz::GraphicCollectionPtr>& coll, int width = 1024, int height = 800, const rg::String& title = L"LiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param images `images` 이미지 객체 또는 이미지 데이터를 전달합니다.
/// @param type `type` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(const std::vector<rg::BufferedImage2Ptr>& images, rg::viz::MultiCanvasType type = rg::viz::MultiCanvasType::MultiView, int width = 1400, int height = 900, const rg::String& title = L"MultiLiveCanvas");

/// @ingroup VizFunction
/// @brief `rgShowCanvas` 작업을 수행합니다.
/// @param images `images` 이미지 객체 또는 이미지 데이터를 전달합니다.
/// @param graphics `graphics` 그래픽 객체 또는 annotation을 전달합니다.
/// @param type `type` 인자를 전달합니다.
/// @param width `width` 크기 또는 길이 값을 전달합니다.
/// @param height `height` 크기 또는 길이 값을 전달합니다.
/// @param title `title` 인자를 전달합니다.
RIGELVIZ_API void rgShowCanvas(const std::vector<rg::BufferedImage2Ptr>& images, const std::vector<rg::viz::GraphicCollectionPtr>& graphics, rg::viz::MultiCanvasType type = rg::viz::MultiCanvasType::MultiView, int width = 1400, int height = 900, const rg::String& title = L"MultiLiveCanvas");
