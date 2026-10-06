///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgParameterGroup.h

#pragma once
#include "RgParameter.h"
#include "RgArrayMap.hpp"
#include "RgSignal.hpp"





namespace rg
{
	rgPointerDeclaration(ParameterGroup);
	
	class RIGELCORE_API ParameterGroup : public ParameterBase
	{
	public:
		using Self = ParameterGroup;
		rgNewMacro(Self);
		rgClassNameMacro(ParameterGroup);
		
	public:
		ParameterGroup();
		ParameterGroup(const String& name);
		ParameterGroup(const ParameterGroup& rhs);	// swallow copy
		virtual ~ParameterGroup();

		template<typename ...Args>
		ParameterGroup(const String & name, Args&... p)
			:obj(makeInternalObject()) {
			add(p...);
			setName(name);
		}

	public:
		ParameterGroup& operator=(const ParameterGroup& rhs);	// swallow copy
		bool operator==(const Self& other) const { return isReferenceTo(other); }
		bool operator!=(const Self& other) const { return !isReferenceTo(other); }
		bool equals(const ParameterBase& v, bool compareOnlyValue) const override;
		bool equalSchema(const ParameterGroup & v) const;
		operator bool() const;
		
	public:		
		String toString() const override;
		void fromString(const String& val) override;
		String getEscapedName() const override;

	public:
		void setName(const String& name);
		const String& getName() const;

		void setDisplayName(const String& name) override;
		const String& getDisplayName() const  override;
		
	public:
		bool isGroup() const override;
		bool isReadOnly() const override;
		bool isSerializable() const override;
		ParameterBasePtr newReference() const override;
		ParameterBasePtr copy() const override;

		// clear original datas and create new parameter group 
		void copyOf(const ParameterBase& other) override;

		// copy only values. rhs must have the same schema and same order
		void copyValueOf(const ParameterBase& val, bool copyOnlyValue);

	public:
		void setParent(ParameterGroup & _parent) override;
		ParameterGroup  getParent() const override;

	public:
		size_t size() const;
		void add(ParameterBase& param);
		void add(const ParameterBase& param);
		void remove(ParameterBase& param);
		void remove(size_t index);
		void remove(const String& name);
		void clear();

		template<typename ...Args>
		void add(ParameterBase & p, Args&... parameters) {
			add(p);
			add(parameters...);
		}


	public:
		bool contains(const String& name) const;
		bool isReadOnly(int position) const;
		bool isEffectivelyReadOnly(const std::vector<size_t>& indexPath) const;
		void setReadOnly(bool val) override;
		int getVisibility() const override;
		void setVisibility(int val) override;
		const String& getDescription() const override;
		void setDescription(const String& val) override;
		int getPosition(const String& name) const;
		String getName(std::size_t position) const;
				
	public:
		const ParameterBase & operator[](const String& name) const { return get(name); }
		const ParameterBase & operator[](std::size_t pos) const { return get(pos); }

		const ParameterBase & get(const String& name) const;
		const ParameterBase & get(std::size_t pos) const;
		
		ParameterBase & operator[](const String& name)	{ return get(name); }
		ParameterBase & operator[](std::size_t pos)	{ return get(pos); }

		ParameterBase & get(const String& name);
		ParameterBase & get(std::size_t pos);
		
		template<typename T>
		const Parameter<T> & get(const String& name) const	{	return static_cast<const Parameter<T>& >(get(name));	}

		template<typename T>
		const Parameter<T> & get(std::size_t pos) const		{	return static_cast<const Parameter<T>& >(get(pos));	}

		template<typename T>
		Parameter<T> & get(const String& name)	{	return static_cast<Parameter<T>& >(get(name));}

		template<typename T>
		Parameter<T> & get(std::size_t pos)		{	return static_cast<Parameter<T>& >(get(pos));	}

