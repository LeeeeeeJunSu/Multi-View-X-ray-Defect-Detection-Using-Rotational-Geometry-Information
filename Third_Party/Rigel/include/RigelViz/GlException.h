#pragma once


namespace rg
{
	namespace gl
	{

		/// @ingroup VizClass
		/// @brief `GlShaderError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlShaderError : public RuntimeError {
		public:
			/// @brief `GlShaderError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlShaderError(const String& msg);
		};


		/// @ingroup VizClass
		/// @brief `GlProgramError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlProgramError : public RuntimeError {
		public:
			/// @brief `GlProgramError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlProgramError(const String& msg);
		};


		/// @ingroup VizClass
		/// @brief `GlOffscreenContextError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlOffscreenContextError : public RuntimeError {
		public:
			/// @brief `GlOffscreenContextError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlOffscreenContextError(const String& msg);
		};


		/// @ingroup VizClass
		/// @brief `GlVertexArrayError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlVertexArrayError : public RuntimeError {
		public:
			/// @brief `GlVertexArrayError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlVertexArrayError(const String& msg);
		};


		/// @ingroup VizClass
		/// @brief `GlTextureError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlTextureError : public RuntimeError {
		public:
			/// @brief `GlTextureError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlTextureError(const String& msg);
		};

		/// @ingroup VizClass
		/// @brief `GlFramebufferError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlFramebufferError : public RuntimeError {
		public:
			/// @brief `GlFramebufferError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlFramebufferError(const String& msg);
		};

		/// @ingroup VizClass
		/// @brief `GlTransformFeedbackError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlTransformFeedbackError : public RuntimeError {
		public:
			/// @brief `GlTransformFeedbackError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlTransformFeedbackError(const String& msg);
		};

		/// @ingroup VizClass
		/// @brief `GlQueryError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlQueryError : public RuntimeError {
		public:
			/// @brief `GlQueryError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlQueryError(const String& msg);
		};

		/// @ingroup VizClass
		/// @brief `GlTextureRectangleError` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlTextureRectangleError : public RuntimeError {
		public:
			/// @brief `GlTextureRectangleError` 객체를 생성합니다.
			/// @param msg `msg` 인자를 전달합니다.
			GlTextureRectangleError(const String& msg);
		};
	}
}
