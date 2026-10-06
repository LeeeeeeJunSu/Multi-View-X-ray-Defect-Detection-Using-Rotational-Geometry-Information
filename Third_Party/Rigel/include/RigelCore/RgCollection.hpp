#pragma once
#include "RgException.h"

#include <algorithm>
#include <initializer_list>
#include <memory>
#include <ostream>
#include <utility>
#include <vector>


namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A collection for T
	///
	/// @tparam	T	Generic type parameter.

	template <typename T>
	class Collection : public Object
	{
	public:
		using Self = Collection;	///< The self

		using Pointer = std::shared_ptr<Collection>;	///< The pointer

		using iterator = typename std::vector<T>::iterator;	///< The iterator

		using const_iterator = typename std::vector<T>::const_iterator;	///< The constant iterator

		///-------------------------------------------------------------------------------------------------
		/// @brief	Create new object

		rgNewMacro(Self);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro

		rgClassNameMacro(Collection);

	public:

		/// @brief	Default constructor
		Collection() {	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	size	The size.

		explicit Collection(size_t size) { m_List.resize(size); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		Collection(const Collection& rhs) : m_List(rhs.m_List)
		{
			setName(rhs.getName());
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move constructor
		///
		/// @remark	The base rg::Object is neither copyable nor movable, so the base part is default
		/// 		constructed and the object name is transferred afterwards.
		/// @remark	After the move the source collection holds an empty item list. Its name stays
		/// 		valid but its value is unspecified.
		///
		/// @param	rhs	The right hand side.

		Collection(Collection&& rhs) noexcept : m_List(std::move(rhs.m_List))
		{
			m_name = std::move(rhs.m_name);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	list	The item list.

		Collection(std::initializer_list<T> list): m_List(list){
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	list	The item list.

		Collection(const std::vector<T>& list) : m_List(list)
		{
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor that takes over the given item list.
		///
		/// @param	list	The item list to move from.

		Collection(std::vector<T>&& list) noexcept : m_List(std::move(list))
		{
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		Collection& operator=(const Collection& rhs) {
			if (this == &rhs)
				return *this;
			m_List = rhs.m_List;
			setName(rhs.getName());
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Move assignment operator
		///
		/// @remark	After the move the source collection holds an empty item list. Its name stays
		/// 		valid but its value is unspecified. Self-move assignment leaves this object
		/// 		unchanged.
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A reference to this object.

		Collection& operator=(Collection&& rhs) noexcept
		{
			if (this == &rhs)
				return *this;
			m_List = std::move(rhs.m_List);
			m_name = std::move(rhs.m_name);
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		Collection& operator=(const std::vector<T>& rhs)
		{
			m_List.assign(rhs.begin(), rhs.end());
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const Collection& rhs) const
		{
			if (this == &rhs)
				return true;
			return m_List == rhs.m_List;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const Collection& rhs) const
		{
			if (this == &rhs)
				return false;
			return m_List != rhs.m_List;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const std::vector<T>& rhs) const{return m_List == rhs;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const std::vector<T>& rhs) const{return m_List != rhs;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Add the item collection in rhs to this object's collection
		///
		/// @remark	Appending a collection to itself is allowed and doubles the content.
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A reference to this object.

		Collection& operator+=(const Collection& rhs)
		{
			const size_t rhsSize = rhs.size();
			if (0 == rhsSize)
				return *this;

			m_List.reserve(m_List.size() + rhsSize);
			for (size_t i = 0; i < rhsSize; i++)
				m_List.push_back(rhs[i]);
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Add the item collection in rhs to this object's collection
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A reference to this object.

		Collection& operator+=(const std::vector<T>& rhs)
		{
			if (rhs.empty())
				return *this;
			m_List.insert(m_List.end(), rhs.begin(), rhs.end());
			return *this;
		}


		/// @brief	Destructor
		virtual ~Collection(void)
		{
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator to the first item
		///
		/// @return	An iterator.

		inline iterator begin() { return m_List.begin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator to the first item
		///
		/// @return	A constant iterator.

		inline const_iterator begin() const { return m_List.begin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator past the last item
		///
		/// @return	An iterator.

		inline iterator end() { return m_List.end(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator past the last item
		///
		/// @return	A constant iterator.

		inline const_iterator end() const { return m_List.end(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator to the first item
		///
		/// @return	A constant iterator.

		inline const_iterator cbegin() const { return m_List.cbegin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator past the last item
		///
		/// @return	A constant iterator.

		inline const_iterator cend() const { return m_List.cend(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the capacity
		///
		/// @return	A size_t.

		inline size_t capacity() const
		{
			return m_List.capacity();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.

		inline size_t size() const
		{
			return m_List.size();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests whether an object is an empty object.
		///
		/// @return	True if it is empty, false if it is not.

		inline bool empty() const
		{
			return m_List.empty();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Clears this object to its blank/initial state
		///
		/// @remark	The reserved capacity is kept. Use shrinkToFit() to release the memory.

		inline virtual void clear()
		{
			m_List.clear();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Requests the removal of the unused capacity

		inline void shrinkToFit()
		{
			m_List.shrink_to_fit();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds val to collection of this object
		///
		/// @remark	add() is overloaded for lvalue and rvalue arguments. A derived class that customizes
		/// 		add() must override both overloads, otherwise one of them stays as the base behavior.
		///
		/// @param	val	The Value to add.

		virtual void add(const T& val)
		{
			m_List.push_back(val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds val to collection of this object by taking it over
		///
		/// @remark	add() is overloaded for lvalue and rvalue arguments. A derived class that customizes
		/// 		add() must override both overloads, otherwise one of them stays as the base behavior.
		///
		/// @param	val	The Value to add.

		virtual void add(T&& val)
		{
			m_List.push_back(std::move(val));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds a list to collection of this object
		///
		/// @param	list	The list.

		virtual void addList(std::initializer_list<T> list)
		{
			m_List.insert(m_List.end(), list.begin() , list.end());
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds a list to collection of this object
		///
		/// @remark	The given list must not alias the internal list of this object.
		///
		/// @param	list	The list.

		virtual void addList(const std::vector<T>& list)
		{
			m_List.insert(m_List.end(), list.begin(), list.end());
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inserts a new item at the idx position of the collection.
		///
		/// @remark	idx == size() is allowed and appends the item, so the valid range is [0, size()].
		/// 		Note that removeAt() uses the narrower range [0, size()).
		///
		/// @exception	rg::OutOfRange	Thrown when idx is greater than size().
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value.

		virtual void insert(size_t idx, const T& val)
		{
			if ( idx > size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			m_List.insert(m_List.begin() + static_cast<typename std::vector<T>::difference_type>(idx), val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes at described by idx
		///
		/// @remark	The valid range is [0, size()), which is narrower than the range of insert().
		///
		/// @exception	rg::OutOfRange	Thrown when idx is greater than or equal to size().
		///
		/// @param	idx	Zero-based index of the.

		virtual void removeAt(size_t idx)
		{
			if (idx >= size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));

			m_List.erase(m_List.begin() + static_cast<typename std::vector<T>::difference_type>(idx));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes the given val
		///
		/// @param	val	The Value to remove.

		virtual void remove(const T& val)
		{
			m_List.erase(std::remove(m_List.begin(), m_List.end(), val), m_List.end());
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given val
		///
		/// @param	val	The const T&amp; to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		bool contains(const T&val) const
		{
			return m_List.end() != std::find(m_List.begin(), m_List.end(), val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets an item
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The item.

		inline T& getItem(size_t idx)
		{
			if (idx >= size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_List[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets an item
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The item.

		inline const T& getItem(size_t idx) const
		{
			if (idx >= size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_List[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Finds the item with the given value in the collection and returns its index.
		/// 		If the item cannot be found, -1 is returned.
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The index of.

		inline int getIndexOf(const T& rhs) const
		{
			for (size_t i = 0; i < m_List.size(); i++)
				if (m_List[i] == rhs)
					return (int)i;
			return -1;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		inline T& operator[] (size_t idx)
		{
			if (idx >= size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_List[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		inline const T& operator[] (size_t idx) const
		{
			if (idx >= size())
				rgExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_List[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Resizes the collection to the given size
		///
		/// @param	val	The value.

		virtual void resize(size_t val)
		{
			m_List.resize(val);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		inline T* getDataPtr()
		{
			return m_List.empty() ? nullptr : m_List.data();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets data pointer
		///
		/// @return	Null if it fails, else the data pointer.

		inline const T* getDataPtr() const
		{
			return m_List.empty() ? nullptr : m_List.data();
		}


		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Support serialization

		template <typename Archive>
		void load(Archive& archive, const uint version)
		{
			archive(rgMakeNvp2("Name", m_name));
			archive(rgMakeNvp2("DataList", m_List));
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Support serialization
		///

		template <typename Archive>
		void save(Archive& archive, const uint version) const
		{
			archive(rgMakeNvp2("Name", m_name));
			archive(rgMakeNvp2("DataList", m_List));
		}

	protected:
		std::vector<T>	m_List; ///< The list
	};


	template <typename T>
	std::ostream& operator<<(std::ostream& os, const Collection<T>& val)
	{
		os << "[";
		for (size_t i = 0; i < val.size(); i++) {
			if (0 < i)
				os << ", ";
			os << val[i];
		}
		os << "]";
		return os;
	}


	template <typename T>
	std::wostream& operator<<(std::wostream& os, const Collection<T>& val)
	{
		os << L"[";
		for (size_t i = 0; i < val.size(); i++) {
			if (0 < i)
				os << L", ";
			os << val[i];
		}
		os << L"]";
		return os;
	}

}
