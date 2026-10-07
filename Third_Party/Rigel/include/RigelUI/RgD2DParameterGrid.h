#pragma once

#include "RigelUI/RgD2DControl.h"
#include "RigelCore/RgParameterGroup.h"
#include "RigelUI/RgD2DButton.h"
#include "RigelUI/RgD2DComboBox.h"
#include "RigelUI/RgD2DFilePathEdit.h"
#include "RigelUI/RgD2DFocusManager.h"
#include "RigelUI/RgD2DNumericEdit.h"
#include "RigelUI/RgD2DTextBox.h"

#include <dwrite.h>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

/**
 * @file RgD2DParameterGrid.h
 * @brief ParameterGroup을 행/편집기 형태로 표시하고 편집하는 grid control을 정의한다.
 */

namespace rg
{
		namespace pipelineui
	{
		class D2DTextInputTargetAdapter;
		rgPointerDeclaration(D2DParameterGrid);
		namespace detail
		{
			class D2DParameterGridViewAccess;
		}

		/**
		 * @brief parameter row에 사용할 editor 종류이다.
		 */
		enum class D2DParameterEditorKind
		{
			/// 지원하지 않는 parameter이다.
			Unsupported,
			/// parameter group row이다.
			Group,
			/// checkbox editor이다.
			CheckBox,
			/// numeric editor이다.
			Numeric,
			/// text editor이다.
			Text,
			/// file path editor이다.
			FilePath,
			/// folder path editor이다.
			FolderPath,
			/// combo box editor이다.
			ComboBox,
			/// vector component editor이다.
			Vector,
			/// color editor이다.
			Color,
			/// time editor이다.
			Time
		};

		/**
		 * @brief ParameterGrid에 표시되는 row view model이다.
		 */
		struct RIGELUI_API D2DParameterGridRow
		{
			/// parameter 내부 이름이다.
			String Name;
			/// 표시 이름이다.
			String DisplayName;
			/// 설명 text이다.
			String Description;
			/// 현재 값 표시 text이다.
			String ValueText;
			/// 사용할 editor 종류이다.
			D2DParameterEditorKind EditorKind;
			/// read-only parameter이면 true이다.
			bool ReadOnly;
			/// editor가 enabled이면 true이다.
			bool EditorEnabled;
			/// visibility 값이다.
			int Visibility;
			/// group hierarchy depth이다.
			size_t Depth;
			/// vector component 개수이다.
			size_t ComponentCount;
			/// ParameterGroup 안에서의 index path이다.
			std::vector<size_t> IndexPath;
			/// group row expanded 상태이다.
			bool Expanded;
			/// file dialog 기본 확장자이다.
			String FileDialogDefaultExt;
			/// file dialog filter 문자열이다.
			String FileDialogFilter;
		};

		/**
		 * @brief ParameterGrid 렌더링에 사용할 brush 묶음이다.
		 */
		struct RIGELUI_API D2DParameterGridTheme
		{
			/// background brush이다.
			ID2D1Brush* BackgroundBrush = nullptr;
			/// row brush이다.
			ID2D1Brush* RowBrush = nullptr;
			/// alternate row brush이다.
			ID2D1Brush* AlternateRowBrush = nullptr;
			/// selected row brush이다.
			ID2D1Brush* SelectedBrush = nullptr;
			/// border brush이다.
			ID2D1Brush* BorderBrush = nullptr;
			/// text brush이다.
			ID2D1Brush* TextBrush = nullptr;
			/// muted text brush이다.
			ID2D1Brush* MutedTextBrush = nullptr;
			/// icon brush이다.
			ID2D1Brush* IconBrush = nullptr;
			/// group icon brush이다.
			ID2D1Brush* GroupIconBrush = nullptr;
			/// editor fill brush이다.
			ID2D1Brush* EditorFillBrush = nullptr;
			/// focused border brush이다.
			ID2D1Brush* FocusedBorderBrush = nullptr;
			/// selection brush이다.
			ID2D1Brush* SelectionBrush = nullptr;
			/// description text brush이다.
			ID2D1Brush* DescriptionBrush = nullptr;
		};

		struct RIGELUI_API D2DParameterGridRowAction
		{
			String Id;
			String Text;
			String Tooltip;
			bool Enabled = true;
			float Width = 56.0f;
		};

