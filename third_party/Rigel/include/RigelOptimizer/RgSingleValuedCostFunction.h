#pragma once
#include "RgCostFunction.h"







namespace rg
{
	class RIGELOPTIMIZER_API SingleValuedCostFunction : public CostFunction
	{
	public:
		using Self = SingleValuedCostFunction;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		using SuperClass = CostFunction;
		rgClassNameMacro(SingleValuedCostFunction);

		using ParameterType = VectorXf;
		using MeasureType = float;
		using DerivativeType = VectorXf;

	public:
		void setScales(const VectorXf& scales);
		VectorXf	getScales() const;

		void setDerivativeDelta(float val);
		float getDerivativeDelta() const;

	public:
		virtual float getValue(const ParameterType& param) const = 0;
		virtual void getDerivative(const ParameterType & parameters, DerivativeType & derivative) const;
		virtual void getValueAndDerivative(const ParameterType & parameters, float& value, DerivativeType & derivative) const;

	protected:
		SingleValuedCostFunction();
		virtual ~SingleValuedCostFunction();

	private:
		SingleValuedCostFunction(const Self &) = delete;
		void operator=(const Self &) = delete;

	protected:
		VectorXf	m_scales;
		float	m_DerivativeDelta;
	};
}