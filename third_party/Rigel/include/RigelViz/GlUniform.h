#pragma once
#include "glbase.h"


namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlProgram` 클래스의 전방 선언입니다.
		class GlProgram;


		/// @ingroup VizClass
		/// @brief `GlAbstractUniform` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlAbstractUniform
		{
		public:
			friend class GlProgram;

			/// @brief `GlAbstractUniform` 객체를 생성합니다.
			/// @param name `name` 인자를 전달합니다.
			GlAbstractUniform(const std::string& name) : name_(name) {}

			/// @brief `GlAbstractUniform` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlAbstractUniform() {}


			/// @brief `name` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const std::string& name() const { return name_; }

		protected:

			virtual void bind(GLuint program_id) const = 0;

			std::string name_;
		};







		/// @ingroup VizClass
		/// @brief `GlUniform` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		template <class T>
		class RIGELVIZ_API GlUniform : public GlAbstractUniform {
		public:
			friend class GlProgram;

			/// @brief `GlUniform` 객체를 생성합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param data `data` 인자를 전달합니다.
			GlUniform(const std::string& name, const T& data)
				: GlAbstractUniform(name), data_(data) {
			}

			/// @brief `operator=` 연산자 동작을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			GlUniform<T>& operator=(const T& rhs) {
				data_ = rhs;
				return *this;
			}

			/// @brief `operatorT` 연산자 동작을 수행합니다.
			operator T() { return data_; }
			/// @brief `operatorT` 연산자 동작을 수행합니다.
			operator T() const { return data_; }
			/// @brief `value` 작업을 수행합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const T& value() const { return data_; }

		protected:

			void bind(GLuint program_id) const override;

			T data_;
		};
	}
}
