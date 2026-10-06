#pragma once

#include "RigelUI/RgD2DControl.h"

#include <vector>

/**
 * @file RgD2DTraversal.h
 * @brief D2DControl visual tree 탐색, hit-test, focus 보조 함수를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief control이 표시 및 활성 상태인지 검사한다.
		 * @param control 검사할 control.
		 * @return control이 null이 아니고 visible/enabled이면 true.
		 */
		bool RIGELUI_API isD2DVisibleEnabled(const D2DControl* control);

		/**
		 * @brief control이 표시/활성 상태이고 지정 좌표를 hit하는지 검사한다.
		 * @param control 검사할 control.
		 * @param x 부모 좌표계 X.
		 * @param y 부모 좌표계 Y.
		 * @return hit 가능하면 true.
		 */
		bool RIGELUI_API isD2DHitVisibleEnabled(const D2DControl* control, float x, float y);

		/**
		 * @brief visual tree에서 focus 상태인 control을 찾는다.
		 * @param root 탐색 root control.
		 * @return focus control. 없으면 nullptr.
		 */
		D2DControlPtr RIGELUI_API findFocusedD2DControl(const D2DControlPtr& root);

		/**
		 * @brief visual tree에서 focus 가능한 control 목록을 수집한다.
		 * @param root 탐색 root control.
		 * @param controls 수집된 control을 추가할 출력 목록.
		 */
		void RIGELUI_API collectFocusableD2DControls(const D2DControlPtr& root, std::vector<D2DControlPtr>& controls);

		/**
		 * @brief 지정 control을 제외한 visual tree의 focus 상태를 해제한다.
		 * @param root 탐색 root control.
		 * @param focused focus를 유지할 control. nullptr이면 모두 해제한다.
		 */
		void RIGELUI_API clearD2DFocusExcept(const D2DControlPtr& root, const D2DControl* focused);

		/**
		 * @brief parent의 visual child 중 지정 좌표에 hit되는 가장 위 child를 찾는다.
		 * @param parent 탐색할 parent control.
		 * @param x parent 좌표계 X.
		 * @param y parent 좌표계 Y.
		 * @return topmost hit child. 없으면 nullptr.
		 */
		D2DControlPtr RIGELUI_API findTopmostD2DHitChild(const D2DControl& parent, float x, float y);

		/**
		 * @brief cursor 요청을 위해 지정 좌표의 hit control을 찾는다.
		 * @param parent 탐색할 parent control.
		 * @param x parent 좌표계 X.
		 * @param y parent 좌표계 Y.
		 * @return cursor hit control. 없으면 nullptr.
		 */
		D2DControlPtr RIGELUI_API findD2DCursorHitControl(const D2DControl& parent, float x, float y);

		/**
		 * @brief 지정 좌표의 hit child에서 tooltip text를 찾는다.
		 * @param parent 탐색할 parent control.
		 * @param x parent 좌표계 X.
		 * @param y parent 좌표계 Y.
		 * @return tooltip text. 없으면 빈 문자열.
		 */
		String RIGELUI_API findD2DTooltipFromHitChildren(const D2DControl& parent, float x, float y);

		/**
		 * @brief visual child를 역순(topmost 우선)으로 순회하며 hit child handler를 호출한다.
		 * @tparam Handler D2DControlPtr를 받아 bool을 반환하는 callable 타입.
		 * @param parent 탐색할 parent control.
		 * @param x parent 좌표계 X.
		 * @param y parent 좌표계 Y.
		 * @param handler hit child마다 호출할 handler.
		 * @return handler가 true를 반환한 child가 있으면 true.
		 */
		template <typename Handler>
		bool routeD2DHitChildrenReverse(const D2DControl& parent, float x, float y, Handler handler)
		{
			for (size_t i = parent.getVisualChildCount(); i > 0; --i)
			{
				auto child = parent.getVisualChild(i - 1);
				if (isD2DHitVisibleEnabled(child.get(), x, y) && handler(child))
					return true;
			}
			return false;
		}
	}
}
