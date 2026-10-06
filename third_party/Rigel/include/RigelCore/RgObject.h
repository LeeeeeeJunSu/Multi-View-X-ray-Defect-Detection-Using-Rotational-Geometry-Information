///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgObject.h

#ifndef __RIGEL_BASE_OBJECT__
#define __RIGEL_BASE_OBJECT__



#include "RgString.h"
#include "RgIndent.h"



namespace rg
{
	class Archive;

	rgPointerDeclaration(Object);



	/// -----------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	As a base class for objects of Rigel Imaging Library, the following functions are given to all inherited objects.
	/// 		
	/// 		1)  Give the object a name.
	///			2)  Time stamp function to indicate the modified time
	///			3)  Ability to pint object to stream
	///				
	///	@remark 
	///			@li Objects derived from this class should not be directly created as non-pointer objects unless there is a special reason.
	///				

	class RIGELCORE_API Object
	{
	public:
		using Self = Object;	///< The self
		using Pointer = std::shared_ptr<Self>;  ///< The pointer
		using ModifiedTimeType = __int64;   ///< Type of the modified time

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(Object);


	public:


		/// @brief	Default constructor
		Object();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	name	The name of the object.
		Object(const wchar_t* name);

		/// @brief	Destructor
		virtual ~Object();

	public:
		__declspec(property(get = getName, put = setName))	String	Name;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the name
		///
		/// @return	The name.
		const String& getName() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a name
		///
		/// @param	name	The name.
		void setName(const String& name);


		__declspec(property(get = getModifiedTime))	ModifiedTimeType ModifiedTime;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets modified time
		/// @details	This property indicates the order in which objects are modified. The name of the
		/// 		property is modifiedTime, but it does not actually represent the time. Each time the
		/// 		modified() function is called, the global Counter is incremented by one, and it is
		/// 		assigned to the object that called modified(). By comparing this, it is possible to
		/// 		use the relative comparison for which object was modified later.
		///
		/// @return	The modified time.

		virtual ModifiedTimeType getModifiedTime() const;


		/// @brief	Indicates that an object has been modified.
		virtual void modified();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Prints information about an object. A class derived from Object can print information about an object by overriding the printSelf virtual function.
		///
		/// @param        	os	  	The operating system.
		/// @param 		   	indent	(Optional) The indent.

		void print(std::wostream& os, Indent indent = Indent()) const;


	protected:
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

	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print header
		///
		/// @param            os    The output stream.
		/// @param 		   	indent	The indent.

		void printHeader(std::wostream & os, Indent indent) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print trailer
		///
		/// @param            os    The output stream.
		/// @param 		   	indent	The indent.

		void printTrailer(std::wostream & os, Indent indent) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Print this object
		///
		/// @param            os    The output stream.
		/// @param 		   	indent	The indent.

		virtual void printSelf(std::wostream& os, Indent indent) const;


	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	deleted function : Copy constructor
		///
		/// @param	rhs	The right hand side.

		Object(const Object& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	deleted function : Assignment operator
		///
		/// @param	rhs	The right hand side.

		void operator=(const Object& rhs) = delete;

	protected:
		String	m_name;
		ModifiedTimeType m_modifiedTime;
	};

	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const Object& e);	
	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const Object& e);  
}

#endif