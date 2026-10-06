#pragma once
#include "RigelCore/RgCommand.h"



namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicObject);
	}
}



namespace rg
{
	namespace internals
	{
		rgPointerDeclaration(ResizeGraphicCommand);

		/// @ingroup VizClass
		/// @brief `ResizeGraphicCommand` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API ResizeGraphicCommand : public Command
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = ResizeGraphicCommand;
			rgNewMacro(Self);
			rgClassNameMacro(ResizeGraphicCommand);

		public:
			/// @brief `ResizeGraphicCommand` 객체를 생성합니다.
			ResizeGraphicCommand();
			/// @brief `ResizeGraphicCommand` 객체가 보유한 리소스를 정리합니다.
			virtual ~ResizeGraphicCommand();

		public:
			/// @brief `setParameter` 값을 설정합니다.
			/// @param obj `obj` 인자를 전달합니다.
			/// @param HandleID `HandleID` 인자를 전달합니다.
			void setParameter(viz::GraphicObjectPtr obj, int HandleID);

			/// @brief `canUndo` 조건의 만족 여부를 반환합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool canUndo() const override;

		public:
			/// @brief `setStartPosition` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setStartPosition(const RgPoint2f& val) { m_startPosition = val; }
			/// @brief `setEndPosition` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setEndPosition(const RgPoint2f& val) { m_endPosition = val; }

		private:
			void executeImpl();
			void undoImpl();

		private:
			viz::GraphicObjectPtr m_graphic;
			RgPoint2f m_startPosition;
			RgPoint2f m_endPosition;
			int m_handleId;
		};
	}
}
