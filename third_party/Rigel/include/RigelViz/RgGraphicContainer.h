
#pragma once
#include <shared_mutex>
#include "RgGraphicObject.h"
#include "RgGraphicCollection.h"
#include "IContainerAction.h"





namespace rg
{
	namespace viz
	{

		rgPointerDeclaration(GraphicContainer);
		/// @ingroup VizClass
		/// @brief `GraphicContainer` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicContainer : public Object
		{
		public:
			/// @brief `InsertedItemsEvent` 값을 저장합니다.
			RgSignal<void(std::vector<GraphicObjectPtr>&, const String& groupName)> InsertedItemsEvent;
			/// @brief `RemovingItemsEvent` 값을 저장합니다.
			RgSignal<void(std::vector<GraphicObjectPtr>&)> RemovingItemsEvent;
			/// @brief `ClearingEvent` 값을 저장합니다.
			RgSignal<void()> ClearingEvent;

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicContainer;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicContainerPtr;


			rgClassNameMacro(GraphicContainer);


			rgNewMacro(GraphicContainer);

		public:

			/// @brief `GraphicContainer` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicContainer();

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicContainerPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicContainer* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicContainer* rhs) const;


			/// @brief `getModifiedTime` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			ModifiedTimeType getModifiedTime() const override;

		public:


			/// @brief `numOfGroups` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t numOfGroups() const;


			/// @brief `getGroup` 값을 반환합니다.
			/// @param i `i` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const GraphicCollectionPtr getGroup(size_t i) const;


			/// @brief `getGroup` 값을 반환합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			/// @param createIfNotExist `createIfNotExist` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const GraphicCollectionPtr getGroup(const String& groupName, bool createIfNotExist = false);


			/// @brief `removeGroup` 대상 객체를 제거합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void removeGroup(const String& groupName);


			/// @brief `containGroup` 작업을 수행합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool containGroup(const String& groupName) const;

			/// @brief `clear` 상태나 collection을 초기화합니다.
			void clear();

		public:


			/// @brief `size` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t size() const;


			/// @brief `contains` 조건의 만족 여부를 반환합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool contains(GraphicObjectPtr g) const;


			/// @brief `getIndexOf` 값을 반환합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int  getIndexOf(GraphicObjectPtr g) const;


			/// @brief `add` 대상 객체를 추가합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void add(GraphicObjectPtr g, const String& groupName);


			/// @brief `addList` 대상 객체를 추가합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void addList(GraphicCollectionPtr g, const String& groupName);


			/// @brief `addList` 대상 객체를 추가합니다.
			/// @param g `g` 인자를 전달합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void addList(std::vector<GraphicObjectPtr>& g, const String& groupName);


			/// @brief `remove` 대상 객체를 제거합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void remove(GraphicObjectPtr val, const String& groupName = L"");


			/// @brief `removeAt` 대상 객체를 제거합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr removeAt(size_t idx);


			/// @brief `removeList` 대상 객체를 제거합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @param groupName `groupName` 인자를 전달합니다.
			void removeList(std::vector<GraphicObjectPtr>& val, const String& groupName = L"");


			/// @brief `getItem` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getItem(size_t idx);


			/// @brief `getItem` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectConstPtr getItem(size_t idx) const;


			/// @brief `visit` 작업을 수행합니다.
			/// @param visitor `visitor` 인자를 전달합니다.
			/// @param visitChildren `visitChildren` 인자를 전달합니다.
			/// @param reverseOrder `reverseOrder` 인자를 전달합니다.
			void visit(IContainerAction* visitor, bool visitChildren, bool reverseOrder = false);

		public:


			/// @brief `getInternalLock` 값을 반환합니다.
			/// @return 요청한 객체 참조를 반환합니다.
			std::shared_mutex& getInternalLock();

		protected:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			GraphicContainer();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicContainer, rg::Object, 0);
