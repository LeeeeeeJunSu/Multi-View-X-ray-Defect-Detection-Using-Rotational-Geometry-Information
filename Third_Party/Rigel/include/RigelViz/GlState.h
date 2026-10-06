#pragma once
#include "glbase.h"
#include <cstdarg>


namespace rg
{
	namespace gl
	{

		/// @ingroup VizClass
		/// @brief `GlState` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlState
		{
		public:
			/// @ingroup VizClass
			/// @brief `GlStateVariable` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
			/// @details
			/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
			class GlStateVariable
			{
			public:
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param value `value` 설정하거나 사용할 값을 전달합니다.
				GlStateVariable(bool value);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param i1 `i1` 인자를 전달합니다.
				GlStateVariable(int32_t i1);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param i1 `i1` 인자를 전달합니다.
				/// @param i2 `i2` 인자를 전달합니다.
				GlStateVariable(int32_t i1, int32_t i2);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param i1 `i1` 인자를 전달합니다.
				/// @param i2 `i2` 인자를 전달합니다.
				/// @param i3 `i3` 인자를 전달합니다.
				GlStateVariable(int32_t i1, int32_t i2, int32_t i3);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param i1 `i1` 인자를 전달합니다.
				/// @param i2 `i2` 인자를 전달합니다.
				/// @param i3 `i3` 인자를 전달합니다.
				/// @param i4 `i4` 인자를 전달합니다.
				GlStateVariable(int32_t i1, int32_t i2, int32_t i3, int32_t i4);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param f1 `f1` 인자를 전달합니다.
				GlStateVariable(float f1);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param f1 `f1` 인자를 전달합니다.
				/// @param f2 `f2` 인자를 전달합니다.
				GlStateVariable(float f1, float f2);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param f1 `f1` 인자를 전달합니다.
				/// @param f2 `f2` 인자를 전달합니다.
				/// @param f3 `f3` 인자를 전달합니다.
				GlStateVariable(float f1, float f2, float f3);
				/// @brief `GlStateVariable` 객체를 생성합니다.
				/// @param f1 `f1` 인자를 전달합니다.
				/// @param f2 `f2` 인자를 전달합니다.
				/// @param f3 `f3` 인자를 전달합니다.
				/// @param f4 `f4` 인자를 전달합니다.
				GlStateVariable(float f1, float f2, float f3, float f4);

				/// @brief `operator==` 연산자 동작을 수행합니다.
				/// @param other `other` 인자를 전달합니다.
				/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
				bool operator==(const GlStateVariable& other) const;
				/// @brief `operator!=` 연산자 동작을 수행합니다.
				/// @param other `other` 인자를 전달합니다.
				/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
				bool operator!=(const GlStateVariable& other) const;

				/// @ingroup VizEnum
				/// @brief `DataType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
				enum DataType { BOOL, INT, FLOAT };

				/// @brief `type` 값을 저장합니다.
				DataType type;

				union {
					bool valb;
					int32_t vali[4];
					float valf[4];
				};

				/// @brief `size` 값을 저장합니다.
				uint32_t size;
			};


			/// @brief `get` 값을 반환합니다.
			/// @param variable `variable` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			template <typename T>
			T get(GLenum variable) const;


			/// @brief `restore` 작업을 수행합니다.
			void restore();


			/// @brief `queryAll` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			static GlState queryAll();


			/// @brief `difference` 작업을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			void difference(const GlState& other) const;


			/// @brief `operator==` 연산자 동작을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator==(const GlState& other) const;


			/// @brief `operator!=` 연산자 동작을 수행합니다.
			/// @param other `other` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool operator!=(const GlState& other) const;


			friend std::ostream& operator<<(std::ostream& stream, const GlState& state);

		protected:
			GlState();

			std::string stringify_name(GLenum value) const;
			std::string stringify_value(const std::pair<GLenum, GlState::GlStateVariable>& entry) const;

			template <typename T>
			void initGlParameter(GLenum name, uint32_t num_values);

			std::map<GLenum, GlStateVariable> state_;
		};

		template <typename T>
		T GlState::get(GLenum variable) const {
			if (state_.find(variable) == state_.end()) throw std::runtime_error("No such variable found in GlState.");
			auto it = state_.find(variable);

			if (it->second.type == GlStateVariable::INT) {
				return T(it->second.vali[0]);
			}
			else if (it->second.type == GlStateVariable::FLOAT) {
				return T(it->second.valf[0]);
			}
			else if (it->second.type == GlStateVariable::BOOL) {
				return T(it->second.valb);
			}

			throw std::runtime_error("Unkown state variable type.");
		}
	}
}
