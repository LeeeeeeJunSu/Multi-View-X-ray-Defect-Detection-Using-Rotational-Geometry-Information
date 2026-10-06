#pragma once
#include "RgObject.h"





namespace rg
{
	rgPointerDeclaration(DataObject);

	/// @ingroup CoreClass
	/// @brief	A DataObject api.
	class RIGELCORE_API DataObject : public Object
	{
	public:
		using Self = DataObject;				///< The self
		using Pointer = std::shared_ptr<Self>;  ///< The pointer

		///-------------------------------------------------------------------------------------------------
		/// @brief	Class name macro

		rgClassNameMacro(DataObject);
	public:
		/// @brief	Destructor
		virtual ~DataObject();

	protected:
		/// @brief	Default constructor
		DataObject();

	protected:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		DataObject(const DataObject& rhs) = delete;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.

		void operator=(const Self& rhs) = delete;

	};
}
