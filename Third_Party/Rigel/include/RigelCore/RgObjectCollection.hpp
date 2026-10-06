///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgObjectCollection.hpp

#ifndef __RIGEL_CORE_OBJECT_COLLECTION_HPP__
#define __RIGEL_CORE_OBJECT_COLLECTION_HPP__

#include <algorithm>
#include <cstddef>
#include <memory>
#include <vector>



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	Collection of Rigel objects.
	///
	/// @tparam	TObject	Type of the object.

	template <typename TObject>
	class ObjectCollection
	{
	public:
		using Pointer = std::shared_ptr<ObjectCollection>;  ///< The pointer

		using TObjectPtr = typename TObject::Pointer;   ///< The object pointer

		using Container = std::vector<TObjectPtr>;  ///< The underlying container

		using iterator = typename Container::iterator;  ///< The iterator

		using const_iterator = typename Container::const_iterator;  ///< The constant iterator

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	New macro
		rgNewMacro(ObjectCollection);

	public:
		/// @brief	Default constructor
		ObjectCollection() {}


		/// @brief	Destructor
		virtual ~ObjectCollection() {}

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets an object
		///
		/// The returned reference may be invalidated by any operation that modifies the collection
		/// (add, insert, remove, removeAt, clear); copy it before modifying the collection.
		///
		/// @exception	rg::OutOfRange	Thrown when idx is not less than the element count.
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The object.

		inline const TObjectPtr& getObject(size_t idx) const
		{
			if (idx >= m_objects.size())	rgGenericExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_objects[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets an object
		///
		/// @exception	rg::OutOfRange	Thrown when idx is not less than the element count.
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The object.

		inline TObjectPtr getObject(size_t idx)
		{
			if (idx >= m_objects.size())	rgGenericExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			return m_objects[idx];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an object
		///
		/// @exception	rg::OutOfRange	Thrown when idx is not less than the element count.
		///
		/// @param	idx	Zero-based index of the.
		/// @param	val	The value.

		inline void setObject(size_t idx, const TObjectPtr& val)
		{
			if (idx >= m_objects.size())	rgGenericExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			m_objects[idx] = val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the count
		///
		/// @return	The count.

		inline size_t getCount() const { return m_objects.size(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.

		inline size_t size() const { return m_objects.size(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this collection has no element
		///
		/// @return	True if the collection is empty, false if not.

		inline bool empty() const { return m_objects.empty(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator to the first element
		///
		/// @return	An iterator to the first element.

		inline iterator begin() { return m_objects.begin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the iterator past the last element
		///
		/// @return	An iterator past the last element.

		inline iterator end() { return m_objects.end(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator to the first element
		///
		/// @return	A constant iterator to the first element.

		inline const_iterator begin() const { return m_objects.begin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator past the last element
		///
		/// @return	A constant iterator past the last element.

		inline const_iterator end() const { return m_objects.end(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator to the first element
		///
		/// @return	A constant iterator to the first element.

		inline const_iterator cbegin() const { return m_objects.cbegin(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the constant iterator past the last element
		///
		/// @return	A constant iterator past the last element.

		inline const_iterator cend() const { return m_objects.cend(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds val
		///
		/// @param	val	The Value to add.

		inline void add(const TObjectPtr& val) { m_objects.push_back(val); }

		/// @brief	Clears this object to its blank/initial state
		inline void clear() { m_objects.clear(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object contains the given val
		///
		/// @param	val	The TObjectPtr to test for containment.
		///
		/// @return	True if the object is in this collection, false if not.

		inline bool contains(const TObjectPtr& val) const { return m_objects.end() != std::find(m_objects.begin(), m_objects.end(), val); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes the element at the given index
		///
		/// Only the single element at idx is removed, even when the same object is stored more than once.
		///
		/// @exception	rg::OutOfRange	Thrown when idx is not less than the element count.
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	Always true; an out-of-range idx throws instead of returning false.

		inline bool removeAt(size_t idx) {
			if (idx >= getCount())	rgGenericExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			m_objects.erase(m_objects.begin() + idx);
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Removes every element that matches the given val
		///
		/// All elements equal to val are removed and the order of the remaining elements is preserved.
		///
		/// @param	val	The Value to remove.
		///
		/// @return	True if at least one element was removed, false if not.

		inline bool remove(const TObjectPtr& val) {
			auto it = std::remove(m_objects.begin(), m_objects.end(), val);
			if (m_objects.end() == it)	return false;
			m_objects.erase(it, m_objects.end());
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inserts
		///
		/// idx may be equal to the element count, which appends val to the end of the collection.
		///
		/// @exception	rg::OutOfRange	Thrown when idx is greater than the element count.
		///
		/// @param	idx			  	Zero-based index of the.
		/// @param	val			  	The value.
		/// @param	allowDuplicate	(Optional) True to allow, false to deny duplicate.
		///
		/// @return	True if it succeeds, false if it fails.

		inline bool insert(size_t idx, const TObjectPtr& val, bool allowDuplicate = true)
		{
			if (idx > getCount())
				rgGenericExceptionMacro(rg::OutOfRange, rgGetString(L"CollIdxOutOfRange"));
			if (false == allowDuplicate && true == contains(val))
				return false;
			m_objects.insert(m_objects.begin() + idx, val);
			return true;
		}

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	rhs	The right hand side.

		ObjectCollection(const ObjectCollection& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		ObjectCollection& operator=(const ObjectCollection& rhs) = delete;

	private:
		Container m_objects;  ///< The objects
	};
}


#endif
