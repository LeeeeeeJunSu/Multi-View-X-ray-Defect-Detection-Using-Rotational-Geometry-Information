#ifndef __RIGEL_CONSOLE__
#define __RIGEL_CONSOLE__
#include "RgString.h"
#include <sstream>




namespace rg
{
	/// @ingroup CoreEnum
	/// @brief	Values that represent console colors
	enum class ConsoleColor{
		Black,		///< Black
		White,		///< White
		BrightWhite,///< BrightWhite
		Red,		///< Red
		Blue,		///< Blue
		Green,		///< Green
		Yellow		///< Yellow
	};


	class Exception;

	/// @ingroup CoreClass
	/// @brief	A Console api.
	class RIGELCORE_API Console
	{
	public:
		/// @brief	Default constructor
		Console() {}
		/// @brief	Destructor
		~Console() {}
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets text color
		///
		/// @param	clr	The colour.

		static void setTextColor(ConsoleColor clr);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes
		///
		/// @param	tszMsg	Message describing the tsz.
		/// @param	...   	Variable arguments providing additional information.

		static void write(const wchar_t* tszMsg, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes a line
		///
		/// @param	msg	The message.
		/// @param	...	Variable arguments providing additional information.

		static void writeLine(const wchar_t* msg, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes a line
		///
		/// @param	msg	The message.

		static void writeLine(const String& msg);


		static void writeLine(const rg::Object& obj);



		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes
		///
		/// @param	clr   	The colour.
		/// @param	tszMsg	Message describing the tsz.
		/// @param	...   	Variable arguments providing additional information.

		static void write(ConsoleColor clr, const wchar_t* tszMsg, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes a line
		///
		/// @param	clr	The colour.
		/// @param	msg	The message.
		/// @param	...	Variable arguments providing additional information.

		static void writeLine(ConsoleColor clr, const wchar_t* msg, ...);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes a line
		///
		/// @param	clr	The colour.
		/// @param	msg	The message.

		static void writeLine(ConsoleColor clr, const rg::String& msg);




		static void writeLine(ConsoleColor clr, const rg::Object& obj);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Writes to console
		///
		/// @param	msg	The message.

		static void writeToConsole(const wchar_t* msg);


		// std::endl 처리
		rg::Console& operator<<(std::wostream& (*manipulator)(std::wostream&));
		//rg::Console& operator<<(std::ostream& (*manipulator)(std::ostream&));

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the handle
		///
		/// @return	The handle.

		static HANDLE getHandle();
		static ConsoleColor m_clr;  ///< The colour
	};

	///-------------------------------------------------------------------------------------------------
	/// @brief	Global console object
	/// @sa rg::Console
	RIGELCORE_API extern rg::Console con;



	template <typename T>   
	inline rg::Console& operator<<(rg::Console& c, const T& val) {
		std::wstringstream ss;
		ss << val;
		c.writeToConsole(ss.str().c_str());
		return c;
	}


}

#endif