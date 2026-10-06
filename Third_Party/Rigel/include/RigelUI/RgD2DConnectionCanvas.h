#pragma once

/**
 * @file RgD2DConnectionCanvas.h
 * @brief 노드 사이 연결선을 그리고 연결선 입력 이벤트를 제공하는 캔버스 컨트롤을 정의한다.
 */

#include "RigelUI/RgD2DControl.h"

#include <memory>
#include <vector>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DConnectionCanvas);

		/**
		 * @brief 연결 캔버스에 표시할 단일 연결선 정보이다.
		 */
		struct RIGELUI_API D2DConnectionEdge
		{
			/// 호출자가 연결선을 식별하기 위해 사용하는 인덱스이다.
			size_t UserIndex = 0;
			/// 시작점 x 좌표이다.
			float SourceX = 0.0f;
			/// 시작점 y 좌표이다.
			float SourceY = 0.0f;
			/// 연결선 라우팅에 사용할 중간 x 좌표이다.
			float RouteX = 0.0f;
			/// 끝점 x 좌표이다.
			float TargetX = 0.0f;
			/// 끝점 y 좌표이다.
			float TargetY = 0.0f;
			/// 활성 연결선으로 강조할지 여부이다.
			bool Active = false;
		};

		/**
		 * @brief 노드형 UI에서 항목 사이 연결선을 표시하고 입력을 처리하는 컨트롤이다.
		 *
		 * D2DConnectionCanvas는 source/target 좌표와 route 좌표를 가진 연결선 목록을 받아
		 * Direct2D로 연결 곡선을 그린다. 마우스 좌표와 연결선 사이의 거리를 이용해 hover,
		 * pressed, released, activated 이벤트를 발생시키며, edge별 사용자 인덱스를 통해
		 * 상위 뷰 모델과 매칭할 수 있다. 도구 그래프, 파이프라인 연결 편집기, 노드 링크 UI에서
		 * 연결선 전용 시각 레이어로 사용된다.
		 */
		class RIGELUI_API D2DConnectionCanvas : public D2DControl
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DConnectionCanvas;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DConnectionCanvasPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DConnectionCanvas);

			~D2DConnectionCanvas();

			/**
			 * @brief 모든 연결선을 제거한다.
			 */
			void clearEdges();
			/**
			 * @brief 표시할 연결선 목록을 설정한다.
			 * @param edges 새 연결선 목록이다.
			 */
			void setEdges(const std::vector<D2DConnectionEdge>& edges);
			/**
			 * @brief 연결선 수를 반환한다.
			 * @return 현재 연결선 수이다.
			 */
			size_t numberOfEdges() const;
			/**
			 * @brief 지정한 연결선 정보를 반환한다.
			 * @param index 조회할 연결선 인덱스이다.
			 * @return 연결선 정보 참조이다.
			 */
			const D2DConnectionEdge& getEdge(size_t index) const;

			/**
			 * @brief 좌표 근처의 연결선을 찾는다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @param edgeIndex 찾은 연결선 인덱스를 받는다.
			 * @return 연결선이 발견되면 true이다.
			 */
			bool hitTestEdge(float x, float y, size_t& edgeIndex) const;
			/**
			 * @brief hover 상태의 연결선 인덱스를 설정한다.
			 * @param edgeIndex hover로 설정할 연결선 인덱스이다.
			 * @return hover 상태가 변경되면 true이다.
			 */
			bool setHoveredEdgeIndex(size_t edgeIndex);
			/**
			 * @brief hover 상태의 연결선 인덱스를 반환한다.
			 * @return hover 연결선 인덱스이다.
			 */
			size_t getHoveredEdgeIndex() const;
			/**
			 * @brief hover 연결선 상태를 해제한다.
			 */
			void clearHoveredEdge();

			/**
			 * @brief 연결선 히트 테스트 허용 거리를 설정한다.
			 * @param tolerance 허용 거리이다.
			 */
			void setHitTolerance(float tolerance);
			/**
			 * @brief 연결선 히트 테스트 허용 거리를 반환한다.
			 * @return 허용 거리이다.
			 */
			float getHitTolerance() const;
			/**
			 * @brief 일반 연결선 굵기를 설정한다.
			 * @param strokeWidth 선 굵기이다.
			 */
			void setStrokeWidth(float strokeWidth);
			/**
			 * @brief 일반 연결선 굵기를 반환한다.
			 * @return 선 굵기이다.
			 */
			float getStrokeWidth() const;
			/**
			 * @brief 활성 연결선 굵기를 설정한다.
			 * @param strokeWidth 선 굵기이다.
			 */
			void setActiveStrokeWidth(float strokeWidth);
			/**
			 * @brief 활성 연결선 굵기를 반환한다.
			 * @return 선 굵기이다.
			 */
			float getActiveStrokeWidth() const;

			/**
			 * @brief 좌표 위치에서 사용할 커서를 반환한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 표시할 커서 종류이다.
			 */
			D2DControlCursor getCursor(float x, float y) const override;
			/**
			 * @brief 마우스 누름 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDown(float x, float y) override;
			/**
			 * @brief 마우스 이동 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseMove(float x, float y) override;
			/**
			 * @brief 마우스 놓음 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseUp(float x, float y) override;
			/**
			 * @brief 마우스 더블 클릭 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDoubleClick(float x, float y) override;
			/**
			 * @brief 연결선을 그린다.
			 * @param context 렌더링 컨텍스트이다.
			 */
			void draw(const D2DRenderContext& context) const override;

			/// hover 연결선이 변경될 때 발생한다. 인자는 연결선 사용자 인덱스이다.
			RgFastSignal<void(size_t)> HoveredEdgeChangedEvent;
			/// 연결선 위에서 마우스 누름이 발생할 때 발생한다. 인자는 사용자 인덱스와 좌표이다.
			RgFastSignal<void(size_t, float, float)> EdgePointerPressedEvent;
			/// 연결선 위에서 마우스 놓음이 발생할 때 발생한다. 인자는 사용자 인덱스와 좌표이다.
			RgFastSignal<void(size_t, float, float)> EdgePointerReleasedEvent;
			/// 연결선이 활성화될 때 발생한다. 인자는 사용자 인덱스와 좌표이다.
			RgFastSignal<void(size_t, float, float)> EdgeActivatedEvent;

		protected:
			D2DConnectionCanvas();

		private:
			void drawEdge(const D2DRenderContext& context, const D2DConnectionEdge& edge, bool active) const;

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