	public:
		Parameter<bool>& addBool(const String& name, bool val);
		Parameter<int>& addInt(const String& name, int val);
		Parameter<int>& addInt(const String& name, int val, int minVal, int maxVal);
		Parameter<float>& addFloat(const String& name, float val);
		Parameter<float>& addFloat(const String& name, float val, float minVal, float maxVal);
		Parameter<char>& addChar(const String& name, char val);
		Parameter<String>& addString(const String& name, const String& val);
		Parameter<RgPoint2f>& addPoint2f(const String& name, const RgPoint2f& val);
		Parameter<RgPoint3f>& addPoint3f(const String& name, const RgPoint3f& val);
		Parameter<RgSize2u>& addSize2u(const String& name, const RgSize2u& val);
		Parameter<RgSize3u>& addSize3u(const String& name, const RgSize3u& val);
		Parameter<RgSize2f>& addSize2f(const String& name, const RgSize2f& val);
		Parameter<RgSize3f>& addSize3f(const String& name, const RgSize3f& val);
		Parameter<RgVec2f>& addVec2f(const String& name, const RgVec2f& val);
		Parameter<RgVec3f>& addVec3f(const String& name, const RgVec3f& val);
		Parameter<RgVec4f>& addVec4f(const String& name, const RgVec4f& val);
		Parameter<rgba>& addColor(const String& name, rgba val);
		Parameter<Enum>& addEnum(const String& name, const Enum& val);
		Parameter<Time>& addTime(const String& name, const Time& val);
		ParameterGroup& addGroup(const String& name);
		void addGroup(ParameterGroup& group);

		
		void setBool(const String& name, bool val);
		void setInt(const String& name, int val);
		void setFloat(const String& name, float val);
		void setChar(const String& name, char val);
		void setString(const String& name, const String& val);
		void setPoint2f(const String& name, const RgPoint2f& val);
		void setPoint3f(const String& name, const RgPoint3f& val);
		void setSize2u(const String& name, const RgSize2u& val);
		void setSize3u(const String& name, const RgSize3u& val);
		void setSize2f(const String& name, const RgSize2f& val);
		void setSize3f(const String& name, const RgSize3f& val);
		void setVec2f(const String& name, const RgVec2f& val);
		void setVec3f(const String& name, const RgVec3f& val);
		void setVec4f(const String& name, const RgVec4f& val);
		void setColor(const String& name, rgba val);
		void setEnum(const String& name, const Enum& val);
		void setTime(const String& name, const Time& val);



		void setBool(std::size_t pos, bool val);
		void setInt(std::size_t pos, int val);
		void setFloat(std::size_t pos, float val);
		void setChar(std::size_t pos, char val);
		void setString(std::size_t pos, const String& val);
		void setPoint2f(std::size_t pos, const RgPoint2f& val);
		void setPoint3f(std::size_t pos, const RgPoint3f& val);
		void setSize2u(std::size_t pos, const RgSize2u& val);
		void setSize3u(std::size_t pos, const RgSize3u& val);
		void setSize2f(std::size_t pos, const RgSize2f& val);
		void setSize3f(std::size_t pos, const RgSize3f& val);
		void setVec2f(std::size_t pos, const RgVec2f& val);
		void setVec3f(std::size_t pos, const RgVec3f& val);
		void setVec4f(std::size_t pos, const RgVec4f& val);
		void setColor(std::size_t pos, rgba val);
		void setEnum(std::size_t pos, const Enum& val);
		void setTime(std::size_t pos, const Time& val);

	public:
		const Parameter<bool>& getBool(const String& name) const;
		const Parameter<int>& getInt(const String& name) const;
		const Parameter<float>& getFloat(const String& name) const;
		const Parameter<char>& getChar(const String& name) const;
		const Parameter<String>& getString(const String& name) const;
		const Parameter<RgPoint2f>& getPoint2f(const String& name) const;
		const Parameter<RgPoint3f>& getPoint3f(const String& name) const;
		const Parameter<RgSize2u>& getSize2u(const String& name) const;
		const Parameter<RgSize3u>& getSize3u(const String& name) const;
		const Parameter<RgSize2f>& getSize2f(const String& name) const;
		const Parameter<RgSize3f>& getSize3f(const String& name) const;
		const Parameter<RgVec2f>& getVec2f(const String& name) const;
		const Parameter<RgVec3f>& getVec3f(const String& name) const;
		const Parameter<RgVec4f>& getVec4f(const String& name) const;
		const Parameter<rgba>& getColor(const String& name) const;
		const Enum& getEnum(const String& name) const;
		const Time& getTime(const String& name) const;
		const ParameterGroup& getGroup(const String& name) const;


