#pragma once
#include "RgGraphicObject.h"




namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(GraphicCollection);
		/// @ingroup VizClass
		/// @brief `GraphicCollection` 클래스는 ImageDisplay 위에 표시되는 그래픽 객체 또는 측정 annotation을 표현하는 클래스입니다.
		/// @details
		/// 좌표, 스타일, 선택 상태, 그리기 동작을 보관하여 영상 위의 ROI, 도형, 측정 결과를 일관된 방식으로 렌더링합니다.
		class RIGELVIZ_API GraphicCollection : public Object
		{
		public:
			/// @brief `InsertedItemsEvent` 값을 저장합니다.
			RgSignal<void(const std::vector<GraphicObjectPtr>&)> InsertedItemsEvent;
			/// @brief `RemovingItemsEvent` 값을 저장합니다.
			RgSignal<void(const std::vector<GraphicObjectPtr>&)> RemovingItemsEvent;
			/// @brief `ClearingEvent` 값을 저장합니다.
			RgSignal<void()> ClearingEvent;

		public:
			/// @brief `Self` 타입 별칭입니다.
			using Self = GraphicCollection;
			/// @brief `Pointer` 타입 별칭입니다.
			using Pointer = GraphicCollectionPtr;


			/// @brief `New` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicCollectionPtr New();


			/// @brief `New` 작업을 수행합니다.
			/// @param list `list` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicCollectionPtr New(std::initializer_list<GraphicObjectPtr> list);


			/// @brief `New` 작업을 수행합니다.
			/// @param list `list` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			static GraphicCollectionPtr New(const std::vector<GraphicObjectPtr>& list);

		public:


			rgClassNameMacro(GraphicCollection);

			/// @brief `GraphicCollection` 객체가 보유한 리소스를 정리합니다.
			virtual ~GraphicCollection(void);

		public:


			/// @brief `copy` 작업을 수행합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicCollectionPtr copy() const;


			/// @brief `copyOf` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			void copyOf(const GraphicCollection* rhs);


			/// @brief `equals` 작업을 수행합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool equals(const GraphicCollection* rhs) const;

		public:


			/// @brief `capacity` 작업을 수행합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t capacity() const;


			/// @brief `size` 값을 반환합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			size_t size() const;


			/// @brief `empty` 작업을 수행합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool empty() const;

		public:


			/// @brief `contains` 조건의 만족 여부를 반환합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool contains(const GraphicObjectPtr& val) const;


			/// @brief `getItem` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			GraphicObjectPtr getItem(size_t idx);


			/// @brief `getItem` 값을 반환합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @return 요청한 객체 포인터를 반환합니다.
			const GraphicObjectPtr getItem(size_t idx) const;


			/// @brief `getIndexOf` 값을 반환합니다.
			/// @param rhs `rhs` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int getIndexOf(const GraphicObjectPtr& rhs) const;


			inline operator const std::vector<GraphicObjectPtr>&() const { return m_List; }

		public:


			/// @brief `add` 대상 객체를 추가합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void add(const GraphicObjectPtr& val);


			/// @brief `addList` 대상 객체를 추가합니다.
			/// @param list `list` 인자를 전달합니다.
			virtual void addList(std::initializer_list<GraphicObjectPtr> list);


			/// @brief `addList` 대상 객체를 추가합니다.
			/// @param list `list` 인자를 전달합니다.
			virtual void addList(const std::vector<GraphicObjectPtr>& list);


			/// @brief `addList` 대상 객체를 추가합니다.
			/// @param list `list` 인자를 전달합니다.
			virtual void addList(const GraphicCollectionPtr list);


			/// @brief `insert` 작업을 수행합니다.
			/// @param idx `idx` 인자를 전달합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			virtual bool insert(int idx, GraphicObjectPtr val);


			/// @brief `remove` 대상 객체를 제거합니다.
			/// @param val `val` 설정하거나 사용할 값을 전달합니다.
			virtual void remove(const GraphicObjectPtr& val);


			/// @brief `removeAt` 대상 객체를 제거합니다.
			/// @param idx `idx` 인자를 전달합니다.
			virtual void removeAt(int idx);


			/// @brief `removeList` 대상 객체를 제거합니다.
			/// @param list `list` 인자를 전달합니다.
			virtual void removeList(const std::vector<GraphicObjectPtr>& list);

			/// @brief `removeIf` 대상 객체를 제거합니다.
			/// @param pred `pred` 인자를 전달합니다.
			template <typename Predicate>


			inline void removeIf(const Predicate& pred)	{
				for (auto item : m_List)
					if (pred(item))
						item->setOwner(nullptr);
				m_List.erase(std::remove_if(m_List.begin(), m_List.end(), pred), m_List.end());
				modified();
			}
			/// @brief `clear` 상태나 collection을 초기화합니다.
			inline virtual void clear();


		private:
			friend class cereal::access;


			template <typename OutputArchive>
			void save(OutputArchive& archive, const uint version) const;


			template <typename InputArchive>
			void load(InputArchive& archive, const uint version);


			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			GraphicCollection();

		public:
			/// @brief `m_List` 값을 저장합니다.
			std::vector<GraphicObjectPtr>	m_List;
		};
	}
}

rgRegisterSerializableClass(rg::viz::GraphicCollection, rg::Object, 0);
