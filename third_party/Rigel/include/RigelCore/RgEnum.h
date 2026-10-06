#ifndef __RG_ENUM_HEADER_FILE__
#define __RG_ENUM_HEADER_FILE__
#include "RgArrayMap.hpp"


namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A Enum api.
	class RIGELCORE_API Enum
	{
	public:
		int value;
		ArrayMap<int, String> enumTable;

	public:
		// ------------------------------------
		Enum() { value = -1; }
		Enum(int val) { value = val; }
		~Enum() {}

		// ------------------------------------
		inline operator int() const { return value; }
		inline const Enum& operator=(int val) { value = val; return *this; }
		const Enum& operator=(const Enum& val);

		inline bool operator==(int val) const			{	return value == val;			}
		inline bool operator==(const Enum& val) const	{	return value == val && enumTable == val.enumTable;		}

		inline bool operator!=(int val) const			{	return value != val;			}
		inline bool operator!=(const Enum& val) const	{	return value != val || enumTable != val.enumTable;		}

		inline bool operator<(int val) const			{	return value < val;				}
		inline bool operator<(const Enum& val) const	{	return value < val.value;		}

		inline bool operator<=(int val) const			{	return value <= val;			}
		inline bool operator<=(const Enum& val) const	{	return value <= val.value;		}

		inline bool operator>(int val) const			{	return value > val;				}
		inline bool operator>(const Enum& val) const	{	return value > val.value;		}

		inline bool operator>=(int val) const			{	return value >= val;			}
		inline bool operator>=(const Enum& val) const	{	return value >= val.value;		}

		// ------------------------------------
		inline int get() const		{ return value; }
		inline void set(int val)	{ value = val;	}
		const String& toString() const;

		// ------------------------------------
		void mapString(int val, const String& desc);
		const String& descriptionOfValue(int val) const;
		const String& descriptionAt(int idx) const;
		int valueAt(int idx) const;
		int valueOfDescription(const String& val) const;
		int indexOfDescription(const String& val) const;
		const std::vector<String>& descriptions() const;
		size_t size() const;

		// ------------------------------------
		template <typename Archive>
		inline void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("value", value));
			archive(rgMakeNvp2("desc", enumTable));
		}
	};
}
#endif