		const Parameter<bool>& getBool(std::size_t pos) const;
		const Parameter<int>& getInt(std::size_t pos) const;
		const Parameter<float>& getFloat(std::size_t pos) const;
		const Parameter<char>& getChar(std::size_t pos) const;
		const Parameter<String>& getString(std::size_t pos) const;
		const Parameter<RgPoint2f>& getPoint2f(std::size_t pos) const;
		const Parameter<RgPoint3f>& getPoint3f(std::size_t pos) const;
		const Parameter<RgSize2u>& getSize2u(std::size_t pos) const;
		const Parameter<RgSize3u>& getSize3u(std::size_t pos) const;
		const Parameter<RgSize2f>& getSize2f(std::size_t pos) const;
		const Parameter<RgSize3f>& getSize3f(std::size_t pos) const;
		const Parameter<RgVec2f>& getVec2f(std::size_t pos) const;
		const Parameter<RgVec3f>& getVec3f(std::size_t pos) const;
		const Parameter<RgVec4f>& getVec4f(std::size_t pos) const;
		const Parameter<rgba>& getColor(std::size_t pos) const;
		const Parameter<Enum>& getEnum(std::size_t pos) const;
		const Parameter<Time>& getTime(std::size_t pos) const;
		const ParameterGroup& getGroup(std::size_t pos) const;


		Parameter<bool>& getBool(const String& name);
		Parameter<int>& getInt(const String& name);
		Parameter<float>& getFloat(const String& name);
		Parameter<char>& getChar(const String& name);
		Parameter<String>& getString(const String& name);
		Parameter<RgPoint2f>& getPoint2f(const String& name);
		Parameter<RgPoint3f>& getPoint3f(const String& name);
		Parameter<RgSize2u>& getSize2u(const String& name);
		Parameter<RgSize3u>& getSize3u(const String& name);
		Parameter<RgSize2f>& getSize2f(const String& name);
		Parameter<RgSize3f>& getSize3f(const String& name);
		Parameter<RgVec2f>& getVec2f(const String& name);
		Parameter<RgVec3f>& getVec3f(const String& name);
		Parameter<RgVec4f>& getVec4f(const String& name);
		Parameter<rgba>& getColor(const String& name);
		Parameter<Enum>& getEnum(const String& name);
		Parameter<Time>& getTime(const String& name);
		ParameterGroup& getGroup(const String& name);


		Parameter<bool>& getBool(std::size_t pos);
		Parameter<int>& getInt(std::size_t pos);
		Parameter<float>& getFloat(std::size_t pos);
		Parameter<char>& getChar(std::size_t pos);
		Parameter<String>& getString(std::size_t pos);
		Parameter<RgPoint2f>& getPoint2f(std::size_t pos);
		Parameter<RgPoint3f>& getPoint3f(std::size_t pos);
		Parameter<RgSize2u>& getSize2u(std::size_t pos);
		Parameter<RgSize3u>& getSize3u(std::size_t pos);
		Parameter<RgSize2f>& getSize2f(std::size_t pos);
		Parameter<RgSize3f>& getSize3f(std::size_t pos);
		Parameter<RgVec2f>& getVec2f(std::size_t pos);
		Parameter<RgVec3f>& getVec3f(std::size_t pos);
		Parameter<RgVec4f>& getVec4f(std::size_t pos);
		Parameter<rgba>& getColor(std::size_t pos);
		Parameter<Enum>& getEnum(std::size_t pos);
		Parameter<Time>& getTime(std::size_t pos);
		ParameterGroup& getGroup(std::size_t pos);

	public:
		std::vector<ParameterBasePtr>::iterator begin();
		std::vector<ParameterBasePtr>::iterator end();
		std::vector<ParameterBasePtr>::const_iterator begin() const;
		std::vector<ParameterBasePtr>::const_iterator end() const;
		std::vector<ParameterBasePtr>::reverse_iterator rbegin();
		std::vector<ParameterBasePtr>::reverse_iterator rend();
		std::vector<ParameterBasePtr>::const_reverse_iterator rbegin() const;
		std::vector<ParameterBasePtr>::const_reverse_iterator rend() const;


	protected:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);
		
	protected:
		RIGELCORE_API friend std::wostream& operator<<(std::wostream& os, const ParameterGroup& group);

		void setSerializable(bool serializable) override;
		const void* getInternalObject() const override;
		void print(std::wostream& os, Indent _indent) const;
		void add(ParameterBasePtr param);
	private:
		class Value;
		std::shared_ptr<Value> obj;
		ParameterGroup(std::shared_ptr<Value> obj);
		std::shared_ptr<Value> makeInternalObject();
		template<typename T>
		friend class Parameter;
	};
}

rgRegisterSerializableClass(rg::ParameterGroup, rg::ParameterBase, 1);
