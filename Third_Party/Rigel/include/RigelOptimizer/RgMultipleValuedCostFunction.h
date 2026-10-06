#pragma once
#include "RgCostFunction.h"
#include "RigelCore/RgMatrixX.h"




namespace rg
{
	class RIGELOPTIMIZER_API MultipleValuedCostFunction : public CostFunction
	{
	public:
		using Self = MultipleValuedCostFunction;
		using Pointer = std::shared_ptr<Self>;
		using SuperClass = CostFunction;
		rgClassNameMacro(MultipleValuedCostFunction);

		using ParameterType = VectorXf;
		using DerivativeType = MatrixXf;

	public:
		virtual size_t getNumberOfValues() const = 0;
		virtual VectorXf getValue(const ParameterType& param) const = 0;
		virtual void getDerivative(const ParameterType & parameters, DerivativeType& derivative) const = 0;
		virtual void getValueAndDerivative(const ParameterType  & parameters, VectorXf& value, DerivativeType& derivative) const = 0;

	protected:
		MultipleValuedCostFunction();
		virtual ~MultipleValuedCostFunction();

	private:
		MultipleValuedCostFunction(const Self &) = delete;
		void operator=(const Self &) = delete;
	};
}
