///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgParameter.h

#pragma once
#include "RgSignal.hpp"
#include "RgParameterBase.h"
#include "RgEnum.h"
#include "RgTime.h"






namespace rg
{
	rgPointerDeclaration(ParameterDetail);

	/// @ingroup CoreClass
	/// @brief	A Parameter api.
	template <typename T>
	class RIGELCORE_API Parameter : public ParameterBase
	{
	public:
		using Self = Parameter;						///< The self
		using Pointer = std::shared_ptr<Parameter>; ///< The pointer

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro
		rgClassNameMacro(Parameter);
		
	public:
		/// @brief	Default constructor
		Parameter();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		Parameter(const Self& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		Parameter(const T& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	name	The name.
		/// @param	val 	The value.

		Parameter(const String& name, const T& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	name	The name.
		/// @param	val 	The value.
		/// @param	min 	The minimum.
		/// @param	max 	The maximum.

		Parameter(const String& name, const T& val, const T& min, const T& max);
		/// @brief	Destructor
		virtual ~Parameter();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	v	A Self to process.
		///
		/// @return	A shallow copy of this object.

		Parameter<T>& operator=(const Self & v);	// assign only value 

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	v	A T to process.
		///
		/// @return	A shallow copy of this object.

		const T& operator=(const T& v);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Member dereference operator
		///
		/// @return	The dereferenced object.

		inline const T* operator->() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the t&amp;
		///
		/// @return	A const.

		inline operator const T&() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new reference
		///
		/// @return	A ParameterBasePtr.

		ParameterBasePtr newReference() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A ParameterBasePtr.

		ParameterBasePtr copy() const override;	// deep Copy

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given value
		///
		/// @param	val	The value.

		void copyOf(const ParameterBase& val) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the value of
		///
		/// @param	val			 	The value.
		/// @param	copyOnlyValue	True to copy only value.

		void copyValueOf(const ParameterBase& val, bool copyOnlyValue) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if two const ParameterBase&amp; objects are considered equal
		///
		/// @param	v					Constant parameter base&amp; to be compared.
		/// @param	compareOnlyValue	Bool to be compared.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		bool equals(const ParameterBase& v, bool compareOnlyValue) const override;	// compare all members

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert this object into a string representation
		///
		/// @return	A String that represents this object.

		String toString() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initializes this object from the given from string
		///
		/// @param	val	The value.

		void fromString(const String& val) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a name
		///
		/// @param	name	The name.

		void setName(const String& name) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the name
		///
		/// @return	The name.

		const String& getName() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a display name
		///
		/// @param	name	The display name.

		void setDisplayName(const String& name) override;


		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the display name
		///
		/// @return	The display name.
		const String& getDisplayName() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a minimum
		///
		/// @param	val	The value.

		void setMin(const T& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minimum
		///
		/// @return	The calculated minimum.

		const T& getMin() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a maximum
		///
		/// @param	val	The value.

		void setMax(const T& val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the maximum
		///
		/// @return	The calculated maximum.

		const T& getMax() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the get
		///
		/// @return	A reference to a const T.

		const T& get() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the given value
		///
		/// @param	val	The Value to set.
		///
		/// @return	A reference to a Parameter&lt;T&gt;

		Parameter<T>& set(const T & val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets
		///
		/// @param	name	The name.
		/// @param	val 	The value.
		///
		/// @return	A reference to a Parameter&lt;T&gt;

		Parameter<T>& set(const String& name, const T & val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets
		///
		/// @param	name	The name.
		/// @param	val 	The value.
		/// @param	min 	The minimum.
		/// @param	max 	The maximum.
		///
		/// @return	A reference to a Parameter&lt;T&gt;

		Parameter<T>& set(const String& name, const T & val, const T& min, const T& max);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets without event notifications
		///
		/// @param	val	The value.
		///
		/// @return	A reference to a Parameter&lt;T&gt;

		Parameter<T>& setWithoutEventNotifications(const T & val);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is group
		///
		/// @return	True if group, false if not.

		bool isGroup() const override { return false; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is read only
		///
		/// @return	True if read only, false if not.

		bool isReadOnly() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets read only
		///
		/// @param	val	True to value.

		void setReadOnly(bool val) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the visibility
		///
		/// @return	The visibility.

		int getVisibility() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a visibility
		///
		/// @param	val	The value.

		void setVisibility(int val) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the description
		///
		/// @return	The description.

		const String& getDescription() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a description
		///
		/// @param	val	The value.

		void setDescription(const String& val) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is serializable
		///
		/// @return	True if serializable, false if not.

		bool isSerializable() const override;
		/// @brief	Enables the events
		void enableEvents();
		/// @brief	Disables the events
		void disableEvents();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a parent
		///
		/// @param        	_parent	The parent.

		void setParent(ParameterGroup & _parent) override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the parent of this item
		///
		/// @return	The parent.

		ParameterGroup getParent() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a detail
		///
		/// @param	val	The value.

		void setDetail(ParameterDetailPtr val);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the detail
		///
		/// @return	The detail.

		ParameterDetailPtr getDetail() const;
		

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Changed event
		///
		/// @return	A reference to a RgSignal&lt;void(const T&amp;)&gt;

		RgSignal<void(const T&)>& changedEvent();

	private:
		/// @brief	An access.
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @tparam	putArchive	Type of the put archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @tparam	putArchive	Type of the put archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version);

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Events set value
		///
		/// @param	v	A T to process.

		void eventsSetValue(const T & v);

		///-------------------------------------------------------------------------------------------------
		/// @brief	No events set value
		///
		/// @param	v	A T to process.

		void noEventsSetValue(const T & v);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets internal object
		///
		/// @return	Null if it fails, else the internal object.

		const void* getInternalObject() const override;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a serializable
		///
		/// @param	serializable	True if serializable.

		void setSerializable(bool serializable) override;

	private:
		/// @brief	A value.
		class Value;
		std::shared_ptr<Value> obj; ///< The object
		std::function<void(const T & v)> setMethod; ///< The set method

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		Parameter(std::shared_ptr<Value> val);	// internal use
	};





	
	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	inline bool operator==(const Parameter<T> & lhs, const Parameter<T>& rhs) { return (const T&)lhs == (const T&)rhs; }

	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.

	inline bool operator!=(const Parameter<T> & lhs, const Parameter<T>& rhs) { return (const T&)lhs != (const T&)rhs; }

	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	inline bool operator==(const Parameter<T> & lhs, const T& rhs) { return (const T&)lhs == rhs; }
	
	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are considered equivalent.

	inline bool operator==(const T& lhs, const Parameter<T> & rhs) { return lhs == (const T&)rhs; }
	
	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.

	inline bool operator!=(const Parameter<T> & lhs, const T& rhs) { return (const T&)lhs != rhs; }

	template <typename T>

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator
	///
	/// @param	lhs	The first instance to compare.
	/// @param	rhs	The second instance to compare.
	///
	/// @return	True if the parameters are not considered equivalent.

	inline bool operator!=(const T& lhs, const Parameter<T> & rhs) { return lhs != (const T&)rhs; }
}


rgRegisterSerializableClass(rg::Parameter<bool>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<int>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<float>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<char>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<rg::String>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgPoint2f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgPoint3f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgSize2u>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgSize3u>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgSize2f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgSize3f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgVec2f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgVec3f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<RgVec4f>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<rg::rgba>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<rg::Enum>, rg::ParameterBase, 1);
rgRegisterSerializableClass(rg::Parameter<rg::Time>, rg::ParameterBase, 1);
