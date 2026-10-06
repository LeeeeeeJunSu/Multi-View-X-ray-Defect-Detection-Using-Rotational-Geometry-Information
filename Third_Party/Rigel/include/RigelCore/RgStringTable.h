///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgStringTable.h

#pragma once
#include "RgString.h"
#include "RgSingleton.hpp"


namespace rg
{
	class RIGELCORE_API StringTable
	{
	public:
		StringTable(const rg::String& name);
		virtual ~StringTable();

	public:
		const rg::String& getName() const { return m_name; }
		size_t numOfString() const;

	public:
		void loadTable(const rg::String& filename);

		///-------------------------------------------------------------------------------------------------
		/// @brief	문자열 테이블을 XML 파일로 기록한다.
		///
		/// @param	filename				기록할 파일의 경로.
		/// @param	overwriteExistingString	@c true 면 파일을 현재 테이블 내용으로 완전히 덮어쓴다.
		///									@c false 면 기존 파일의 항목을 그대로 두고, 파일에 없는
		///									키만 덧붙인다. 파일에 이미 있는 키는 메모리 값이 달라도
		///									파일 값이 유지된다. 파일이 없거나 읽을 수 없으면
		///									@c true 와 같이 동작한다.
		void saveTable(const rg::String& filename, bool overwriteExistingString);

	public:
		bool setString(const rg::String& key, const rg::String& message, const rg::String& comment = L"", bool overwriteExistingString = true);
		virtual const rg::String& getString(const rg::String& key) const;
		virtual const rg::String& getComment(const rg::String& key) const;
		bool contains(const rg::String& key) const;
		void clear();
		std::vector<String> getKeys() const;
		size_t size() const;

	protected:
		rg::String m_name;
		struct StringValue;
		std::map<rg::String, StringValue*> m_stringTable;
	};

	class RIGELCORE_API StringTableMap : public Singleton<StringTableMap>
	{
		friend class Singleton<StringTableMap>;

	public:
		static const rg::String DefaultTableName;
		~StringTableMap() {}
	public:
		bool add(const rg::String& name);
		bool load(const rg::String& name, const rg::String& filename);
		StringTable* getStringTable(const rg::String& name);
		bool contains(const rg::String& name) const;
		void remove(const rg::String& name);
		void clear(bool includeDefault = false);

	private:
		StringTableMap();
		StringTableMap(const StringTableMap& rhs) = delete;
		StringTableMap& operator=(const StringTableMap& rhs) = delete;

	private:
		std::map<rg::String, StringTable*> m_strTableMap;
	};
}



RIGELCORE_API bool rgLoadStringTable(const rg::String&  name, const rg::String&  filename);


RIGELCORE_API const rg::String& rgGetString(LPCWSTR key);
RIGELCORE_API rg::String rgGetFString(LPCWSTR key, ...);
RIGELCORE_API const rg::String& rgGetComment(LPCWSTR key);



RIGELCORE_API const rg::String& rgGetString2(const rg::String&  name, LPCWSTR key);
RIGELCORE_API rg::String rgGetFString2(const rg::String&  name, LPCWSTR key, ...);
RIGELCORE_API const rg::String& rgGetComment2(const rg::String&  name, LPCWSTR key);
