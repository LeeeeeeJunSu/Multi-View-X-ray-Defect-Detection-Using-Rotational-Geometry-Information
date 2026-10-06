#pragma once
#include "RgImageDisplay.h"
#include "RigelCore/RgHistogram.h"
#include "RigelCore/RgSignal.hpp"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(PixelMapEditor);
		rgPointerDeclaration(GraphicHistogram);

		/// @ingroup VizClass
		/// @brief `PixelMapEditor` 클래스는 영상 표시를 위한 pixel mapping과 window/level 변환을 관리하는 클래스입니다.
		/// @details
		/// 원본 픽셀 값을 화면 색상 범위로 변환하는 LUT와 조절 지점을 보관하여 표시 대비를 제어합니다.
		class RIGELVIZ_API PixelMapEditor : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = PixelMapEditor;

			rgNewMacro(Self);
			rgClassNameMacro(PixelMapEditor);

		public:
			/// @brief `PixelMapEditor` 객체가 보유한 리소스를 정리합니다.
			virtual ~PixelMapEditor();

		public:
			/// @brief `initialize` 초기화 작업을 수행합니다.
			/// @param hwnd `hwnd` 인자를 전달합니다.
			/// @param viewportSize HWND client 영역의 물리 픽셀 크기를 전달합니다.
			void initialize(HWND hwnd, const RgSize2f& viewportSize);
			/// @brief `cleanUp` 작업을 수행합니다.
			void cleanUp();
			/// @brief `initialized` 초기화 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool initialized() const;
			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param viewportSize HWND client 영역의 물리 픽셀 크기를 전달합니다.
			void resize(const RgSize2f& viewportSize);
			/// @brief `fitImage` 작업을 수행합니다.
			void fitImage();

		public:
			/// @brief `getBackColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getBackColor() const;
			/// @brief `setBackColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBackColor(rgba val);
			/// @brief `getTextColor` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getTextColor() const;
			/// @brief `setTextColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setTextColor(rgba val);
			/// @brief `render` 렌더링 작업을 수행합니다.
			void render() const;
			/// @brief `setUseInternalContextMenu` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setUseInternalContextMenu(bool val);
			/// @brief `getUseInternalContextMenu` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getUseInternalContextMenu() const;

		public:
			/// @brief `setPixelMapType` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPixelMapType(PixelMapType val);
			/// @brief `getPixelMapType` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			PixelMapType getPixelMapType() const;
			/// @brief `setIntensityRange` 값을 설정합니다.
			/// @param rangeMin `rangeMin` 인자를 전달합니다.
			/// @param rangeMax `rangeMax` 인자를 전달합니다.
			void setIntensityRange(float rangeMin, float rangeMax);

		public:
			/// @brief `getWidget` 값을 반환합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getWidget(PixelMapType val);
			/// @brief `getAllowOutsideBoundingBox` 값을 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool getAllowOutsideBoundingBox() const;
			/// @brief `setAllowOutsideBoundingBox` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAllowOutsideBoundingBox(bool val);

		public:
			/// @brief `OnImageUpdated` 작업을 수행합니다.
			/// @param img `img` 인자를 전달합니다.
			void OnImageUpdated(BufferedImage<2>* img);

		public:
			/// @brief `PixelMapChangedEvent` 값을 저장합니다.
			RgFastSignal<void(PixelMapType, GraphicObject*)> PixelMapChangedEvent;
			/// @brief `IntensityRangeChangedEvent` 값을 저장합니다.
			RgFastSignal<void(float MinValue, float MaxValue)> IntensityRangeChangedEvent;
			/// @brief `PixelMapEditFinishedEvent` 값을 저장합니다.
			RgFastSignal<void()> PixelMapEditFinishedEvent;

		public:
			/// @brief `setHistogram` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setHistogram(const HistogramPtr val);
			/// @brief `getHistogram` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const HistogramPtr getHistogram() const;
			/// @brief `getGraphicHistogram` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicHistogramPtr getGraphicHistogram();
			/// @brief `getGraphicHistogram` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const GraphicHistogramPtr getGraphicHistogram() const;

		private:
			friend class PixelMapAdaptor;

			PixelMapEditor();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
