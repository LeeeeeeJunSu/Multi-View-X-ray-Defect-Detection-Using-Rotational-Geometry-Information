///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgParameterBase.h

#pragma once
#include "RgSignal.hpp"





namespace rg
{

	template<typename T>	class Parameter;


	class ParameterGroup;


	rgPointerDeclaration(ParameterBase);


	/// @ingroup CoreClass
	/// @brief	A ParameterBase api.
	class RIGELCORE_API ParameterBase
	{
	public:
		using Self = ParameterBase; ///< The self
		using SuperClass = Object;  ///< The super class

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(ParameterBase);

	public:
		/// @brief	Default constructor
		ParameterBase();
		/// @brief	Destructor
		virtual ~ParameterBase() {}

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a name
		///
		/// @param	name	The name.

		virtual void setName(const String& name) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the name
		///
		/// @return	The name.

		virtual const String& getName() const = 0;



		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a display name
		///
		/// @param	name	The display name.

		virtual void setDisplayName(const String& name) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the display name
		///
		/// @return	The display name.

		virtual const String& getDisplayName() const = 0;



		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert this object into a string representation
		///
		/// @return	A String that represents this object.

		virtual String toString() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initializes this object from the given from string
		///
		/// @param	val	The value.

		virtual void fromString(const String& val) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets escaped name
		///
		/// @return	The escaped name.

		virtual String getEscapedName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the type
		///
		/// @return	A String.

		virtual String type() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a parent
		///
		/// @param        	_parent	The parent.

		virtual void setParent(ParameterGroup & _parent) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the parent of this item
		///
		/// @return	The parent.

		virtual ParameterGroup getParent() const = 0;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is group
		///
		/// @return	True if group, false if not.

		virtual bool isGroup() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is read only
		///
		/// @return	True if read only, false if not.

		virtual bool isReadOnly() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets read only
		///
		/// @param	val	True to value.

		virtual void setReadOnly(bool val) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the visibility
		///
		/// @return	The visibility.

		virtual int getVisibility() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a visibility
		///
		/// @param	val	The value.

		virtual void setVisibility(int val) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the description
		///
		/// @return	The description.

		virtual const String& getDescription() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a description
		///
		/// @param	val	The value.

		virtual void setDescription(const String& val) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is serializable
		///
		/// @return	True if serializable, false if not.

		virtual bool isSerializable() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'other' is reference to
		///
		/// @param	other	The other.
		///
		/// @return	True if reference to, false if not.

		bool isReferenceTo(const ParameterBase& other) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new reference
		///
		/// @return	A ParameterBasePtr.

		virtual ParameterBasePtr newReference() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies this object
		///
		/// @return	A ParameterBasePtr.

		virtual ParameterBasePtr copy() const = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy of the given other
		///
		/// @param	other	Another instance to copy.

		virtual void copyOf(const ParameterBase& other) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copies the value of
		///
		/// @param	val			 	The value.
		/// @param	copyOnlyValue	True to copy only value.

		virtual void copyValueOf(const ParameterBase& val, bool copyOnlyValue) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Tests if two const ParameterBase &amp; objects are considered equal
		///
		/// @param	v					Constant parameter base &amp; to be compared.
		/// @param	compareOnlyValue	Bool to be compared.
		///
		/// @return	True if the objects are considered equal, false if they are not.

		virtual bool equals(const ParameterBase & v, bool compareOnlyValue) const = 0;

	public:
		template<typename T>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the cast
		///
		/// @return	A reference to a Parameter&lt;T&gt;

		Parameter<T> & cast() { return static_cast<Parameter<T> &>(*this); }

		template<typename T>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the cast
		///
		/// @return	A reference to a const Parameter&lt;T&gt;

		const Parameter<T> & cast() const { return static_cast<const Parameter<T> &>(*this); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast group
		///
		/// @return	A reference to a ParameterGroup.

		ParameterGroup& castGroup();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast group
		///
		/// @return	A reference to a const ParameterGroup.

		const ParameterGroup& castGroup() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Stream insertion operator
		///
		/// @param        	os	The operating system.
		/// @param 		   	p 	A ParameterBase to process.
		///
		/// @return	The shifted result.

		friend std::wostream& operator << (std::wostream& os, const ParameterBase& p);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Stream extraction operator
		///
		/// @param        	is	The is.
		/// @param        	p 	A ParameterBase to process.
		///
		/// @return	The shifted result.

		friend std::wistream& operator >> (std::wistream& is, ParameterBase& p);

	protected:
		/// @brief	An access.
		friend class cereal::access;

		template <typename OutputArchive>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		void save(OutputArchive& archive, const uint version) const{}

		template <typename InputArchive>

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		void load(InputArchive& archive, const uint version){}

	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a serializable
		///
		/// @param	serializable	True if serializable.

		virtual void setSerializable(bool serializable) = 0;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Escapes the given string
		///
		/// @param	str	The string.
		///
		/// @return	A String.

		virtual String escape(const String& str) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets internal object
		///
		/// @return	Null if it fails, else the internal object.

		virtual const void* getInternalObject() const = 0;
	};
}
