#pragma once
#include "RgObject.h"



namespace rg
{
	rgPointerDeclaration(FilterObject);
	class RIGELCORE_API FilterObject : public Object
	{
	public:
		using Self = FilterObject;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(FilterObject);

	public:
		virtual ~FilterObject();


	protected:
		FilterObject();

	protected:
		Self(const Self& rhs) = delete;
		void operator=(const Self& rhs) = delete;
	};
}