		/**
		 * @brief Rigel ParameterGroup을 행과 typed editor control로 표시하는 parameter grid이다.
		 *
		 * group expand/collapse, row selection, text/numeric/file/combo/vector editor, focus 이동,
		 * editor value commit, file browse 요청을 처리한다.
		 */
		class RIGELUI_API D2DParameterGrid : public D2DControl
		{
		public:
			using ParameterVisibilityResolver = std::function<int(const ParameterBase&, const std::vector<size_t>&)>;
			using ParameterPresentationResolver = std::function<void(D2DParameterGridRow&)>;
			using Self = D2DParameterGrid;
			using Pointer = D2DParameterGridPtr;

			rgNewMacro(Self);
			rgClassNameMacro(D2DParameterGrid);

			/**
			 * @brief editor control과 invalidation 연결을 해제한다.
			 */
			~D2DParameterGrid() override;

			/**
			 * @brief 표시/편집할 ParameterGroup을 설정한다.
			 * @param group parameter group 값.
			 */
			void setParameterGroup(ParameterGroup group);

			/**
			 * @brief 현재 ParameterGroup을 제거한다.
			 */
			void clearParameterGroup();

			/**
			 * @brief ParameterGroup 존재 여부를 반환한다.
			 * @return group이 있으면 true.
			 */
			bool hasParameterGroup() const;

			/**
			 * @brief 현재 ParameterGroup을 반환한다.
			 * @return parameter group 값.
			 */
			ParameterGroup getParameterGroup() const;

			/**
			 * @brief 현재 ParameterGroup에서 row와 editor 값을 다시 읽는다.
			 */
			void refreshParameterValues();

			void setMinimumParameterVisibility(int minimumVisibility);
			int getMinimumParameterVisibility() const;
			void setAdvancedParameterIndicatorsVisible(bool visible);
			bool getAdvancedParameterIndicatorsVisible() const;
			void setParameterVisibilityResolver(ParameterVisibilityResolver resolver);
			void clearParameterVisibilityResolver();
			void setParameterPresentationResolver(ParameterPresentationResolver resolver);
			void clearParameterPresentationResolver();

			/**
			 * @brief 표시 row 개수를 반환한다.
			 * @return row 개수.
			 */
			size_t numberOfRows() const;

			/**
			 * @brief 지정 index의 row를 반환한다.
			 * @param index row index.
			 * @return row 참조.
			 */
			const D2DParameterGridRow& getRow(size_t index) const;

			/**
			 * @brief row 표시 value text만 설정한다.
			 * @param rowIndex row index.
			 * @param valueText 표시할 value text.
			 * @return 설정에 성공하면 true.
			 */
			bool setValueText(size_t rowIndex, const String& valueText);

			/**
			 * @brief value text를 parameter에 적용한다.
			 * @param rowIndex row index.
			 * @param valueText 적용할 value text.
			 * @return 적용에 성공하면 true.
			 */
			bool applyValueText(size_t rowIndex, const String& valueText);

			/**
			 * @brief parameter 이름으로 editor enabled override를 설정한다.
			 * @param parameterName parameter 이름.
			 * @param enabled editor enabled 상태.
			 * @return 설정에 성공하면 true.
			 */
			bool setParameterEditorEnabled(const String& parameterName, bool enabled);

			/**
			 * @brief parameter 이름의 editor enabled 상태를 반환한다.
			 * @param parameterName parameter 이름.
			 * @return enabled 상태이면 true.
			 */
			bool isParameterEditorEnabled(const String& parameterName) const;

			/**
			 * @brief row editor enabled 상태를 반환한다.
			 * @param rowIndex row index.
			 * @return enabled 상태이면 true.
			 */
			bool isRowEditorEnabled(size_t rowIndex) const;

			bool setRowActions(const String& parameterName, const std::vector<D2DParameterGridRowAction>& actions);
			void clearRowActions(const String& parameterName);
			std::vector<D2DParameterGridRowAction> getRowActions(const String& parameterName) const;

			/**
			 * @brief row를 선택한다.
			 * @param rowIndex 선택할 row index.
			 * @return 선택에 성공하면 true.
			 */
			bool selectRow(size_t rowIndex);

			/**
			 * @brief 선택 row index를 반환한다.
			 * @return 선택 row index. 선택이 없으면 size_t(-1).
			 */
			size_t getSelectedRowIndex() const;

			/**
			 * @brief 선택 row 설명 text를 반환한다.
			 * @return description text.
			 */
			String getSelectedDescription() const;

			/**
			 * @brief Y 좌표의 row를 찾는다.
			 * @param y control 좌표계 Y.
			 * @param rowIndex 찾은 row index를 받을 출력 값.
			 * @return row를 찾았으면 true.
			 */
			bool hitTestRow(float y, size_t& rowIndex) const;

