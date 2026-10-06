///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgArrayMap.hpp

#ifndef __RG_ARRAY_MAP_H__
#define __RG_ARRAY_MAP_H__


#include <stddef.h>
#include <algorithm>
// ArrayMap itself no longer needs a mutex policy, but many consumers rely on the
// transitive include of RgThreadSync.h through this header. Keep it for source compatibility.
#include "RgThreadSync.h"
// cereal include 앞에 필수 - nvcc EDG 제약(RgCerealStaticObjectImport.h 주석 참조)
#include "RgCerealStaticObjectImport.h"
#include "cereal/types/map.hpp"
#include "cereal/types/vector.hpp"




namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	An array map.
	///
	/// Keys and values are kept in two parallel arrays, so both keyAt() and valueAt() are O(1).
	/// The key-to-index map is used for key lookup only.
	///
	/// @tparam	KEY		 	Type of the key.
	/// @tparam	VALUE	 	Type of the value.

	template<typename KEY, typename VALUE>
	class ArrayMap
	{
	public:
		/// @brief	Defines an alias representing the self
		typedef ArrayMap Self;

		///-------------------------------------------------------------------------------------------------
		/// @brief	rgClassNameMacro
		rgClassNameMacro(ArrayMap);

	public:
		/// @brief	default constructor
		ArrayMap(){}

		///-------------------------------------------------------------------------------------------------
		/// @brief	copy constructor (truncates to actual size)
		///
		/// @param	rhs	The right hand side.

		ArrayMap(const ArrayMap& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	move constructor (same capacity and size)
		///
		/// @param        	rhs	The right hand side.

		ArrayMap(ArrayMap&& rhs) noexcept;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	copy-assignment operator (truncates to actual size)
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A reference to this object.

		ArrayMap& operator=(const ArrayMap& rhs);

		///-------------------------------------------------------------------------------------------------
		/// @brief	move-assignment operator (same capacity and size)
		///
		/// @param        	rhs	The right hand side.
		///
		/// @return	A reference to this object.

		ArrayMap& operator=(ArrayMap&& rhs) noexcept;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if this const ArrayMap&amp; is considered equal to another
		///
		/// @param	rhs	The constant array map&amp; to compare to this object.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(const ArrayMap& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const ArrayMap& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const ArrayMap& rhs) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	get number of elements in array
		///
		/// @return	A size_t.

		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is empty
		///
		/// @return	True if it succeeds, false if it fails.

		bool empty() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	get capacity of array
		///
		/// @return	A size_t.

		size_t capacity() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	test if an key exists
		///
		/// @param	key	The key.
		///
		/// @return	True if it succeeds, false if it fails.

		bool containsKey(const KEY& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	test if an value exists
		///
		/// @param	value	The value.
		///
		/// @return	True if it succeeds, false if it fails.

		bool containsValue(const VALUE& value) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	read/write access single element by key
		///
		/// @param	key	The key.
		///
		/// @exception	rg::InvalidArgument	Thrown when the key does not exist.
		///
		/// @return	The indexed value.

		VALUE& operator[](const KEY& key);

		///-------------------------------------------------------------------------------------------------
		/// @brief	read-only access single element by key
		///
		/// @param	key	The key.
		///
		/// @exception	rg::InvalidArgument	Thrown when the key does not exist.
		///
		/// @return	The indexed value.

		const VALUE& operator[](const KEY& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	find the value of the given key
		///
		/// @param	key	The key.
		///
		/// @return	A pointer to the value, or nullptr if the key does not exist.

		VALUE* find(const KEY& key);

		///-------------------------------------------------------------------------------------------------
		/// @brief	find the value of the given key
		///
		/// @param	key	The key.
		///
		/// @return	A pointer to the const value, or nullptr if the key does not exist.

		const VALUE* find(const KEY& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	increase capacity so that the container can hold numElements elements without
		/// 		reallocation. Does nothing when the current capacity is already large enough.
		///
		/// @param	numElements	Total number of elements to reserve room for.

		void reserve(size_t numElements);
		/// @brief	clear the array (deletes elements, keeps capacity)
		void clear();

		///-------------------------------------------------------------------------------------------------
		/// @brief	add-copy new element. When the key already exists, only the value is replaced.
		///
		/// @param	key  	The key.
		/// @param	value	The value.

		void add(const KEY& key, const VALUE& value);

 		///-------------------------------------------------------------------------------------------------
 		/// @brief	add-move element. When the key already exists, only the value is replaced.
 		///
 		/// @param        	key  	The key.
 		/// @param        	value	The value.

 		void add(KEY&& key, VALUE&& value);

		///-------------------------------------------------------------------------------------------------
		/// @brief	find value index
		///
		/// @param	key	The key.
		///
		/// @exception	rg::OutOfRange	Thrown when the key does not exist.
		///
		/// @return	The zero-based index of the found key.

		size_t indexOfKey(const KEY& key) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	find value index
		///
		/// @param	value	The value.
		///
		/// @exception	rg::OutOfRange	Thrown when the value does not exist.
		///
		/// @return	The zero-based index of the found value.

		size_t indexOfValue(const VALUE& value) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	read-access key at index
		///
		/// @param	index	Zero-based index of the key.
		///
		/// @exception	rg::OutOfRange	Thrown when the index is out of range.
		///
		/// @return	A reference to a const KEY.

		const KEY& keyAt(size_t index) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	read-access value at index
		///
		/// @param	index	Zero-based index of the.
		///
		/// @return	A reference to a const VALUE.

		const VALUE& valueAt(size_t index) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	read-write-access value at index
		///
		/// @param	index	Zero-based index of the.
		///
		/// @return	A reference to a VALUE.

		VALUE& valueAt(size_t index);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Replaces the key and the value of the entry stored under oldKey.
		/// 		Does nothing when oldKey does not exist.
		///
		/// @param	oldKey	The old key.
		/// @param	newKey	The new key.
		/// @param	value 	The value.
		///
		/// @exception	rg::InvalidArgument	Thrown when newKey already exists.

		void replace(const KEY& oldKey, const KEY& newKey, const VALUE& value);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Replaces the key and the value stored at the given index.
		/// 		Does nothing when the index is out of range.
		/// 		When the given key is the key already stored at that index, only the value is replaced.
		///
		/// @param	index	Zero-based index of the.
		/// @param	key  	The key.
		/// @param	value	The value.
		///
		/// @exception	rg::InvalidArgument	Thrown when the key already exists at another index.

		void replaceAt(size_t index, const KEY& key, const VALUE& value);

		///-------------------------------------------------------------------------------------------------
		/// @brief	return all keys, in insertion order (parallel to values())
		///
		/// @return	A reference to a const std::vector&lt;KEY&gt;

		inline const std::vector<KEY>& keys() const { return keyArray; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	return all values
		///
		/// @return	A reference to a const std::vector&lt;VALUE&gt;

		inline const std::vector<VALUE>& values() const { return valueArray; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	erase element by key, keep value order (involves moving values around)
		///
		/// @param	key	The key.

		void erase(const KEY& key);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Save this object to the given archive.
		///
		/// @param	archive	The archive.
		///
		/// @note	Do NOT add a version parameter here. A versioned save/load makes cereal emit an
		/// 		additional cereal_class_version node, which breaks the stored file format.

		template<class Archive>
		void save(Archive& archive) const
		{
			archive(rgMakeNvp2("IndexMap", indexMap));
			archive(rgMakeNvp2("ValueArray", valueArray));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Load this object from the given archive.
		///
		/// @param        	archive	The archive.
		///
		/// @exception	rg::InvalidArgument	Thrown when the stored index map is not a bijection onto
		/// 								[0, ValueArray.size()). The object is left empty in that case.
		///
		/// @note	Do NOT add a version parameter here (see save()).

		template<class Archive>
		void load(Archive& archive)
		{
			// 어느 단계에서 실패하든 반쪽 상태로 남지 않도록 세 컨테이너를 모두 비운 뒤 다시 던진다.
			try
			{
				archive(rgMakeNvp2("IndexMap", indexMap));
				archive(rgMakeNvp2("ValueArray", valueArray));
				rebuildKeyArray();
			}
			catch (...)
			{
				this->indexMap.clear();
				this->keyArray.clear();
				this->valueArray.clear();
				throw;
			}
		}

 		///-------------------------------------------------------------------------------------------------
 		/// @brief	C++ conform begin, MAY RETURN nullptr!
 		///
 		/// @return	Null if it fails, else a pointer to a VALUE.

 		VALUE* begin();

 		///-------------------------------------------------------------------------------------------------
 		/// @brief	C++ conform begin, MAY RETURN nullptr!
 		///
 		/// @return	Null if it fails, else a pointer to a const VALUE.

 		const VALUE* begin() const;

 		///-------------------------------------------------------------------------------------------------
 		/// @brief	C++ conform end,  MAY RETURN nullptr!
 		///
 		/// @return	Null if it fails, else a pointer to a VALUE.

 		VALUE* end();

 		///-------------------------------------------------------------------------------------------------
 		/// @brief	C++ conform end, MAY RETURN nullptr!
 		///
 		/// @return	Null if it fails, else a pointer to a const VALUE.

 		const VALUE* end() const;

	private:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Rebuilds keyArray from indexMap after loading, validating the stored invariant.

		void rebuildKeyArray();

	private:
		std::map<KEY, size_t> indexMap; ///< maps keys to indices into value array >
		std::vector<KEY> keyArray;      ///< Array of keys, parallel to valueArray >
		std::vector<VALUE> valueArray;  ///< Array of values >
	};




	template<typename KEY, typename VALUE>
	ArrayMap<KEY, VALUE>::ArrayMap(const ArrayMap& rhs) :
		indexMap(rhs.indexMap),
		keyArray(rhs.keyArray),
		valueArray(rhs.valueArray) {
	}

	// std::map 의 move 는 표준상 noexcept 가 보장되지 않지만 MSVC 구현은 실질적으로 비던짐이다.
	template<typename KEY, typename VALUE>
	ArrayMap<KEY, VALUE>::ArrayMap(ArrayMap&& rhs) noexcept :
		indexMap(std::move(rhs.indexMap)),
		keyArray(std::move(rhs.keyArray)),
		valueArray(std::move(rhs.valueArray)) {
	}

	template<typename KEY, typename VALUE> ArrayMap<KEY, VALUE>&
		ArrayMap<KEY, VALUE>::operator=(const ArrayMap& rhs)
	{
		if (&rhs != this) {
			this->indexMap = rhs.indexMap;
			this->keyArray = rhs.keyArray;
			this->valueArray = rhs.valueArray;
		}
		return *this;
	}

	// std::map 의 move 는 표준상 noexcept 가 보장되지 않지만 MSVC 구현은 실질적으로 비던짐이다.
	template<typename KEY, typename VALUE> ArrayMap<KEY, VALUE>&
		ArrayMap<KEY, VALUE>::operator=(ArrayMap&& rhs) noexcept
	{
		if (&rhs != this) {
			this->indexMap = std::move(rhs.indexMap);
			this->keyArray = std::move(rhs.keyArray);
			this->valueArray = std::move(rhs.valueArray);
		}
		return *this;
	}

	template<typename KEY, typename VALUE>
	bool ArrayMap<KEY, VALUE>::equals(const ArrayMap& rhs) const
	{
		return indexMap == rhs.indexMap && valueArray == rhs.valueArray;        // maps keys to indices into value array
	}

	template<typename KEY, typename VALUE>
	bool ArrayMap<KEY, VALUE>::operator==(const ArrayMap& rhs) const
	{
		return equals(rhs);
	}

	template<typename KEY, typename VALUE>
	bool ArrayMap<KEY, VALUE>::operator!=(const ArrayMap& rhs) const
	{
		return !equals(rhs);
	}


	template<typename KEY, typename VALUE> size_t
		ArrayMap<KEY, VALUE>::size() const {
		return this->valueArray.size();
	}

	template<typename KEY, typename VALUE> bool
		ArrayMap<KEY, VALUE>::empty() const {
		return this->valueArray.empty();
	}

	template<typename KEY, typename VALUE> size_t
		ArrayMap<KEY, VALUE>::capacity() const {
		return this->valueArray.capacity();
	}

	template<typename KEY, typename VALUE> bool
		ArrayMap<KEY, VALUE>::containsKey(const KEY& key) const {
		return (this->indexMap.end() != this->indexMap.find(key));
	}


	template<typename KEY, typename VALUE> bool
		ArrayMap<KEY, VALUE>::containsValue(const VALUE& value) const {
		return (this->valueArray.end() != std::find(this->valueArray.begin() , this->valueArray.end() , value));
	}


	template<typename KEY, typename VALUE> VALUE&
		ArrayMap<KEY, VALUE>::operator[](const KEY& key) {
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
			rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ArrayMapKeyNotExist"));
		return this->valueArray[it->second];
	}

	template<typename KEY, typename VALUE> const VALUE&
		ArrayMap<KEY, VALUE>::operator[](const KEY& key) const {
		auto it = this->indexMap.find(key);
		if(it == this->indexMap.end())
			rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ArrayMapKeyNotExist"));
		return this->valueArray[it->second];
	}

	template<typename KEY, typename VALUE> VALUE*
		ArrayMap<KEY, VALUE>::find(const KEY& key) {
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
			return nullptr;
		return &this->valueArray[it->second];
	}

	template<typename KEY, typename VALUE> const VALUE*
		ArrayMap<KEY, VALUE>::find(const KEY& key) const {
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
			return nullptr;
		return &this->valueArray[it->second];
	}

	template<typename KEY, typename VALUE> void
		ArrayMap<KEY, VALUE>::reserve(size_t numElements) {
		this->keyArray.reserve(numElements);
		this->valueArray.reserve(numElements);
	}


	template<typename KEY, typename VALUE> void
		ArrayMap<KEY, VALUE>::clear() {
		this->indexMap.clear();
		this->keyArray.clear();
		this->valueArray.clear();
	}

	template<typename KEY, typename VALUE>
	void ArrayMap<KEY, VALUE>::add(const KEY& key, const VALUE& value)
	{
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
		{
			// keyArray/valueArray 를 먼저 채우고 indexMap 삽입을 마지막에 한다.
			// 마지막 단계에서 예외가 나면 두 벡터를 되돌려 세 컨테이너의 정합성을 유지한다.
			this->valueArray.push_back(value);
			try
			{
				this->keyArray.push_back(key);
			}
			catch (...)
			{
				this->valueArray.pop_back();
				throw;
			}
			try
			{
				this->indexMap.insert(std::make_pair(key, this->valueArray.size() - 1));
			}
			catch (...)
			{
				this->keyArray.pop_back();
				this->valueArray.pop_back();
				throw;
			}
		}
		else
		{
			this->valueArray[it->second] = value;
		}
	}

	template<typename KEY, typename VALUE>
		void ArrayMap<KEY, VALUE>::add(KEY&& key, VALUE&& value)
 	{
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
		{
			this->valueArray.push_back(std::move(value));
			try
			{
				// key 는 아래 indexMap 삽입에서 move 로 소진되므로, 그 전에 keyArray 로 복사해 둔다.
				this->keyArray.push_back(key);
			}
			catch (...)
			{
				this->valueArray.pop_back();
				throw;
			}
			try
			{
				this->indexMap.insert(std::make_pair(std::move(key), this->valueArray.size() - 1));
			}
			catch (...)
			{
				this->keyArray.pop_back();
				this->valueArray.pop_back();
				throw;
			}
		}
		else
		{
			this->valueArray[it->second] = std::move(value);
		}
 	}

	template<typename KEY, typename VALUE> size_t
		ArrayMap<KEY, VALUE>::indexOfKey(const KEY& key)  const {
		auto it = indexMap.find(key);
		if (indexMap.end() != it)
			return it->second;
		rgGenericExceptionMacro(OutOfRange, rgGetString(L"CollItemNotExists"));
	}


	template<typename KEY, typename VALUE> size_t
		ArrayMap<KEY, VALUE>::indexOfValue(const VALUE& value)  const
	{
		for (size_t i = 0 ; i < this->valueArray.size(); i++)
			if (this->valueArray[i] == value)
				return i;
		rgGenericExceptionMacro(OutOfRange, rgGetString(L"CollItemNotExists"));
	}


	template<typename KEY, typename VALUE> const KEY&
		ArrayMap<KEY, VALUE>::keyAt(size_t index) const {
		if (index >= this->keyArray.size())
			rgGenericExceptionMacro(OutOfRange, rgGetString(L"CollItemNotExists"));
		return this->keyArray[index];
	}

	template<typename KEY, typename VALUE> const VALUE&
		ArrayMap<KEY, VALUE>::valueAt(size_t valueIndex) const {
		return this->valueArray[valueIndex];
	}

	template<typename KEY, typename VALUE> VALUE&
		ArrayMap<KEY, VALUE>::valueAt(size_t valueIndex) {
		return this->valueArray[valueIndex];
	}

	template<typename KEY, typename VALUE>	void
		ArrayMap<KEY, VALUE>::replace(const KEY& oldKey, const KEY& newKey, const VALUE& value)
	{
		auto itOld = indexMap.find(oldKey);
		if (itOld == indexMap.end())
			return;
		if (indexMap.find(newKey) != indexMap.end())
			rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ArrayMapKeyAlreadyExist"));

		size_t index = itOld->second;
		indexMap.erase(itOld);
		indexMap[newKey] = index;
		keyArray[index] = newKey;
		valueArray[index] = value;
	}

	template<typename KEY, typename VALUE>	void
		ArrayMap<KEY, VALUE>::replaceAt(size_t index, const KEY& key, const VALUE& value)
	{
		if (index >= valueArray.size())
			return;

		auto it = indexMap.find(key);
		if (it != indexMap.end())
		{
			// 그 인덱스에 이미 있는 키와 같은 키면 값만 교체한다.
			if (it->second == index)
			{
				valueArray[index] = value;
				return;
			}
			rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ArrayMapKeyAlreadyExist"));
		}

		// 새 키는 아직 없음이 확인됐으므로 insert 를 먼저 하고 기존 키를 나중에 지운다.
		// insert 가 실패해도 기존 항목은 그대로 접근 가능한 상태로 남는다.
		indexMap.insert(std::make_pair(key, index));
		indexMap.erase(keyArray[index]);
		keyArray[index] = key;
		valueArray[index] = value;
	}




	template<typename KEY, typename VALUE> void
		ArrayMap<KEY, VALUE>::erase(const KEY& key)
	{
		auto it = this->indexMap.find(key);
		if (it == this->indexMap.end())
			return;

		const size_t index = it->second;
		this->indexMap.erase(it);
		this->keyArray.erase(this->keyArray.begin() + index);
		this->valueArray.erase(this->valueArray.begin() + index);

		// fix up indices
		for (auto& elm : this->indexMap) {
			if (elm.second > index) {
				elm.second--;
			}
		}
	}


	template<typename KEY, typename VALUE> void
		ArrayMap<KEY, VALUE>::rebuildKeyArray()
	{
		// (index, key) 쌍을 모아 index 로 정렬한 뒤, 정렬된 인덱스가 정확히
		// 0, 1, ... , valueArray.size()-1 인지 확인한다(개수/범위/전단사 동시 검증).
		std::vector<std::pair<size_t, const KEY*> > entries;
		entries.reserve(this->indexMap.size());
		for (const auto& elm : this->indexMap)
			entries.push_back(std::make_pair(elm.second, &elm.first));

		std::sort(entries.begin(), entries.end(),
			[](const std::pair<size_t, const KEY*>& lhs, const std::pair<size_t, const KEY*>& rhs)
			{
				return lhs.first < rhs.first;
			});

		bool valid = (entries.size() == this->valueArray.size());
		for (size_t i = 0; valid && i < entries.size(); ++i)
			valid = (entries[i].first == i);

		if (false == valid)
		{
			this->indexMap.clear();
			this->keyArray.clear();
			this->valueArray.clear();
			rgGenericExceptionMacro(rg::InvalidArgument, rgGetString(L"ArchiveReadSchemaFailed"));
		}

		this->keyArray.clear();
		this->keyArray.reserve(entries.size());
		for (size_t i = 0; i < entries.size(); ++i)
			this->keyArray.push_back(*entries[i].second);
	}


 	template<typename KEY, typename VALUE> VALUE*
 		ArrayMap<KEY, VALUE>::begin() {
 		return this->valueArray.data();
 	}


 	template<typename KEY, typename VALUE> const VALUE*
 		ArrayMap<KEY, VALUE>::begin() const {
 		return this->valueArray.data();
 	}


 	template<typename KEY, typename VALUE> VALUE*
 		ArrayMap<KEY, VALUE>::end() {
 		return this->valueArray.data() + this->valueArray.size();
 	}



 	template<typename KEY, typename VALUE> const VALUE*
 		ArrayMap<KEY, VALUE>::end() const {
 		return this->valueArray.data() + this->valueArray.size();
 	}
}


#endif // Header include guard
