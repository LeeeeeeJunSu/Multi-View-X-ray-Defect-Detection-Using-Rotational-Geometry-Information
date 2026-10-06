#pragma once
#include "RigelCore/RgCommand.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageDisplay);
	}
}




namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ProcessImageCommand);


		/// @ingroup VizClass
		/// @brief `ProcessImageCommand` 클래스는 표시 객체 변경을 명령 단위로 캡슐화하는 클래스입니다.
		/// @details
		/// 그래픽 추가, 이동, 삭제, 크기 변경 같은 조작을 실행과 되돌리기 흐름에서 재사용할 수 있도록 저장합니다.
		class RIGELVIZ_API ProcessImageCommand : public Command
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = ProcessImageCommand;
			rgNewMacro(Self);
			rgClassNameMacro(ProcessImageCommand);


		public:
			/// @brief `ProcessImageCommand` 객체를 생성합니다.
			ProcessImageCommand();

			/// @brief `ProcessImageCommand` 객체가 보유한 리소스를 정리합니다.
			virtual ~ProcessImageCommand();

		public:
			/// @brief `setParameter` 값을 설정합니다.
			/// @param display `display` 렌더링 또는 표시 객체를 전달합니다.
			/// @param img `img` 인자를 전달합니다.
			void setParameter(viz::ImageDisplay* display, const BufferedImage2Ptr img);

			/// @brief `setGraphicsUnchangedInRootCoord` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setGraphicsUnchangedInRootCoord(bool val);

			/// @brief `canUndo` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool canUndo() const { return false; }

		private:
			void executeImpl();

			void undoImpl() {}

		private:
			bool m_graphicsUnchangedInRootCoord;
			BufferedImage2Ptr m_image;
			viz::ImageDisplay* m_display;
		};
	}
}
