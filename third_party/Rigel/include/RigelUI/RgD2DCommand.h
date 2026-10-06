#pragma once

#include "RigelUI/RgD2DControl.h"

/**
 * @file RgD2DCommand.h
 * @brief context menu와 command 실행에 사용하는 command list를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		/**
		 * @brief UI command 하나의 id, text, enabled 상태, 실행 callback이다.
		 */
		struct RIGELUI_API D2DCommand
		{
			/// command 식별자이다.
			UINT_PTR Id = 0;
			/// 표시 text이다.
			String Text;
			/// enabled 상태이면 true이다.
			bool Enabled = true;
			/// check mark slot을 표시할 수 있으면 true이다.
			bool Checkable = false;
			/// checked 상태이면 true이다.
			bool Checked = false;
			/// command 실행 callback이다.
			std::function<void()> Execute;
		};

		/**
		 * @brief D2DCommand 목록을 보관하고 id 기반 조회/실행을 제공한다.
		 */
		class RIGELUI_API D2DCommandList
		{
		public:
			/**
			 * @brief command 목록을 비운다.
			 */
			void clear();

			/**
			 * @brief command 목록이 비었는지 반환한다.
			 * @return 비었으면 true.
			 */
			bool empty() const;

			/**
			 * @brief command 개수를 반환한다.
			 * @return command 개수.
			 */
			size_t size() const;

			/**
			 * @brief command를 추가한다.
			 * @param id command id.
			 * @param text 표시 text.
			 * @param execute 실행 callback.
			 * @param enabled enabled 상태이면 true.
			 * @param checked checked 상태이면 true.
			 * @param checkable check mark slot을 표시할 수 있으면 true.
			 */
			void add(UINT_PTR id, const String& text, std::function<void()> execute, bool enabled = true, bool checked = false, bool checkable = false);

			/**
			 * @brief command 목록을 반환한다.
			 * @return command vector 참조.
			 */
			const std::vector<D2DCommand>& commands() const;

			/**
			 * @brief id로 command를 찾는다.
			 * @param id 찾을 command id.
			 * @return command 포인터. 없으면 nullptr.
			 */
			const D2DCommand* find(UINT_PTR id) const;

			/**
			 * @brief id에 해당하는 command를 실행한다.
			 * @param id 실행할 command id.
			 * @return 실행했으면 true.
			 */
			bool execute(UINT_PTR id) const;

		private:
			std::vector<D2DCommand> m_commands;
		};

		/**
		 * @brief command list 실행 helper이다.
		 */
		class RIGELUI_API D2DCommandExecutor
		{
		public:
			/**
			 * @brief command list에서 id에 해당하는 command를 실행한다.
			 * @param commands command list.
			 * @param id 실행할 command id.
			 * @return 실행했으면 true.
			 */
			static bool execute(const D2DCommandList& commands, UINT_PTR id);
		};
	}
}
