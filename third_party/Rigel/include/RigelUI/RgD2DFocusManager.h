#pragma once

#include "RigelUI/RgD2DControl.h"

#include <windows.h>
#include <memory>
#include <unordered_map>
#include <vector>

/**
 * @file RgD2DFocusManager.h
 * @brief D2DControl focus 이동과 tab navigation을 관리하는 helper를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DFocusManager);
		class D2DFocusManagerPM;

		/**
		 * @brief focus 가능한 control 목록과 현재 focused control을 관리한다.
		 *
		 * D2DFocusManager는 tab/shift-tab 이동, mouse down focus 전환, explicit focus 변경을
		 * 처리한다. control 목록은 외부에서 visual tree 기준으로 갱신해야 한다.
		 */
		class RIGELUI_API D2DFocusManager : public Object
		{
		public:
			using Self = D2DFocusManager;
			using Pointer = D2DFocusManagerPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DFocusManager);

			/**
			 * @brief 등록된 focus 대상 control을 모두 제거한다.
			 */
			void clearControls();

			/**
			 * @brief focus 대상 control을 추가한다.
			 * @param control 추가할 control.
			 */
			void addControl(D2DControlPtr control);

			/**
			 * @brief focus 대상 control을 제거한다.
			 * @param control 제거할 control.
			 */
			void removeControl(D2DControlPtr control);

			/**
			 * @brief 현재 focus control을 반환한다.
			 * @return focus control. 없으면 nullptr.
			 */
			D2DControlPtr getFocusedControl() const;

			/**
			 * @brief 현재 focus control을 설정한다.
			 * @param control focus를 줄 control.
			 * @return focus 변경에 성공하면 true.
			 */
			bool setFocusedControl(D2DControlPtr control);

			/**
			 * @brief 현재 focus를 해제한다.
			 */
			void clearFocus();

			/**
			 * @brief 다음 focus 가능 control로 이동한다.
			 * @return 이동에 성공하면 true.
			 */
			bool focusNext();

			/**
			 * @brief 이전 focus 가능 control로 이동한다.
			 * @return 이동에 성공하면 true.
			 */
			bool focusPrevious();

			/**
			 * @brief Tab/Shift-Tab key 입력을 focus 이동으로 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return focus 이동을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed);

			/**
			 * @brief mouse down 위치에 해당하는 control로 focus를 전환한다.
			 * @param x root 좌표계 X.
			 * @param y root 좌표계 Y.
			 * @return focus 변경이 발생했으면 true.
			 */
			bool handleMouseDown(float x, float y);
			~D2DFocusManager();

		protected:
			D2DFocusManager();

		private:
			bool isFocusable(D2DControlPtr control) const;
			bool focusByOffset(int offset);
			D2DControlPtr controlForOwner(uint64_t owner) const;

		private:
			std::vector<D2DControlPtr> m_controls;
			std::unordered_map<D2DControl*, uint64_t> m_controlOwners;
			std::unordered_map<uint64_t, D2DControlPtr> m_ownerControls;
			std::unique_ptr<D2DFocusManagerPM> m_pm;
			D2DControlPtr m_focusedControl;
			uint64_t m_focusedOwner = 0;
		};
	}
}
