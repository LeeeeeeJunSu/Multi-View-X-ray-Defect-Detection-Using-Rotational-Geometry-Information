#pragma once
#include "RigelOptimizer/RgMultipleValuedOptimizer.h"





namespace rg
{
	class MultipleValuedVnlCostFunctionAdaptor;


	class RIGELOPTIMIZER_API MultipleValuedVnlOptimizer : public MultipleValuedOptimizer
	{
	public:
		using Self = MultipleValuedVnlOptimizer;

		using SuperClass = MultipleValuedOptimizer;

		using Pointer = std::shared_ptr<Self>;

		using CostFunctionAdaptor = MultipleValuedVnlCostFunctionAdaptor;

		using CostFunctionAdaptorPointer = std::shared_ptr<CostFunctionAdaptor>;

		rgClassNameMacro(MultipleValuedVnlOptimizer);


	public:
		virtual void setCostFunction(CostFunctionPtr costFunction) = 0;
	
		void setUseCostFunctionGradient(bool);
		
		bool getUseCostFunctionGradient() const;

	public:
		const VectorXf&		getCachedValue() const;
		
		const DerivativeType&	getCachedDerivative() const;
		
		const ParameterType&	getCachedCurrentPosition() const;


	protected:
		void printSelf(std::wostream & os, Indent indent) const override;

		void setCostFunctionAdaptor(CostFunctionAdaptorPointer adaptor);

		CostFunctionAdaptorPointer getCostFunctionAdaptor() const;

	public:
		virtual ~MultipleValuedVnlOptimizer();

	protected:
		MultipleValuedVnlOptimizer();

	private:
		void OnFunctionEvaluationIteration(int iteration, const VectorXf& x, const VectorXf& fx);

		void OnFunctionAndGradientEvaluationIteration(int iteration, const VectorXf& x, const VectorXf& fx);

	protected:
		bool m_UseGradient;
		CostFunctionAdaptorPointer m_CostFunctionAdaptor;

		mutable VectorXf	m_CachedCurrentPosition;
		mutable VectorXf m_CachedValue;
		mutable DerivativeType m_CachedDerivative;
	};
}