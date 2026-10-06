#pragma once
#include "RigelCore/RgCommand.h"



namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(ImageDisplay);
		rgPointerDeclaration(GraphicContainer);
	}
}



namespace rg
{
	namespace internals
	{
		rgPointerDeclaration(MoveGraphicCommand);

		/// @ingroup VizClass
		/// @brief `MoveGraphicCommand` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API MoveGraphicCommand : public Command
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = MoveGraphicCommand;
			rgNewMacro(Self);
			rgClassNameMacro(MoveGraphicCommand);

		public:
			/// @brief `MoveGraphicCommand` 객체를 생성합니다.
			MoveGraphicCommand();
			/// @brief `MoveGraphicCommand` 객체가 보유한 리소스를 정리합니다.
			virtual ~MoveGraphicCommand();

		public:
			/// @brief `setParameter` 값을 설정합니다.
			/// @param objs `objs` 인자를 전달합니다.
			/// @param deltaList `deltaList` 인자를 전달합니다.
			/// @param executed `executed` 인자를 전달합니다.
			void setParameter(viz::GraphicContainerPtr objs, std::vector<RgVec2f>& deltaList, bool executed);

			/// @brief `canUndo` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool canUndo() const override;

		private:
			void executeImpl();
			void undoImpl();

		private:
			viz::GraphicContainerPtr m_objects;
			std::vector<RgVec2f> m_deltaList;
			bool m_executed;
		};
	}
}