			/**
			 * @brief group row의 expanded 상태를 토글한다.
			 * @param rowIndex group row index.
			 * @return 토글에 성공하면 true.
			 */
			bool toggleGroup(size_t rowIndex);

			/**
			 * @brief group row expanded 상태를 반환한다.
			 * @param rowIndex group row index.
			 * @return expanded 상태이면 true.
			 */
			bool isGroupExpanded(size_t rowIndex) const;

			/**
			 * @brief parameter grid desired size를 계산한다.
			 * @param context 렌더링/측정 context.
			 * @param availableSize 사용 가능한 크기.
			 * @return desired size.
			 */
			D2D1_SIZE_F measure(const D2DRenderContext& context, D2D1_SIZE_F availableSize) const override;

			/**
			 * @brief ParameterGroup에서 row view model을 다시 구성한다.
			 */
			void rebuildRows();

			/**
			 * @brief row/editor bounds를 다시 계산한다.
			 */
			void layout();

			/**
			 * @brief parameter grid를 렌더링한다.
			 * @param context 렌더링 context.
			 */
			void draw(const D2DRenderContext& context) const override;

			/**
			 * @brief editor visual child 개수를 반환한다.
			 * @return visual child 개수.
			 */
			size_t getVisualChildCount() const override;

			/**
			 * @brief editor visual child를 반환한다.
			 * @param index visual child index.
			 * @return editor control. 범위를 벗어나면 nullptr.
			 */
			D2DControlPtr getVisualChild(size_t index) const override;

			/**
			 * @brief editor 위치의 cursor를 반환한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return cursor 종류.
			 */
			D2DControlCursor getCursor(float x, float y) const override;

			/**
			 * @brief editor mouse capture 상태를 반환한다.
			 * @return capture 중이면 true.
			 */
			bool isMouseCaptureActive() const override;

			/**
			 * @brief mouse down 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y) override;

			/**
			 * @brief editor mouse double click 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDoubleClick(float x, float y) override;

			/**
			 * @brief mouse move 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y) override;

			/**
			 * @brief mouse up 입력을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y) override;
			bool handleMouseWheelAt(float x, float y, int wheelDelta, bool horizontal) override;

			/**
			 * @brief editor pointer/capture 상태를 취소한다.
			 * @return 상태가 변경되었으면 true.
			 */
			bool cancelPointerState() override;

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
			 * @brief 문자 입력을 처리한다.
			 * @param ch 입력 문자.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch) override;

			/**
			 * @brief DirectWrite context를 명시해 mouse down을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseDown(float x, float y, IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief DirectWrite context를 명시해 mouse move를 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseMove(float x, float y, IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief DirectWrite context를 명시해 mouse up을 처리한다.
			 * @param x control 좌표계 X.
			 * @param y control 좌표계 Y.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleMouseUp(float x, float y, IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief DirectWrite context를 명시해 key 입력을 처리한다.
			 * @param key Win32 virtual key code.
			 * @param shiftPressed Shift 키가 눌려 있으면 true.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleKeyDown(WPARAM key, bool shiftPressed, IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief DirectWrite context를 명시해 문자 입력을 처리한다.
			 * @param ch 입력 문자.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @return 입력을 처리했으면 true.
			 */
			bool handleChar(wchar_t ch, IDWriteFactory* writeFactory, IDWriteTextFormat* textFormat);

			/**
			 * @brief editor focus를 해제한다.
			 */
			void clearFocus();
			void commitPendingEdit();

			/**
			 * @brief legacy brush 묶음으로 parameter grid를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param textFormat text format.
			 * @param backgroundBrush background brush.
			 * @param headerBrush header brush.
			 * @param selectedBrush selected row brush.
			 * @param borderBrush border brush.
			 * @param textBrush text brush.
			 * @param mutedTextBrush muted text brush.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteTextFormat* textFormat,
				ID2D1Brush* backgroundBrush,
				ID2D1Brush* headerBrush,
				ID2D1Brush* selectedBrush,
				ID2D1Brush* borderBrush,
				ID2D1Brush* textBrush,
				ID2D1Brush* mutedTextBrush) const;

			/**
			 * @brief 명시 theme으로 parameter grid를 렌더링한다.
			 * @param renderTarget Direct2D render target.
			 * @param writeFactory DirectWrite factory.
			 * @param textFormat text format.
			 * @param theme parameter grid theme.
			 */
			void draw(
				ID2D1RenderTarget* renderTarget,
				IDWriteFactory* writeFactory,
				IDWriteTextFormat* textFormat,
				const D2DParameterGridTheme& theme) const;

