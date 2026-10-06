#pragma once
#include <queue>

namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `FpsCounter` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class RIGELVIZ_API FpsCounter
		{
		public:
			/// @brief `FpsCounter` 객체를 생성합니다.
			FpsCounter();
			/// @brief `FpsCounter` 객체를 생성합니다.
			/// @param targetFps `targetFps` 인자를 전달합니다.
			FpsCounter(double targetFps);

		public:
			/// @brief `newFrame` 작업을 수행합니다.
			void newFrame();
			/// @brief `update` 표시 상태를 갱신합니다.
			void update();
			/// @brief `getFps` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			double getFps() const;
			/// @brief `getNumFrames` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint64 getNumFrames() const;
			/// @brief `getLastFrameNanos` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			uint64 getLastFrameNanos() const;
			/// @brief `getLastFrameSecs` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			double getLastFrameSecs() const;
			/// @brief `setAccumulationTime` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setAccumulationTime(double val);
			/// @brief `getAccumulationTime` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			double getAccumulationTime() const;

		private:
			void update(double now);
			uint64 nFrameCount;
			uint64 secsThen, nanosThen;
			double fps;
			double accumulationTime;
			uint64 lastFrameTime;
			std::queue<double> timestamps;
		};
	}
}
