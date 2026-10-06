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
		/// @brief `GlCudaTextureInterop` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlCudaTextureInterop : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GlCudaTextureInterop;
			rgClassNameMacro(GlCudaTextureInterop);

		public:
			/// @brief `GlCudaTextureInterop` 객체를 생성합니다.
			GlCudaTextureInterop();
			/// @brief `GlCudaTextureInterop` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlCudaTextureInterop();

			/// @brief `connect` 작업을 수행합니다.
			/// @param tex `tex` 인자를 전달합니다.
			void connect(GlTexture* tex);
			/// @brief `disconnect` 작업을 수행합니다.
			void disconnect();
			/// @brief `connected` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool connected() const;

		public:
			/// @brief `upload` 작업을 수행합니다.
			/// @param srcImg `srcImg` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool upload(BufferedImage2Ptr srcImg);

		private:
			template <typename ImageType>
			bool transferToTexture(typename ImageType::Pointer img);

		private:
			void OnTextureResizing(GlTexture* tex);
			void OnTextureResized(GlTexture* tex);

		private:
			GlTexture* m_tex;
			SigConnectionPtr m_resizingEventConn;
			SigConnectionPtr m_resizedEventConn;
			cudaGraphicsResource* m_cudaResource;
		};
	}
}
