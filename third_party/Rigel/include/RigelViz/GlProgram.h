#pragma once
#include "GlObject.h"
#include "GlShader.h"
#include "GlUniform.h"
#include "GlTransformFeedback.h"





namespace rg
{
	namespace gl
	{



		rgPointerDeclaration(GlProgram);

		/// @ingroup VizClass
		/// @brief `GlProgram` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlProgram : public GlObject
		{
		public:
			rgNewMacro(GlProgram);
			rgClassNameMacro(GlProgram);

		public:
			/// @brief `GlProgram` 객체를 생성합니다.
			GlProgram();

			/// @brief `GlProgram` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlProgram() {}

		public:

			/// @brief `attach` 작업을 수행합니다.
			/// @param shader `shader` 인자를 전달합니다.
			void attach(const GlShader& shader);

			/// @brief `attach` 작업을 수행합니다.
			/// @param feedback `feedback` 인자를 전달합니다.
			void attach(const GlTransformFeedback& feedback);

			/// @brief `load` 작업을 수행합니다.
			/// @param vert `vert` 인자를 전달합니다.
			/// @param frag `frag` 인자를 전달합니다.
			/// @param geom `geom` 인자를 전달합니다.
			void load(const std::string& vert, const std::string& frag, const std::string& geom = "");

			/// @brief `loadFromSource` 작업을 수행합니다.
			/// @param vert `vert` 인자를 전달합니다.
			/// @param frag `frag` 인자를 전달합니다.
			/// @param geom `geom` 인자를 전달합니다.
			void loadFromSource(const std::string& vert, const std::string& frag, const std::string& geom = "");


		public:
			/// @brief `link` 작업을 수행합니다.
			void link();

			/// @brief `bind` 리소스를 현재 렌더링 상태에 바인딩합니다.
			void bind() override;

			/// @brief `release` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void release() override;

			/// @brief `setUniform` 값을 설정합니다.
			/// @param uniform `uniform` 인자를 전달합니다.
			void setUniform(const GlAbstractUniform& uniform);

		public:
			/// @brief `setAttribute1s` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			void setAttribute1s(int location, short v1) const;
			/// @brief `setAttribute2s` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			void setAttribute2s(int location, short v1, short v2) const;
			/// @brief `setAttribute3s` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			void setAttribute3s(int location, short v1, short v2, short v3) const;
			/// @brief `setAttribute4s` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			void setAttribute4s(int location, short v1, short v2, short v3, short v4) const;

			/// @brief `setAttribute1f` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			void setAttribute1f(int location, float v1) const;
			/// @brief `setAttribute2f` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			void setAttribute2f(int location, float v1, float v2) const;
			/// @brief `setAttribute3f` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			void setAttribute3f(int location, float v1, float v2, float v3) const;
			/// @brief `setAttribute4f` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			void setAttribute4f(int location, float v1, float v2, float v3, float v4) const;

			/// @brief `setAttribute1d` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			void setAttribute1d(int location, double v1) const;
			/// @brief `setAttribute2d` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			void setAttribute2d(int location, double v1, double v2) const;
			/// @brief `setAttribute3d` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			void setAttribute3d(int location, double v1, double v2, double v3) const;
			/// @brief `setAttribute4d` 값을 설정합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			void setAttribute4d(int location, double v1, double v2, double v3, double v4) const;

			/// @brief `setAttribute1fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param stride `stride` 인자를 전달합니다.
			void setAttribute1fv(const std::string & name, const float* v, int stride = sizeof(float)) const;
			/// @brief `setAttribute2fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param stride `stride` 인자를 전달합니다.
			void setAttribute2fv(const std::string & name, const float* v, int stride = sizeof(float) * 2) const;
			/// @brief `setAttribute3fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param stride `stride` 인자를 전달합니다.
			void setAttribute3fv(const std::string & name, const float* v, int stride = sizeof(float) * 3) const;
			/// @brief `setAttribute4fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param stride `stride` 인자를 전달합니다.
			void setAttribute4fv(const std::string & name, const float* v, int stride = sizeof(float) * 4) const;


			/// @brief `bindAttribute` 리소스를 현재 렌더링 상태에 바인딩합니다.
			/// @param location `location` 인자를 전달합니다.
			/// @param name `name` 인자를 전달합니다.
			void bindAttribute(uint location, const std::string & name) const;

			/// @brief `printActiveAttributes` 작업을 수행합니다.
			void printActiveAttributes() const;

			/// @brief `getAttributeLocation` 값을 반환합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getAttributeLocation(const std::string & name) const;



		public:


			/// @brief `setUniform1i` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1i(const std::string & name, int v1) const;
			/// @brief `setUniform2i` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2i(const std::string & name, int v1, int v2) const;
			/// @brief `setUniform3i` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3i(const std::string & name, int v1, int v2, int v3) const;
			/// @brief `setUniform4i` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4i(const std::string & name, int v1, int v2, int v3, int v4) const;

			/// @brief `setUniform1f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1f(const std::string & name, float v1) const;
			/// @brief `setUniform2f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2f(const std::string & name, float v1, float v2) const;
			/// @brief `setUniform3f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3f(const std::string & name, float v1, float v2, float v3) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(const std::string & name, float v1, float v2, float v3, float v4) const;

			/// @brief `setUniform2f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2f(const std::string & name, const RgVec2f & v) const;
			/// @brief `setUniform3f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3f(const std::string & name, const RgVec3f & v) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(const std::string & name, const RgVec4f & v) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(const std::string & name, const rg::rgba & v) const;

			/// @brief `setUniform1iv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1iv(const std::string & name, const int* v, int count = 1) const;
			/// @brief `setUniform2iv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2iv(const std::string & name, const int* v, int count = 1) const;
			/// @brief `setUniform3iv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3iv(const std::string & name, const int* v, int count = 1) const;
			/// @brief `setUniform4iv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4iv(const std::string & name, const int* v, int count = 1) const;

			/// @brief `setUniform1fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1fv(const std::string & name, const float* v, int count = 1) const;
			/// @brief `setUniform2fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2fv(const std::string & name, const float* v, int count = 1) const;
			/// @brief `setUniform3fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3fv(const std::string & name, const float* v, int count = 1) const;
			/// @brief `setUniform4fv` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4fv(const std::string & name, const float* v, int count = 1) const;

			/// @brief `setUniformMatrix2f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix2f(const std::string & name, const RgMatrix2x2f & m, int count = 1) const;
			/// @brief `setUniformMatrix3f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix3f(const std::string & name, const RgMatrix3x3f & m, int count = 1) const;
			/// @brief `setUniformMatrix4f` 값을 설정합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix4f(const std::string & name, const RgMatrix4x4f & m, int count = 1) const;

			/// @brief `setUniform1i` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1i(int loc, int v1) const;
			/// @brief `setUniform2i` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2i(int loc, int v1, int v2) const;
			/// @brief `setUniform3i` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3i(int loc, int v1, int v2, int v3) const;
			/// @brief `setUniform4i` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4i(int loc, int v1, int v2, int v3, int v4) const;

			/// @brief `setUniform1f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1f(int loc, float v1) const;
			/// @brief `setUniform2f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2f(int loc, float v1, float v2) const;
			/// @brief `setUniform3f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3f(int loc, float v1, float v2, float v3) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v1 `v1` 인자를 전달합니다.
			/// @param v2 `v2` 인자를 전달합니다.
			/// @param v3 `v3` 인자를 전달합니다.
			/// @param v4 `v4` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(int loc, float v1, float v2, float v3, float v4) const;

			/// @brief `setUniform2f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2f(int loc, const RgVec2f & v) const;
			/// @brief `setUniform3f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3f(int loc, const RgVec3f & v) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(int loc, const RgVec4f & v) const;
			/// @brief `setUniform4f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4f(int loc, const rg::rgba & v) const;

			/// @brief `setUniform1iv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1iv(int loc, const int* v, int count = 1) const;
			/// @brief `setUniform2iv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2iv(int loc, const int* v, int count = 1) const;
			/// @brief `setUniform3iv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3iv(int loc, const int* v, int count = 1) const;
			/// @brief `setUniform4iv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4iv(int loc, const int* v, int count = 1) const;

			/// @brief `setUniform1fv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform1fv(int loc, const float* v, int count = 1) const;
			/// @brief `setUniform2fv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform2fv(int loc, const float* v, int count = 1) const;
			/// @brief `setUniform3fv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform3fv(int loc, const float* v, int count = 1) const;
			/// @brief `setUniform4fv` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param v `v` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniform4fv(int loc, const float* v, int count = 1) const;

			/// @brief `setUniformMatrix2f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix2f(int loc, const RgMatrix2x2f & m, int count = 1) const;
			/// @brief `setUniformMatrix3f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix3f(int loc, const RgMatrix3x3f & m, int count = 1) const;
			/// @brief `setUniformMatrix4f` 값을 설정합니다.
			/// @param loc `loc` 인자를 전달합니다.
			/// @param m `m` 인자를 전달합니다.
			/// @param count `count` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool setUniformMatrix4f(int loc, const RgMatrix4x4f & m, int count = 1) const;

			/// @brief `printActiveUniforms` 작업을 수행합니다.
			void printActiveUniforms() const;

			/// @brief `getUniformLocation` 값을 반환합니다.
			/// @param name `name` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getUniformLocation(const std::string & name) const;


		protected:
			GLuint bindTransparently();
			void releaseTransparently(GLuint oldProgram);

		protected:
			bool linked_{ false };

			std::map<ShaderType, GlShader> shaders_;
			std::vector<GlTransformFeedback> feedbacks_;

			mutable std::unordered_map<std::string, int> attributesBindingsCache;
			mutable std::unordered_map<std::string, int> uniformsCache;
		};
	}
}
