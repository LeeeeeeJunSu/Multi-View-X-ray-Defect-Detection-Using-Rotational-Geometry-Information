#pragma once
#include "GlTexture.h"


/// @ingroup VizClass
/// @brief `cudaGraphicsResource` 구조체의 전방 선언입니다.
struct cudaGraphicsResource;

namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlPixelBuffer` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlPixelBuffer : public GlObject
		{
		public:
			rgClassNameMacro(GlPixelBuffer);

		public:
			/// @brief `GlPixelBuffer` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param fmt `fmt` 인자를 전달합니다.
			GlPixelBuffer(uint width, uint height, TextureFormat fmt);
			/// @brief `GlPixelBuffer` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlPixelBuffer();

		public:
			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;
			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

		public:
			/// @brief `resize` 그래픽 객체의 기하 상태를 변경합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			void resize(uint width, uint height);
			/// @brief `width` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint width() const { return m_width; }
			/// @brief `height` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint height() const { return m_height; }
			/// @brief `getSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2u getSize() const { return RgSize2u({ m_width, m_height }); }

		public:
			/// @brief `upload` 작업을 수행합니다.
			/// @param dstTex `dstTex` 인자를 전달합니다.
			/// @param srcImg `srcImg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(GlTexture& dstTex, BufferedImage2Ptr srcImg);

			/// @brief `transferToPixelBuffer` 작업을 수행합니다.
			/// @param srcImg `srcImg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool transferToPixelBuffer(BufferedImage2Ptr srcImg);

			/// @brief `transferPboToTexture` 작업을 수행합니다.
			/// @param dstTex `dstTex` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool transferPboToTexture(GlTexture& dstTex);

		private:
			void allocateMemory();

			template <typename ImageType>
			bool transferImgToPbo(typename ImageType::Pointer img);

		private:
			TextureFormat m_internalFormat;
			uint m_width;
			uint m_height;
			void* m_devptr;
			cudaGraphicsResource* m_cudaResource;
		};
	}
}
