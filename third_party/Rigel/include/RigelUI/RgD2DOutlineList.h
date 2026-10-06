#pragma once

#include "RigelUI/RgD2DItemList.h"

#include <memory>

/**
 * @file RgD2DOutlineList.h
 * @brief 들여쓰기와 tree guide를 지원하는 outline list control을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(D2DOutlineList);

		/**
		 * @brief outline list row 표시 데이터이다.
		 */
		struct RIGELUI_API D2DOutlineListRow
		{
			/// client가 지정한 사용자 index이다.
			size_t UserIndex = 0;
			/// row 주 text이다.
			String Text;
			/// row 보조 metadata text이다.
			String Metadata;
			/// row leading icon이다.
			D2DIconKind LeadingIcon = D2DIconKind::Minus;
			/// 선택 가능한 row이면 true이다.
			bool Selectable = true;
			/// row 내용을 활성 상태로 그리면 true이다.
			///
			/// false 면 주 text와 leading icon을 흐리게 그린다. **선택·drag·row action은 그대로
			/// 살아 있다** — 흐린 표시는 "이 항목은 지금 정상 동작하지 않는다"는 안내이지 조작
			/// 금지가 아니다.
			bool Enabled = true;
			/// drag reorder 가능한 row이면 true이다.
			bool Draggable = true;
			/// outline 들여쓰기 level이다.
			int IndentLevel = 0;
			/// expander 영역을 표시하면 true이다.
			bool HasExpander = false;
			/// expanded 상태이면 true이다.
			bool Expanded = false;
			/// row action 목록이다.
			std::vector<D2DItemListAction> Actions;
		};

		/**
		 * @brief D2DItemList에 outline row 모델과 tree guide drawing을 더한 control이다.
		 */
		class RIGELUI_API D2DOutlineList : public D2DItemList
		{
		public:
			using Self = D2DOutlineList;
			using Pointer = D2DOutlineListPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DOutlineList);

			~D2DOutlineList() override;

			/**
			 * @brief outline row 목록을 비운다.
			 */
			void clearOutlineRows();

			/**
			 * @brief outline row를 추가한다.
			 * @param row 추가할 outline row.
			 */
			void addOutlineRow(const D2DOutlineListRow& row);

			/**
			 * @brief outline row 목록을 설정한다.
			 * @param rows 새 outline row 목록.
			 */
			void setOutlineRows(const std::vector<D2DOutlineListRow>& rows);

			/**
			 * @brief outline row 개수를 반환한다.
			 * @return row 개수.
			 */
			size_t numberOfOutlineRows() const;

			/**
			 * @brief 지정 index의 outline row를 반환한다.
			 * @param index row index.
			 * @return outline row 참조.
			 */
			const D2DOutlineListRow& getOutlineRow(size_t index) const;

			/**
			 * @brief tree guide 표시 여부를 설정한다.
			 * @param draw tree guide를 그리면 true.
			 */
			void setDrawTreeGuides(bool draw);

			/**
			 * @brief tree guide 표시 여부를 반환한다.
			 * @return tree guide를 그리면 true.
			 */
			bool getDrawTreeGuides() const;

			/**
			 * @brief outline list와 tree guide를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

		protected:
			D2DOutlineList();

		private:
			struct Impl;
			std::unique_ptr<Impl> m_impl;
		};
	}
}
