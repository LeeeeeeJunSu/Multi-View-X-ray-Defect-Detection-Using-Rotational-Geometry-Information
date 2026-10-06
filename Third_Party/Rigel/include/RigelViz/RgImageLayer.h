#pragma once
#include "RgGraphicContainer.h"


namespace rg
{
	rgPointerDeclaration(DrawingSource);
	namespace viz
	{
		rgPointerDeclaration(ImageLayer);

		/// @ingroup VizClass
		/// @brief `ImageLayer` 클래스는 표시 화면의 이미지 또는 그래픽 레이어를 관리하는 클래스입니다.
		/// @details
		/// 레이어의 표시 순서, 가시성, 좌표 변환, 렌더링 속성을 묶어 복수의 화면 요소를 안정적으로 합성합니다.
		class RIGELVIZ_API ImageLayer : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = ImageLayer;

			rgNewMacro(ImageLayer);

			rgClassNameMacro(ImageLayer);

		public:
			/// @brief `ImageLayer` 객체가 보유한 리소스를 정리합니다.
			virtual ~ImageLayer();

		public:


			/// @brief `equals` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(ImageLayerPtr val) const;


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			ImageLayerPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const ImageLayer* rhs);

		public:


			/// @brief `imageAllocated` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool imageAllocated() const;


			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2u getSize() const;


			/// @brief `setSize` 값을 설정합니다.
			/// @param sz `sz` 인자를 전달합니다.
			void setSize(const RgSize2u& sz);


			/// @brief `getImageOpacity` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getImageOpacity() const;


			/// @brief `setImageOpacity` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setImageOpacity(float val);


			/// @brief `getMaskOpacity` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getMaskOpacity() const;


			/// @brief `setMaskOpacity` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setMaskOpacity(float val);


			/// @brief `getPatternColor1` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getPatternColor1() const;


			/// @brief `setPatternColor1` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPatternColor1(rgba val);


			/// @brief `getPatternColor2` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			rgba getPatternColor2() const;


			/// @brief `setPatternColor2` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPatternColor2(rgba val);

			/// @brief `clear` 상태나 collection을 초기화합니다.
			void clear();
			/// @brief `clearOverlay` 상태나 collection을 초기화합니다.
			void clearOverlay();
			/// @brief `clearMask` 상태나 collection을 초기화합니다.
			void clearMask();

		public:


			/// @brief `enabled` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enabled() const;


			/// @brief `enable` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enable(bool val);


			/// @brief `enableImageDrawing` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableImageDrawing(bool val);


			/// @brief `enableImageDrawing` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableImageDrawing() const;


			/// @brief `enableMaskDrawing` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void enableMaskDrawing(bool val);


			/// @brief `enableMaskDrawing` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool enableMaskDrawing() const;


			/// @brief `antiAliasing` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool antiAliasing() const;


			/// @brief `antiAliasing` 작업을 수행합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void antiAliasing(bool val);


			/// @brief `isPixelOriginCenter` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool isPixelOriginCenter() const;


			/// @brief `setPixelOriginCenter` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setPixelOriginCenter(bool val);

		public:


			/// @brief `getImage` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2rgbaPtr getImage();


			/// @brief `uploadImage` 작업을 수행합니다.
			/// @param src `src` 인자를 전달합니다.
			void uploadImage(RgImage2rgbaPtr src);


			/// @brief `uploadBinaryImage` 작업을 수행합니다.
			/// @param src `src` 인자를 전달합니다.
			/// @param clr `clr` 인자를 전달합니다.
			/// @param dx `dx` 인자를 전달합니다.
			/// @param dy `dy` 인자를 전달합니다.
			void uploadBinaryImage(RgImage2bPtr src, rgba clr, int dx = 0, int dy = 0);


			/// @brief `downloadImage` 작업을 수행합니다.
			/// @param dst `dst` 인자를 전달합니다.
			void downloadImage(RgImage2rgbaPtr dst);


			/// @brief `downloadBinaryImage` 작업을 수행합니다.
			/// @param dst `dst` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @param sx `sx` 인자를 전달합니다.
			/// @param sy `sy` 인자를 전달합니다.
			void downloadBinaryImage(RgImage2bPtr dst, uchar val, int sx = 0, int sy = 0);




		public:


			/// @brief `getMaskImage` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			RgImage2bPtr getMaskImage();


			/// @brief `uploadMaskImage` 작업을 수행합니다.
			/// @param src `src` 인자를 전달합니다.
			/// @param dx `dx` 인자를 전달합니다.
			/// @param dy `dy` 인자를 전달합니다.
			void uploadMaskImage(RgImage2bPtr src, int dx = 0, int dy = 0);


			/// @brief `downloadMaskImage` 작업을 수행합니다.
			/// @param dst `dst` 인자를 전달합니다.
			/// @param sx `sx` 인자를 전달합니다.
			/// @param sy `sy` 인자를 전달합니다.
			void downloadMaskImage(RgImage2bPtr dst, int sx = 0, int sy = 0);

		public:
			/// @brief `modified` 작업을 수행합니다.
			void modified();


			/// @brief `getImageSource` 값을 반환합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			DrawingSourcePtr getImageSource();

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);

		private:
			ImageLayer();

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


	}
}
