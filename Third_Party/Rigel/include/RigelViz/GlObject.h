#pragma once


namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlObject` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlObject
		{
		public:
			rgClassNameMacro(GlObject);

		public:
			/// @brief `GlObject` 객체를 생성합니다.
			GlObject();

			/// @brief `GlObject` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlObject();

		public:
			/// @brief `id` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual GLuint id() const;

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			virtual void bind() = 0;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			virtual void release() = 0;

		protected:
			GLuint id_{ 0 };

			std::shared_ptr<GLuint> ptr_;
		};
	}
}