			/// 선택 row 변경 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> SelectionChangedEvent;
			/// parameter 값 변경 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> ParameterChangedEvent;
			/// file/folder browse 요청 시 row index를 전달하는 signal이다.
			RgFastSignal<void(size_t)> FileBrowseRequestedEvent;
			RgFastSignal<void(size_t, String)> RowActionClickedEvent;

		protected:
			D2DParameterGrid();

		private:
			friend class D2DTextInputTargetAdapter;
			friend class detail::D2DParameterGridViewAccess;
			struct Impl;

			struct EditorInvalidationConnections
			{
				SigConnectionPtr Visual;
				SigConnectionPtr Measure;
				SigConnectionPtr Arrange;
				SigConnectionPtr FocusLost;
			};

			struct RowEntry
			{
				std::vector<D2DControlPtr> Editors;
				std::vector<D2DButtonPtr> ActionButtons;
				std::vector<D2DParameterGridRowAction> Actions;
				std::vector<EditorInvalidationConnections> EditorInvalidationConnections;
				D2D1_RECT_F RowBounds = D2D1::RectF(0.0f, 0.0f, 0.0f, 0.0f);
				D2D1_RECT_F LabelBounds = D2D1::RectF(0.0f, 0.0f, 0.0f, 0.0f);
				D2D1_RECT_F EditorBounds = D2D1::RectF(0.0f, 0.0f, 0.0f, 0.0f);
				D2D1_RECT_F IconBounds = D2D1::RectF(0.0f, 0.0f, 0.0f, 0.0f);
			};

			ParameterBase* parameterAtRow(size_t rowIndex);
			const ParameterBase* parameterAtRow(size_t rowIndex) const;
			bool editorEnabledOverride(const String& parameterName, bool& enabled) const;
			void setRowEditorEnabled(size_t rowIndex, bool enabled);
			void rebuildEditors();
			void createEditorsForRow(RowEntry& entry, size_t rowIndex);
			void registerFocusableEditors();
			void commitFocusedEditor(D2DControlPtr editor);
			bool commitRow(size_t rowIndex);
			bool commitTextRow(size_t rowIndex, const String& valueText);
			bool commitComboRow(size_t rowIndex);
			bool commitVectorRow(size_t rowIndex);
			void commitNumericEditorSignal(const D2DNumericEdit* editor, bool valueCommitted);
			void touchNumericWheelHistory(size_t rowIndex, size_t editorIndex, uint64_t nowMs);
			void finishNumericHistoryTransaction();
			bool isNumericHistoryCurrentStateValid() const;
			bool handleNumericHistoryKey(bool redo);
			bool handleUncommittedNumericEdit(D2DNumericEditPtr editor, size_t rowIndex, size_t editorIndex, bool cancel);
			void refreshEditorFromParameter(size_t rowIndex, bool includeFocused);
			void refreshEditorsFromParameters();
			void refreshRowValueText(size_t rowIndex);
			EditorInvalidationConnections connectEditorInvalidation(D2DControlPtr editor);
			void disconnectEditorInvalidation(EditorInvalidationConnections& connections);
			void disconnectAllEditorInvalidation();
			const std::vector<D2DParameterGridRowAction>* rowActionsFor(const String& parameterName) const;
			size_t findInputRow(const std::vector<size_t>& indexPath, const ParameterBase* parameterIdentity, uint64_t modelRevision) const;
			size_t rowIndexOfEditor(D2DControlPtr editor) const;
			size_t rowIndexOfEditor(const D2DControl* editor) const;
			size_t editorIndexAtRow(size_t rowIndex, const D2DControl* editor) const;
			void commitEditorSignal(const D2DControl* editor);
			D2DControlPtr focusedEditor() const;
			D2DComboBoxPtr focusedComboBox() const;
			D2DTextBoxPtr focusedTextBox() const;
			void closeExpandedCombosExcept(D2DComboBoxPtr combo);
			void updateResolvedMetrics(float uiScale) const;

		private:
			ParameterGroup m_group;
			bool m_hasGroup;
			std::unique_ptr<Impl> m_impl;
			std::vector<RowEntry> m_entries;
			D2DFocusManagerPtr m_focusManager;
			bool m_ignoreEditorSignals;
			D2DTextBoxPtr m_dragTextBox;
			size_t m_dragSelectionAnchor;
			mutable float m_rowHeight;
			mutable float m_groupRowHeight;
			mutable float m_labelColumnWidth;
			mutable float m_descriptionHeight;
			mutable float m_indentWidth;
			mutable float m_iconSize;
			mutable float m_editorGap;
			mutable float m_uiScale;
		};
	}
}
