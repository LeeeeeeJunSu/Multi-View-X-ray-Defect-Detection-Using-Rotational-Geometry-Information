#pragma once

/**
 * @file RgD2DAdornerLayer.h
 * @brief 기존 컨트롤 위에 임시 시각 요소와 히트 테스트 영역을 덧그리는 레이어를 정의한다.
 */

#include "RigelUI/RgD2DControl.h"

#include <functional>
#include <memory>

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DAdornerLayer);

		/**
		 * @brief 컨트롤 트리 위에 보조 그래픽과 입력 영역을 덧씌우는 오버레이 컨트롤이다.
		 *
		 * D2DAdornerLayer는 선택 박스, 드래그 미리보기, 연결선 하이라이트처럼 실제 레이아웃을
		 * 변경하지 않고 화면 위에 표시해야 하는 임시 요소를 담당한다. 단일 draw callback과
		 * 여러 Item을 함께 관리할 수 있으며, 각 Item은 독립적인 그리기 콜백과 선택적 히트 테스트
		 * 콜백을 가진다. 일반 컨트롤 입력보다 위에서 마우스/키보드 입력을 가로챌 수 있는
		 * 시각적 보조 레이어로 사용된다.
		 */
		class RIGELUI_API D2DAdornerLayer : public D2DControl
		{
		public:
			/// 이 클래스 타입이다.
			using Self = D2DAdornerLayer;
			/// 이 클래스의 공유 포인터 타입이다.
			using Pointer = D2DAdornerLayerPtr;
			/// 레이어 그리기 콜백 타입이다.
			using DrawCallback = std::function<void(const D2DRenderContext&, const D2D1_RECT_F&)>;
			/// 레이어 히트 테스트 콜백 타입이다.
			using HitTestCallback = std::function<bool(float, float)>;

			/**
			 * @brief 레이어에 등록되는 단일 오버레이 항목이다.
			 */
			struct Item
			{
				/// 항목 식별자이다.
				size_t Id = 0;
				/// 항목을 그리는 콜백이다.
				DrawCallback Draw;
				/// 항목 입력 영역을 판정하는 콜백이다.
				HitTestCallback HitTest;
			};

			rgNewMacro(Self);
			rgClassNameMacro(D2DAdornerLayer);

			~D2DAdornerLayer();

			/**
			 * @brief 전체 레이어 그리기 콜백을 설정한다.
			 * @param callback 컨트롤 bounds를 기준으로 호출할 그리기 콜백이다.
			 */
			void setDrawCallback(DrawCallback callback);
			/**
			 * @brief 전체 레이어 그리기 콜백을 반환한다.
			 * @return 현재 그리기 콜백이다.
			 */
			DrawCallback getDrawCallback() const;
			/**
			 * @brief 등록된 모든 오버레이 항목을 제거한다.
			 */
			void clearItems();
			/**
			 * @brief 지정한 식별자의 오버레이 항목을 추가하거나 갱신한다.
			 * @param id 항목 식별자이다.
			 * @param drawCallback 항목을 그리는 콜백이다.
			 * @param hitTestCallback 항목 입력 영역을 판정하는 콜백이다.
			 */
			void setItem(size_t id, DrawCallback drawCallback, HitTestCallback hitTestCallback = HitTestCallback());
			/**
			 * @brief 지정한 식별자의 오버레이 항목을 제거한다.
			 * @param id 제거할 항목 식별자이다.
			 * @return 항목을 찾아 제거했으면 true이다.
			 */
			bool removeItem(size_t id);
			/**
			 * @brief 등록된 오버레이 항목 수를 반환한다.
			 * @return 항목 수이다.
			 */
			size_t numberOfItems() const;

			/**
			 * @brief 등록된 콜백과 항목을 그린다.
			 * @param context 렌더링 컨텍스트이다.
			 */
			void draw(const D2DRenderContext& context) const override;
			/**
			 * @brief 마우스 누름 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDown(float x, float y) override;
			/**
			 * @brief 마우스 더블 클릭 입력을 처리한다.
			 * @param x 컨트롤 좌표계의 x 좌표이다.
			 * @param y 컨트롤 좌표계의 y 좌표이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseDoubleClick(float x, float y) override;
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
			 * @brief 마우스 휠 입력을 처리한다.
			 * @param wheelDelta 휠 이동량이다.
			 * @param horizontal true이면 가로 휠 입력이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleMouseWheel(int wheelDelta, bool horizontal) override;
			/**
			 * @brief 키 누름 입력을 처리한다.
			 * @param key 가상 키 코드이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleKeyDown(WPARAM key) override;
			/**
			 * @brief 문자 입력을 처리한다.
			 * @param ch 입력 문자이다.
			 * @return 입력을 처리했으면 true이다.
			 */
			bool handleChar(wchar_t ch) override;

		protected:
			D2DAdornerLayer();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
