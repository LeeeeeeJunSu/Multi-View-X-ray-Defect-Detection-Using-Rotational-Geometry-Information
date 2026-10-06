#pragma once
#include "RigelCore/RgArrayMap.hpp"
#include "RgFont.h"
#include "RgLineStyle.h"



namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(DrawTextCommand);
		rgPointerDeclaration(DrawPrimitivesCommand);
		rgPointerDeclaration(DrawCommandCollection);

		/// @ingroup VizClass
		/// @brief `DrawSlotEntry` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		struct DrawSlotEntry
		{
			/// @brief `type` 값을 저장합니다.
			PrimitiveTypes type;
			/// @brief `instanceIndex` 값을 저장합니다.
			uint32_t instanceIndex;
		};

		/// @ingroup VizClass
		/// @brief `GraphicObject` 클래스의 전방 선언입니다.
		class GraphicObject;

		/// @ingroup VizClass
		/// @brief `DrawNodeSlot` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		struct DrawNodeSlot
		{
			/// @brief `node` 값을 저장합니다.
			GraphicObject* node = nullptr;
			/// @brief `spaceName` 값을 저장합니다.
			rg::String spaceName;
			/// @brief `entries` 값을 저장합니다.
			std::vector<DrawSlotEntry> entries;
		};

		/// @ingroup VizClass
		/// @brief `DrawCommandCollection` 클래스는 표시 객체 변경을 명령 단위로 캡슐화하는 클래스입니다.
		/// @details
		/// 그래픽 추가, 이동, 삭제, 크기 변경 같은 조작을 실행과 되돌리기 흐름에서 재사용할 수 있도록 저장합니다.
		class RIGELVIZ_API DrawCommandCollection : public Object
		{
		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = DrawCommandCollection;

			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = DrawCommandCollectionPtr;

			rgNewMacro(Self);

			rgClassNameMacro(DrawCommandCollection);

		public:
			/// @brief `numOfGraphicCommands` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfGraphicCommands() const;

			/// @brief `numOfTextCommands` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfTextCommands() const;

			/// @brief `addGraphic` 대상 객체를 추가합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param clr `clr` 인자를 전달합니다.
			/// @param style `style` 인자를 전달합니다.
			/// @param vertices `vertices` 인자를 전달합니다.
			/// @param numVertices `numVertices` 인자를 전달합니다.
			/// @param depth `depth` 인자를 전달합니다.
			void addGraphic(PrimitiveTypes type, rgba clr, const LineStyle& style, const RgPoint2f* vertices, size_t numVertices, float depth);

			/// @brief `addGraphic` 대상 객체를 추가합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param clr `clr` 인자를 전달합니다.
			/// @param style `style` 인자를 전달합니다.
			/// @param vertices `vertices` 인자를 전달합니다.
			/// @param depth `depth` 인자를 전달합니다.
			void addGraphic(PrimitiveTypes type, rgba clr, const LineStyle& style, const std::vector<RgPoint2f>& vertices, float depth);

			/// @brief `setDeviceScale` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			void setDeviceScale(float val) { m_deviceScale = val; }
			/// @brief `getDeviceScale` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float getDeviceScale() const { return m_deviceScale; }

			/// @brief `addGraphic` 대상 객체를 추가합니다.
			/// @param type `type` 인자를 전달합니다.
			/// @param clr `clr` 인자를 전달합니다.
			/// @param style `style` 인자를 전달합니다.
			/// @param vertices `vertices` 인자를 전달합니다.
			/// @param texCoords `texCoords` 좌표 값을 전달합니다.
			/// @param numVertices `numVertices` 인자를 전달합니다.
			/// @param texture `texture` 인자를 전달합니다.
			/// @param depth `depth` 인자를 전달합니다.
			void addGraphic(PrimitiveTypes type, rgba clr, const LineStyle& style, const RgPoint2f* vertices, const float2* texCoords, size_t numVertices, RgImage2rgbaPtr texture, float depth);

			/// @brief `measureText` 작업을 수행합니다.
			/// @param font `font` 인자를 전달합니다.
			/// @param str `str` 인자를 전달합니다.
			/// @param position `position` 좌표 값을 전달합니다.
			/// @param just `just` 인자를 전달합니다.
			/// @param va `va` 인자를 전달합니다.
			/// @param verticalFlip `verticalFlip` 인자를 전달합니다.
			/// @param lineSpacingRatio `lineSpacingRatio` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f measureText(const viz::Font& font, const String& str, const RgPoint2f& position, viz::Justification just, viz::VerticalAlign va, bool verticalFlip = false, float lineSpacingRatio = 1.0f);

			/// @brief `addText` 대상 객체를 추가합니다.
			/// @param font `font` 인자를 전달합니다.
			/// @param clr `clr` 인자를 전달합니다.
			/// @param str `str` 인자를 전달합니다.
			/// @param position `position` 좌표 값을 전달합니다.
			/// @param z `z` 인자를 전달합니다.
			/// @param just `just` 인자를 전달합니다.
			/// @param va `va` 인자를 전달합니다.
			/// @param verticalFlip `verticalFlip` 인자를 전달합니다.
			/// @param lineSpacingRatio `lineSpacingRatio` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgBox2f addText(const viz::Font& font, rgba clr, const String& str, const RgPoint2f& position, float z, viz::Justification just, viz::VerticalAlign va, bool verticalFlip = false, float lineSpacingRatio = 1.0f);

			/// @brief `getDrawPrimitivesCommand` 값을 반환합니다.
			/// @param prims `prims` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			DrawPrimitivesCommandPtr getDrawPrimitivesCommand(PrimitiveTypes prims) const;

			/// @brief `getDrawTextCommand` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			DrawTextCommandPtr getDrawTextCommand(size_t idx) const;

			/// @brief `setCurrentPickId` 값을 설정합니다.
			/// @param id `id` 인자를 전달합니다.
			void setCurrentPickId(uint32_t id) { m_currentPickId = id; }

		public:
			/// @brief `beginObjectRecord` 작업을 수행합니다.
			/// @param out `out` 인자를 전달합니다.
			void beginObjectRecord(std::vector<DrawSlotEntry>& out);
			/// @brief `endObjectRecord` 작업을 수행합니다.
			void endObjectRecord();

			/// @brief `beginObjectUpdate` 작업을 수행합니다.
			/// @param entries `entries` 인자를 전달합니다.
			void beginObjectUpdate(const std::vector<DrawSlotEntry>& entries);
			/// @brief `endObjectUpdate` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool endObjectUpdate();

		public:
			/// @brief `DrawCommandCollection` 객체가 보유한 리소스를 정리합니다.
			virtual ~DrawCommandCollection();

		private:
			DrawCommandCollection();

		private:
			std::vector<DrawPrimitivesCommandPtr> m_drawPrimitivesSlot;
			uint32_t m_currentPickId = 0;
			float m_deviceScale = 1.0f;
			rg::ArrayMap<viz::Font, DrawTextCommandPtr> m_drawTexts;

			std::vector<DrawSlotEntry>* m_recordTarget = nullptr;
			const std::vector<DrawSlotEntry>* m_updateEntries = nullptr;
			size_t m_updateCursor = 0;
			bool m_updateFailed = false;
		};
	}
}
