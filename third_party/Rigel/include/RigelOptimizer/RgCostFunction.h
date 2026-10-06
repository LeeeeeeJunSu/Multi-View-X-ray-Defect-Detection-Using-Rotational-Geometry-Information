#pragma once
#include "RigelCore/RgVectorX.h"



namespace rg
{
	class RIGELOPTIMIZER_API CostFunction : public Object
	{
	public:
		using Self = CostFunction;
		using Pointer = std::shared_ptr<Self>;
		using SuperClass = Object;
		rgClassNameMacro(CostFunction);

	public:
		virtual size_t getNumOfParameters() const = 0;
		virtual bool hasGradient() const { return false; }

	protected:
		CostFunction() {}
		virtual ~CostFunction() {}

	private:
		CostFunction(const Self &) = delete;
		void operator=(const Self &) = delete;
	};
}