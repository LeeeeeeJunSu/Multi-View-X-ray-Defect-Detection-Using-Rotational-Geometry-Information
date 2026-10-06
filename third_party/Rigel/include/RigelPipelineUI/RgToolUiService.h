#pragma once
#include <vector>

/**
 * @file RgToolUiService.h
 * @brief Tool editor가 shell UI 기능을 요청하기 위한 service interface를 정의한다.
 */

namespace rg
{
	namespace pipelineui
	{
		rgPointerDeclaration(ToolUiService);
		rgPointerDeclaration(ToolDefaultUiService);

		/**
		 * @brief 파일 열기 대화상자 요청 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolOpenFileRequest
		{
			/// 대화상자가 처음 열릴 경로이다.
			String InitialPath;
			/// Win32 파일 필터 문자열이다.
			String Filter;
			/// 기본 확장자이다.
			String DefaultExtension;
			/// 여러 파일 선택을 허용하면 true이다.
			bool AllowMultiSelect = false;
		};

		/**
		 * @brief 파일 열기 대화상자 결과 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolOpenFileResult
		{
			/// 사용자가 선택한 파일 경로 목록이다.
			std::vector<String> FileNames;
		};

		/**
		 * @brief 폴더 선택 대화상자 요청 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolFolderRequest
		{
			/// 대화상자가 처음 열릴 경로이다.
			String InitialPath;
		};

		/**
		 * @brief 폴더 선택 대화상자 결과 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolFolderResult
		{
			/// 사용자가 선택한 폴더 경로이다.
			String FolderPath;
		};

		/**
		 * @brief 색상 선택 대화상자 요청 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolColorPickerRequest
		{
			/// 처음 선택된 상태로 표시할 색상이다.
			COLORREF InitialColor = RGB(255, 255, 255);
		};

		/**
		 * @brief 색상 선택 대화상자 결과 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolColorPickerResult
		{
			/// 사용자가 선택한 색상이다.
			COLORREF Color = RGB(255, 255, 255);
		};

		/**
		 * @brief popup menu 항목 정의이다.
		 * @ingroup Pipeline
		 */
		struct ToolPopupMenuItem
		{
			/// menu item 식별자이다.
			unsigned int Id = 0;
			/// menu item 표시 텍스트이다.
			String Text;
			/// item을 활성화 상태로 표시하면 true이다.
			bool Enabled = true;
			/// 구분선 항목이면 true이다.
			bool Separator = false;
		};

		/**
		 * @brief popup menu 표시 요청 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolPopupMenuRequest
		{
			/// 화면 좌표 X이다.
			int X = 0;
			/// 화면 좌표 Y이다.
			int Y = 0;
			/// 표시할 menu item 목록이다.
			std::vector<ToolPopupMenuItem> Items;
		};

		/**
		 * @brief popup menu 선택 결과 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolPopupMenuResult
		{
			/// 선택된 menu item id이다. 선택이 없으면 0이다.
			unsigned int SelectedId = 0;
		};

		/**
		 * @brief message box 표시 요청 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolMessageBoxRequest
		{
			/// message box 제목이다.
			String Title;
			/// message box 본문이다.
			String Message;
			/// Win32 MessageBox flag이다.
			unsigned int Flags = MB_OK;
		};

		/**
		 * @brief message box 결과 값이다.
		 * @ingroup Pipeline
		 */
		struct ToolMessageBoxResult
		{
			/// Win32 MessageBox 반환 값이다.
			int Result = 0;
		};

		/**
		 * @brief Tool editor가 shell UI 기능을 요청하기 위한 추상 service이다.
		 *
		 * 외부 애플리케이션은 이 interface를 구현해 파일 선택, 폴더 선택, 색상 선택,
		 * popup menu, message box 표시 방식을 host 환경에 맞게 대체할 수 있다.
		 */
		/**
		 * @brief Tool editor가 shell 상호작용에 사용하는 host 제공 UI service이다.
		 *
		 * Tool editor는 platform dialog를 직접 만들지 않는다. file/folder 선택, color picking,
		 * popup menu, message box를 이 interface로 요청하므로 embedding application이 modality,
		 * ownership, styling, test 동작을 제어할 수 있다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolUiService
		{
		public:
			using Self = ToolUiService;
			using Pointer = ToolUiServicePtr;

			/**
			 * @brief service 구현체를 해제한다.
			 */
			virtual ~ToolUiService() = default;

			/**
			 * @brief 파일 열기 대화상자를 표시한다.
			 * @param request 표시 옵션과 초기값.
			 * @param result 사용자가 선택한 파일 목록을 받을 결과 객체.
			 * @return 사용자가 선택을 완료하면 true.
			 */
			virtual bool showOpenFileDialog(const ToolOpenFileRequest& request, ToolOpenFileResult& result) = 0;

