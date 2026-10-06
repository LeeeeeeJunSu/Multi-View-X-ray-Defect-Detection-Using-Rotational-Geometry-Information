#pragma once
#include "RgPixelMapEditor.h"
#include <vector>

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageDisplay);
		rgPointerDeclaration(PixelMapAdaptor);
		rgPointerDeclaration(MultiDisplayPixelMapAdaptor);

		/// @ingroup VizClass
		/// @brief `PixelMapAdaptor` 클래스는 영상 표시를 위한 pixel mapping과 window/level 변환을 관리하는 클래스입니다.
		/// @details
		/// 원본 픽셀 값을 화면 색상 범위로 변환하는 LUT와 조절 지점을 보관하여 표시 대비를 제어합니다.
		class RIGELVIZ_API PixelMapAdaptor
		{
		public:
			/// @ingroup VizEnum
			/// @brief `AdaptorCommunication` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum class AdaptorCommunication { PixelMapToDisplay, DisplayToPixelMap, Both };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = PixelMapAdaptor;
			rgClassNameMacro(PixelMapAdaptor);
			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static PixelMapAdaptorPtr New();

		public:
			/// @brief `PixelMapAdaptor` 객체가 보유한 리소스를 정리합니다.
			~PixelMapAdaptor();

		public:
			/// @brief `connect` 작업을 수행합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @param pixelMapEditor `pixelMapEditor` 인자를 전달합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param com `com` 인자를 전달합니다.
			void connect(ImageDisplayPtr display, PixelMapEditorPtr pixelMapEditor, float minVal, float maxVal, AdaptorCommunication com = AdaptorCommunication::Both);
			/// @brief `disconnect` 작업을 수행합니다.
			void disconnect();
			/// @brief `connected` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool connected() const;
			/// @brief `adjustPixelMapRange` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void adjustPixelMapRange(float minVal, float maxVal);

		private:
			PixelMapAdaptor();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		/// @ingroup VizClass
		/// @brief `MultiDisplayPixelMapAdaptor` 클래스는 영상 표시를 위한 pixel mapping과 window/level 변환을 관리하는 클래스입니다.
		/// @details
		/// 원본 픽셀 값을 화면 색상 범위로 변환하는 LUT와 조절 지점을 보관하여 표시 대비를 제어합니다.
		class RIGELVIZ_API MultiDisplayPixelMapAdaptor
		{
		public:
			/// @ingroup VizEnum
			/// @brief `AdaptorCommunication` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
			enum class AdaptorCommunication { PixelMapToDisplay, DisplayToPixelMap, Both };

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = MultiDisplayPixelMapAdaptor;
			rgClassNameMacro(MultiDisplayPixelMapAdaptor);
			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static MultiDisplayPixelMapAdaptorPtr New();

		public:
			/// @brief `MultiDisplayPixelMapAdaptor` 객체가 보유한 리소스를 정리합니다.
			~MultiDisplayPixelMapAdaptor();

		public:
			/// @brief `connect` 작업을 수행합니다.
			/// @param displays `displays` 렌더링 또는 표시 객체를 전달합니다.
			/// @param pixelMapEditor `pixelMapEditor` 인자를 전달합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			/// @param sourceDisplayIndex `sourceDisplayIndex` 렌더링 또는 표시 객체를 전달합니다.
			/// @param com `com` 인자를 전달합니다.
			void connect(const std::vector<ImageDisplayPtr>& displays,
				PixelMapEditorPtr pixelMapEditor,
				float minVal,
				float maxVal,
				int sourceDisplayIndex = 0,
				AdaptorCommunication com = AdaptorCommunication::Both);

			/// @brief `disconnect` 작업을 수행합니다.
			void disconnect();
			/// @brief `connected` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool connected() const;
			/// @brief `adjustPixelMapRange` 작업을 수행합니다.
			/// @param minVal `minVal` 설정하거나 사용할 값을 전달합니다.
			/// @param maxVal `maxVal` 설정하거나 사용할 값을 전달합니다.
			void adjustPixelMapRange(float minVal, float maxVal);
			/// @brief `addDisplay` 대상 객체를 추가합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			void addDisplay(ImageDisplayPtr display);
			/// @brief `removeDisplay` 대상 객체를 제거합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			void removeDisplay(ImageDisplayPtr display);
			/// @brief `numDisplays` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numDisplays() const;
			/// @brief `setSourceDisplay` 값을 설정합니다.
			/// @param index `index` 인자를 전달합니다.
			void setSourceDisplay(int index);
			/// @brief `getSourceDisplay` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getSourceDisplay() const;
			/// @brief `getSourceDisplayPtr` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageDisplayPtr getSourceDisplayPtr() const;

		private:
			MultiDisplayPixelMapAdaptor();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
