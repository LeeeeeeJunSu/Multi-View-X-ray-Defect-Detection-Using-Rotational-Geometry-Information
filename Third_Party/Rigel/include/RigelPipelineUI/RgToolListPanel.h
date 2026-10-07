#pragma once
#include "RigelPipeline/RgPipelineToolGroup.h"
#include "RigelPipeline/RgPipelineToolRegistry.h"
#include "RigelUI/RgD2DLayout.h"
#include "RigelUI/RgD2DStringResolver.h"

#include <functional>
#include <vector>

/**
 * @file RgToolListPanel.h
 * @brief PipelineToolRegistry의 Tool factory 목록을 표시하고 Tool 추가 요청을 발생시키는 panel을 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(ToolListPanel);
		constexpr wchar_t ToolListDefaultTitle[] = L"Tool List";

		struct RIGELPIPELINEUI_API ToolListFilter
		{
			bool IsRestricted = false;
			std::vector<String> ToolTypeIds;

			static ToolListFilter Unrestricted()
			{
				return ToolListFilter();
			}

			static ToolListFilter Restricted(const std::vector<String>& toolTypeIds)
			{
				ToolListFilter filter;
				filter.IsRestricted = true;
				filter.ToolTypeIds = toolTypeIds;
				return filter;
			}

			bool operator==(const ToolListFilter& other) const
			{
				return IsRestricted == other.IsRestricted && ToolTypeIds == other.ToolTypeIds;
			}

			bool operator!=(const ToolListFilter& other) const
			{
				return false == (*this == other);
			}
		};

		enum class ToolListActivationKind
		{
			Factory,
			ToolGroupPreset
		};

		/// @ingroup Pipeline
		struct RIGELPIPELINEUI_API ToolListActivation
		{
			ToolListActivationKind Kind = ToolListActivationKind::Factory;
			size_t UserIndex = 0;
			size_t ToolIndex = 0;
			size_t PresetIndex = 0;
			String ToolTypeId;
			String DisplayName;
			String Category;
			String Description;
			String PresetFileName;
			PipelineToolFactoryPtr Factory;
			PipelineToolGroupPresetPtr ToolGroupPreset;
		};

		/**
		 * @brief 등록된 Pipeline Tool 목록을 category별로 표시하는 RigelUI panel이다.
		 *
		 * ToolListPanel은 Tool을 직접 Job에 삽입하지 않고 선택/활성화된 Tool type id를
		 * signal로 외부에 전달한다. 검색, category expand/collapse, favorite 상태를 관리한다.
		 */
		/**
		 * @brief PipelineToolRegistry의 tool factory를 탐색하는 내장 가능한 D2D panel이다.
		 *
		 * ToolListPanel은 선택/활성화 UI이다. PipelineJob을 직접 수정하지 않고, 선택된 tool type id를
		 * ToolActivatedEvent로 전달한다. owner는 자신의 policy에 따라 Tool을 추가하거나 삽입하면 된다.
		 * 이 panel은 검색 문자열, 펼쳐진 category, favorite, hover, selection, activation feedback 같은
		 * UI 전용 상태를 관리한다.
		 *
		 * @code
		 * auto list = ToolListPanel::New();
		 * list->setToolRegistry(registry);
		 * list->ToolActivatedEvent.connect([job](const String& typeId) {
		 *     addToolToJob(typeId);
		 * });
		 * @endcode
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolListPanel : public D2DGridPanel
		{
		public:
			using Self = ToolListPanel;
			using Pointer = ToolListPanelPtr;

			rgNewMacro(Self);
			rgClassNameMacro(ToolListPanel);

			/// 사용자가 Tool이나 ToolGroup preset을 활성화했을 때 상세 activation 정보를 전달하는 signal이다.
			RgFastSignal<void(const ToolListActivation&)> ToolActivationEvent;
			/// 사용자가 registry Tool factory를 활성화했을 때 Tool type id를 전달하는 호환용 signal이다.
			RgFastSignal<void(const String&)> ToolActivatedEvent;
			/// panel 표시 상태가 바뀌어 redraw가 필요할 때 발생하는 signal이다.
			RgFastSignal<void()> PanelInvalidatedEvent;

			/**
			 * @brief 표시할 Tool registry를 설정한다.
			 * @param registry Tool factory registry.
			 */
			void setToolRegistry(PipelineToolRegistryPtr registry);

			/**
			 * @brief 현재 Tool registry를 반환한다.
			 * @return 설정된 PipelineToolRegistry.
			 */
			PipelineToolRegistryPtr getToolRegistry() const;
			void setStringResolver(D2DStringResolver resolver);
			const D2DStringResolver& getStringResolver() const;

			void setCategoryRoots(const std::vector<String>& categoryRoots);
			void setFilter(const ToolListFilter& filter);
			void setFilter(
				const ToolListFilter& filter,
				const std::vector<String>& categoryRoots);
			const ToolListFilter& getFilter() const;
			void setToolEligibilityPredicate(std::function<bool(PipelineToolPtr)> predicate);
			const std::vector<String>& getCategoryRoots() const;

			/**
			 * @brief ToolGroup preset을 검색할 root folder를 설정한다.
			 * @param folder preset root folder.
			 */
			void setToolGroupPresetRootFolder(const String& folder);

			/**
			 * @brief 현재 ToolGroup preset root folder를 반환한다.
			 * @return preset root folder.
			 */
			const String& getToolGroupPresetRootFolder() const;

			/**
			 * @brief preset root folder를 다시 스캔한다.
			 * @return 스캔을 수행했으면 true.
			 */
			bool refreshToolGroupPresets();

			/**
			 * @brief 로드된 ToolGroup preset 수를 반환한다.
			 * @return preset 개수.
			 */
			size_t numberOfToolGroupPresets() const;

			/**
			 * @brief 지정 index의 ToolGroup preset을 반환한다.
			 * @param index preset index.
			 * @return ToolGroup preset. 범위를 벗어나면 nullptr.
			 */
			PipelineToolGroupPresetPtr getToolGroupPreset(size_t index) const;

			/**
			 * @brief 지정 index의 ToolGroup preset 파일 경로를 반환한다.
			 * @param index preset index.
			 * @return preset 파일 경로. 범위를 벗어나면 빈 문자열.
			 */
			String getToolGroupPresetFileName(size_t index) const;

			/**
			 * @brief registry에 등록된 Tool 수를 반환한다.
			 * @return Tool factory 개수.
			 */
			size_t numberOfTools() const;

			/**
			 * @brief 지정 index의 Tool factory를 반환한다.
			 * @param index Tool factory index.
			 * @return 해당 Tool factory. 범위를 벗어나면 nullptr.
			 */
			PipelineToolFactoryPtr getToolFactory(size_t index) const;

			/**
			 * @brief 지정 index의 Tool type id를 반환한다.
			 * @param index Tool factory index.
			 * @return Tool type id. 범위를 벗어나면 빈 문자열.
			 */
			String getToolTypeId(size_t index) const;

			/**
			 * @brief 지정 index의 Tool 표시 이름을 반환한다.
			 * @param index Tool factory index.
			 * @return Tool display name. 범위를 벗어나면 빈 문자열.
			 */
			String getToolDisplayName(size_t index) const;

			/**
			 * @brief 현재 category 수를 반환한다.
			 * @return category 개수.
			 */
			size_t numberOfCategories() const;

			/**
			 * @brief 지정 index의 category 이름을 반환한다.
			 * @param index category index.
			 * @return category 이름. 범위를 벗어나면 빈 문자열.
			 */
			String getCategoryName(size_t index) const;

			/**
			 * @brief Tool 목록 검색 문자열을 설정한다.
			 * @param text 검색에 사용할 문자열.
			 */
			void setSearchText(const String& text);

			/**
			 * @brief 현재 검색 문자열을 반환한다.
			 * @return 검색 문자열 참조.
			 */
			const String& getSearchText() const;

			/**
			 * @brief 검색과 category 접힘 상태를 반영한 visible Tool 수를 반환한다.
			 * @return visible Tool 개수.
			 */
			size_t numberOfVisibleTools() const;

			/**
			 * @brief 현재 선택 Tool의 설명을 반환한다.
			 * @return 선택 Tool 설명. 선택이 없으면 빈 문자열.
			 */
			String getSelectedToolDescription() const;

			/**
			 * @brief 초기 category expand depth를 설정한다.
			 * @param depth 자동 확장할 category depth.
			 */
			void setInitialExpandedDepth(size_t depth);

			/**
			 * @brief 초기 category expand depth를 반환한다.
			 * @return 초기 확장 depth.
			 */
			size_t getInitialExpandedDepth() const;

			/**
			 * @brief category가 펼쳐진 상태인지 반환한다.
			 * @param category 확인할 category 이름.
			 * @return 펼쳐져 있으면 true.
			 */
			bool isCategoryExpanded(const String& category) const;

			/**
			 * @brief category가 검색/상위 상태 기준으로 표시 가능한지 반환한다.
			 * @param category 확인할 category 이름.
			 * @return 표시 가능하면 true.
			 */
			bool isCategoryVisible(const String& category) const;

			/**
			 * @brief category 펼침 상태를 설정한다.
			 * @param category 변경할 category 이름.
			 * @param expanded 펼침 상태로 만들면 true.
			 * @return 상태 변경에 성공하면 true.
			 */
			bool setCategoryExpanded(const String& category, bool expanded);

			/**
			 * @brief category 펼침 상태를 토글한다.
			 * @param category 변경할 category 이름.
			 * @return 상태 변경에 성공하면 true.
			 */
			bool toggleCategory(const String& category);

			/**
			 * @brief Tool favorite 상태를 설정한다.
			 * @param toolTypeId 변경할 Tool type id.
			 * @param favorite favorite로 표시하면 true.
			 * @return 상태 변경에 성공하면 true.
			 */
			bool setToolFavorite(const String& toolTypeId, bool favorite);

			/**
			 * @brief Tool favorite 상태를 반환한다.
			 * @param toolTypeId 확인할 Tool type id.
			 * @return favorite이면 true.
			 */
			bool isToolFavorite(const String& toolTypeId) const;

			/**
			 * @brief Tool favorite 상태를 토글한다.
			 * @param toolTypeId 변경할 Tool type id.
			 * @return 상태 변경에 성공하면 true.
			 */
			bool toggleToolFavorite(const String& toolTypeId);

			/**
			 * @brief 현재 hover 중인 Tool index를 반환한다.
			 * @return hover Tool index. 없으면 size_t(-1).
			 */
			size_t getHoveredToolIndex() const;

			/**
			 * @brief 현재 선택된 Tool index를 반환한다.
			 * @return 선택 Tool index. 없으면 size_t(-1).
			 */
			size_t getSelectedToolIndex() const;

			/**
			 * @brief Tool 활성화 feedback 표시 중인지 반환한다.
			 * @return feedback이 활성 상태이면 true.
			 */
			bool isActivationFeedbackActive() const;

			/**
			 * @brief Tool 활성화 feedback 상태를 해제한다.
			 */
			void clearActivationFeedback();

			/**
			 * @brief 현재 선택 Tool을 활성화한다.
			 * @return 활성화 요청을 보냈으면 true.
			 */
			bool activateSelectedTool();

			/**
			 * @brief 지정 index의 Tool을 활성화한다.
			 * @param index 활성화할 Tool index.
			 * @return 활성화 요청을 보냈으면 true.
			 */
			bool activateTool(size_t index);

			/**
			 * @brief 지정 Tool type id의 Tool을 활성화한다.
			 * @param toolTypeId 활성화할 Tool type id.
			 * @return 활성화 요청을 보냈으면 true.
			 */
			bool activateTool(const String& toolTypeId);

			/**
			 * @brief 지정 index의 ToolGroup preset을 활성화한다.
			 * @param index preset index.
			 * @return 활성화 요청을 보냈으면 true.
			 */
			bool activateToolGroupPreset(size_t index);

			/**
			 * @brief key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key) override;

			/**
			 * @brief shift 상태를 포함한 key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed) override;

			/**
			 * @brief panel 내부 상태를 해제한다.
			 */
			~ToolListPanel() override;

		protected:
			ToolListPanel();

		private:
			struct State;

		private:
			std::unique_ptr<State> m_state;
		};
	}
}