			/**
			 * @brief 폴더 선택 대화상자를 표시한다.
			 * @param request 표시 옵션과 초기 경로.
			 * @param result 선택된 폴더 경로를 받을 결과 객체.
			 * @return 사용자가 선택을 완료하면 true.
			 */
			virtual bool showFolderDialog(const ToolFolderRequest& request, ToolFolderResult& result) = 0;

			/**
			 * @brief 색상 선택 대화상자를 표시한다.
			 * @param request 초기 색상 값.
			 * @param result 선택된 색상을 받을 결과 객체.
			 * @return 사용자가 선택을 완료하면 true.
			 */
			virtual bool showColorPicker(const ToolColorPickerRequest& request, ToolColorPickerResult& result) = 0;

			/**
			 * @brief popup menu를 표시한다.
			 * @param request 위치와 item 목록.
			 * @param result 선택된 item id를 받을 결과 객체.
			 * @return menu 선택이 완료되면 true.
			 */
			virtual bool showPopupMenu(const ToolPopupMenuRequest& request, ToolPopupMenuResult& result) = 0;

			/**
			 * @brief message box를 표시한다.
			 * @param request 제목, 메시지, flag.
			 * @param result MessageBox 반환 값을 받을 결과 객체.
			 * @return message box 호출이 완료되면 true.
			 */
			virtual bool showMessageBox(const ToolMessageBoxRequest& request, ToolMessageBoxResult& result) = 0;
		};

		/**
		 * @brief Win32 기본 대화상자를 사용하는 ToolUiService 구현체이다.
		 *
		 * owner HWND를 기준으로 modal dialog와 popup menu를 표시하며, 외부 service를
		 * 주입하지 않은 ToolWorkspace의 기본 구현으로 사용할 수 있다.
		 */
		/**
		 * @brief 하나의 owner HWND를 사용하는 ToolUiService의 Win32 구현체이다.
		 *
		 * 기본 Windows dialog와 menu로 충분할 때 사용한다. 사용자 정의 host는 별도 shell이나 test harness로
		 * dialog를 routing하기 위해 자체 ToolUiService를 제공할 수 있다.
		 * @ingroup Pipeline
		 */
		class RIGELPIPELINEUI_API ToolDefaultUiService final : public ToolUiService
		{
		public:
			using Self = ToolDefaultUiService;
			using Pointer = ToolDefaultUiServicePtr;

			/**
			 * @brief owner HWND를 사용하는 기본 UI service를 생성한다.
			 * @param ownerHwnd modal dialog owner HWND.
			 * @return 생성된 ToolDefaultUiService.
			 */
			static ToolDefaultUiServicePtr New(HWND ownerHwnd);
			rgClassNameMacro(ToolDefaultUiService);

			/**
			 * @brief modal dialog owner HWND를 변경한다.
			 * @param ownerHwnd 새 owner HWND.
			 */
			void setOwnerHwnd(HWND ownerHwnd);

			/**
			 * @brief 현재 modal dialog owner HWND를 반환한다.
			 * @return owner HWND.
			 */
			HWND getOwnerHwnd() const;

			/**
			 * @brief Win32 파일 열기 대화상자를 표시한다.
			 * @param request 표시 옵션과 초기값.
			 * @param result 선택된 파일 목록을 받을 결과 객체.
			 * @return 선택 완료 시 true.
			 */
			bool showOpenFileDialog(const ToolOpenFileRequest& request, ToolOpenFileResult& result) override;

			/**
			 * @brief Win32 폴더 선택 대화상자를 표시한다.
			 * @param request 표시 옵션과 초기 경로.
			 * @param result 선택된 폴더 경로를 받을 결과 객체.
			 * @return 선택 완료 시 true.
			 */
			bool showFolderDialog(const ToolFolderRequest& request, ToolFolderResult& result) override;

			/**
			 * @brief Win32 색상 선택 대화상자를 표시한다.
			 * @param request 초기 색상 값.
			 * @param result 선택된 색상을 받을 결과 객체.
			 * @return 선택 완료 시 true.
			 */
			bool showColorPicker(const ToolColorPickerRequest& request, ToolColorPickerResult& result) override;

			/**
			 * @brief owner HWND 기준 popup menu를 표시한다.
			 * @param request 위치와 item 목록.
			 * @param result 선택된 item id를 받을 결과 객체.
			 * @return 선택 완료 시 true.
			 */
			bool showPopupMenu(const ToolPopupMenuRequest& request, ToolPopupMenuResult& result) override;

			/**
			 * @brief Win32 message box를 표시한다.
			 * @param request 제목, 메시지, flag.
			 * @param result MessageBox 반환 값을 받을 결과 객체.
			 * @return 호출 완료 시 true.
			 */
			bool showMessageBox(const ToolMessageBoxRequest& request, ToolMessageBoxResult& result) override;

		private:
			explicit ToolDefaultUiService(HWND ownerHwnd);

		private:
			HWND m_ownerHwnd;
		};
	}
}
