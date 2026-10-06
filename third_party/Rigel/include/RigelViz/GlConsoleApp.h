#pragma once
#include "RigelCore/RgTime.h"



namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `GlConsoleApp` 클래스는 OpenGL 리소스와 렌더링 상태를 C++ 객체로 관리하는 클래스입니다.
		/// @details
		/// 생성, 바인딩, 해제, 식별자 조회를 한 곳에 모아 GPU 리소스의 수명 주기와 RigelViz 렌더링 파이프라인의 상태 전환을 명확하게 유지합니다.
		class RIGELVIZ_API GlConsoleApp
		{
		public:
			/// @brief `GlConsoleApp` 객체를 생성합니다.
			/// @param width `width` 크기 또는 길이 값을 전달합니다.
			/// @param height `height` 크기 또는 길이 값을 전달합니다.
			/// @param title `title` 인자를 전달합니다.
			GlConsoleApp(int width, int height, const char* title);

			/// @brief `GlConsoleApp` 객체가 보유한 리소스를 정리합니다.
			virtual ~GlConsoleApp();

		public:
			/// @brief `setBackColor` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setBackColor(const rgba& val);

			/// @brief `setBackColor` 값을 설정합니다.
			/// @param r `r` 인자를 전달합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param b `b` 인자를 전달합니다.
			/// @param a `a` 인자를 전달합니다.
			void setBackColor(float r, float g, float b, float a);

			/// @brief `getViewportX` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getViewportX() const;

			/// @brief `getViewportY` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint getViewportY() const;

			/// @brief `getViewportSize` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgSize2u getViewportSize() const;

			/// @brief `run` 작업을 수행합니다.
			void run();

			/// @brief `postRedisplay` 작업을 수행합니다.
			void postRedisplay();

		public:
			/// @brief `makeCurrentContext` 작업을 수행합니다.
			void makeCurrentContext();

			/// @brief `releaseContext` 리소스의 바인딩 또는 보유 상태를 해제합니다.
			void releaseContext();

		protected:
			void drawString(const char *str, int x, int y, float color[4], void *font);

			void printFps(const char* str);

		protected:
			virtual bool startup();

			virtual void shutdown();

			virtual void onIdle();

			virtual void onRender(double currentTime);

			virtual void onResize(int w, int h);

			virtual void onKey(int key, int x, int y);

			virtual void onLButtonDown(int x, int y);

			virtual void onLButtonUp(int x, int y);

			virtual void onMButtonDown(int x, int y);

			virtual void onMButtonUp(int x, int y);

			virtual void onRButtonDown(int x, int y);

			virtual void onRButtonUp(int x, int y);

			virtual void onMouseMove(int x, int y);

			virtual void onPassiveMotion(int x, int y);

			virtual void onMouseWheel(int wheel, int direction, int x, int y);


		protected:
			static void __stdcall onIdle_callback();

			static void __stdcall onResize_callback(int w, int h);

			static void __stdcall onKey_callback(unsigned char key, int x, int y);

			static void __stdcall onMouseButton_callback(int button, int state, int x, int y);

			static void __stdcall onMouseMove_callback(int x, int y);

			static void __stdcall onRender_callback();

			static void __stdcall onPassiveMotion_callback(int x, int y);

			static void __stdcall onMouseWheel_callback(int wheel, int direction, int x, int y);


		protected:
			struct APPINFO
			{
				char title[128];
				int windowWidth;
				int windowHeight;
				int majorVersion;
				int minorVersion;
				int samples;
				union
				{
					struct
					{
						unsigned int    fullscreen : 1;
						unsigned int    vsync : 1;
						unsigned int    cursor : 1;
						unsigned int    stereo : 1;
						unsigned int    debug : 1;
					};
					unsigned int        all;
				} flags;
			};
			APPINFO     info;
			float m_backColor[4];
			static  GlConsoleApp *app;
			static	rg::Time m_initTime;
		};
	}
}
