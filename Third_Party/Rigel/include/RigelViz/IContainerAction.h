#pragma once


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicObject);
		rgPointerDeclaration(GraphicCollection);
		rgPointerDeclaration(GraphicContainer);

		/// @ingroup VizEnum
		/// @brief `TraversalType` 열거형은 RigelViz 표시 동작에 사용하는 선택 값을 정의합니다.
		enum class TraversalType {Continue, Stop, StopOnlyCurrentNode};


		/// @ingroup VizClass
		/// @brief `IContainerAction` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class RIGELVIZ_API IContainerAction
		{
		public:
			/// @brief `IContainerAction` 객체를 생성합니다.
			IContainerAction() { m_filter = false; }
			/// @brief `IContainerAction` 객체가 보유한 리소스를 정리합니다.
			virtual ~IContainerAction() {}

			/// @brief `setFilterGroup` 값을 설정합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @param groupToProcess `groupToProcess` 인자를 전달합니다.
			void setFilterGroup(bool val, const String& groupToProcess) {
				m_filter = val;
				m_groupToProcess = groupToProcess;
			}

			/// @brief `filtering` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool filtering() const { return m_filter; }
			/// @brief `getGroupName` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			const String& getGroupName() const { return m_groupToProcess; }

			/// @brief `visit` 작업을 수행합니다.
			/// @param collIdx `collIdx` 인자를 전달합니다.
			/// @param coll `coll` 인자를 전달합니다.
			/// @param visitChildren `visitChildren` 인자를 전달합니다.
			/// @param reverseOrder `reverseOrder` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool visit(int collIdx, rg::viz::GraphicCollectionPtr coll, bool visitChildren, bool reverseOrder);
			/// @brief `visitGraphic` 작업을 수행합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param visitChildren `visitChildren` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool visitGraphic(rg::viz::GraphicObjectPtr g, bool visitChildren);

			/// @brief `OnPreContIteration` 작업을 수행합니다.
			/// @param GraphicContainer `GraphicContainer` 그래픽 객체 또는 annotation을 전달합니다.
			virtual void OnPreContIteration(GraphicContainer*) {}
			/// @brief `OnPostContIteration` 작업을 수행합니다.
			/// @param GraphicContainer `GraphicContainer` 그래픽 객체 또는 annotation을 전달합니다.
			virtual void OnPostContIteration(GraphicContainer*) {}

		private:
			virtual void OnPreGroupIteration(int collIdx, rg::viz::GraphicCollectionPtr coll) {}
			virtual void OnPostGroupIteration(int collIdx, rg::viz::GraphicCollectionPtr coll) {}
			virtual TraversalType internalVisitGraphic(rg::viz::GraphicObjectPtr g) = 0;

		private:
			bool m_filter;
			String m_groupToProcess;
		};

	}
}
