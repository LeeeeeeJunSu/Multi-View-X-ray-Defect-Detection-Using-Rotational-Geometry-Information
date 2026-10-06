#pragma once
#include "GlObject.h"
#include "GlTexture.h"



namespace rg
{
	namespace gl
	{

		/// @ingroup VizClass
		/// @brief `GlSampler` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlSampler : public GlObject {
		public:
			/// @brief `GlSampler` 객체를 생성합니다.
			GlSampler();


			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			/// @param textureUnitId `textureUnitId` 인자를 전달합니다.
			void bind(uint32_t textureUnitId);


			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			/// @param textureUnitId `textureUnitId` 인자를 전달합니다.
			void release(uint32_t textureUnitId);


			/// @brief `setMinifyingOperation` 값을 설정합니다.
			/// @param minifyingOperation `minifyingOperation` 인자를 전달합니다.
			void setMinifyingOperation(TexMinOp minifyingOperation);

			/// @brief `setMagnifyingOperation` 값을 설정합니다.
			/// @param magnifyingOperation `magnifyingOperation` 인자를 전달합니다.
			void setMagnifyingOperation(TexMagOp magnifyingOperation);


			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s);

			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			/// @param wrap_t `wrap_t` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s, TexWrapOp wrap_t);

			/// @brief `setWrapOperation` 값을 설정합니다.
			/// @param wrap_s `wrap_s` 인자를 전달합니다.
			/// @param wrap_t `wrap_t` 인자를 전달합니다.
			/// @param wrap_r `wrap_r` 인자를 전달합니다.
			void setWrapOperation(TexWrapOp wrap_s, TexWrapOp wrap_t, TexWrapOp wrap_r);

		protected:
			void bind() override;
			void release() override;

			uint32_t boundUnit_{ 0 };
		};
	}
}
