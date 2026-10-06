#pragma once
#include "GlBuffer.h"
#include "GlObject.h"


namespace rg
{
	namespace gl
	{
		/// @ingroup VizEnum
		/// @brief `AttributeType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class AttributeType
		{
			BYTE = GL_BYTE, ///< BYTE 옵션을 의미합니다.
			UNSIGNED_BYTE = GL_UNSIGNED_BYTE, ///< UNSIGNED_BYTE 옵션을 의미합니다.
			SHORT = GL_SHORT, ///< SHORT 옵션을 의미합니다.
			UNSIGNED_SHORT = GL_UNSIGNED_SHORT, ///< UNSIGNED_SHORT 옵션을 의미합니다.
			INT = GL_INT, ///< INT 옵션을 의미합니다.
			UNSIGNED_INT = GL_UNSIGNED_INT, ///< UNSIGNED_INT 옵션을 의미합니다.
			HALF_FLOAT = GL_HALF_FLOAT, ///< HALF_FLOAT 옵션을 의미합니다.
			FLOAT = GL_FLOAT, ///< FLOAT 옵션을 의미합니다.
			DOUBLE = GL_DOUBLE, ///< DOUBLE 옵션을 의미합니다.
			FIXED = GL_FIXED, ///< FIXED 옵션을 의미합니다.
			INT_2_10_10_10_REV = GL_INT_2_10_10_10_REV, ///< INT_2_10_10_10_REV 옵션을 의미합니다.
			UNSIGNED_INT_2_10_10_10_REV = GL_UNSIGNED_INT_2_10_10_10_REV, ///< UNSIGNED_INT_2_10_10_10_REV 옵션을 의미합니다.
			UNSIGNED_INT_10F_11F_11F_REV = GL_UNSIGNED_INT_10F_11F_11F_REV ///< UNSIGNED_INT_10F_11F_11F_REV 옵션을 의미합니다.
		};




		/// @ingroup VizClass
		/// @brief `GlVertexArray` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlVertexArray : public GlObject
		{
		public:
			/// @brief `GlVertexArray` 객체를 생성합니다.
			GlVertexArray();
			/// @brief `GlVertexArray` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlVertexArray();


		public:

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;


			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;



			/// @brief `setVertexAttribute` 값을 설정합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @param buffer `buffer` 인자를 전달합니다.
			/// @param size `size` 크기 또는 길이 값을 전달합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param normalized `normalized` 인자를 전달합니다.
			/// @param stride `stride` 인자를 전달합니다.
			/// @param offset `offset` 인자를 전달합니다.
			template <typename T>
			void setVertexAttribute(uint32_t idx, GlBuffer<T>& buffer, int32_t size, AttributeType type, bool normalized = false,
				uint32_t stride = 0, size_t offset = 0);

			/// @brief `setVertexAttributeDivisor` 값을 설정합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @param divisor `divisor` 인자를 전달합니다.
			void setVertexAttributeDivisor(uint32_t idx, int divisor);


			/// @brief `enableVertexAttribute` 작업을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			void enableVertexAttribute(uint32_t idx);

			/// @brief `disableVertexAttribute` 작업을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			void disableVertexAttribute(uint32_t idx);

		protected:

			GLuint bindTransparently();


			void releaseTransparently(GLuint old_vao);


			struct VertexAttributeState {
			public:
				GlObject* buffer{ 0 };
				bool initialized{ false };
				bool enabled{ false };
			};

			std::map<uint32_t, std::shared_ptr<GLuint> > vertexBuffers_;
		};





		template <typename T>
		void GlVertexArray::setVertexAttribute(uint32_t idx, GlBuffer<T>& buffer, int32_t numComponents, AttributeType type,
			bool normalized, uint32_t stride_in_bytes, size_t offset)
		{
			vertexBuffers_[idx] = buffer.ptr_;


			GLuint oldvao = bindTransparently();

			buffer.bind();

			if (type == AttributeType::INT || type == AttributeType::UNSIGNED_INT) {
				glVertexAttribIPointer(static_cast<GLuint>(idx), static_cast<GLint>(numComponents), static_cast<GLenum>(type),
					static_cast<GLuint>(stride_in_bytes), (GLvoid*)offset);
			}
			else {
				glVertexAttribPointer(static_cast<GLuint>(idx), static_cast<GLint>(numComponents), static_cast<GLenum>(type),
					static_cast<GLboolean>(normalized), static_cast<GLuint>(stride_in_bytes), (GLvoid*)offset);
			}

			glEnableVertexAttribArray(static_cast<GLuint>(idx));

			releaseTransparently(oldvao);

			buffer.release();
			CheckGlError();
		}
	}

}
