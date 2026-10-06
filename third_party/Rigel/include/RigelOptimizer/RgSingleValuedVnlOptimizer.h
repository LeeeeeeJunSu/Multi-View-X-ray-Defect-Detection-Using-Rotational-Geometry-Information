#pragma once
#include "RgSingleValuedOptimizer.h"





namespace rg
{
	class SingleValuedVnlCostFunctionAdaptor;


	class RIGELOPTIMIZER_API SingleValuedVnlOptimizer : public SingleValuedOptimizer
	{
	public:
		using Self = SingleValuedVnlOptimizer;
		using SuperClass = SingleValuedOptimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(SingleValuedVnlOptimizer);

	public:
		using CostFunctionAdaptor = SingleValuedVnlCostFunctionAdaptor;
		using CostFunctionAdaptorPointer = std::shared_ptr<CostFunctionAdaptor>;

	public:
		virtual ~SingleValuedVnlOptimizer();


	public:
		void setCostFunction(CostFunctionPtr costFunction) override;


	public:
		double	getCachedValue() const;

		const VectorXf&	getCachedDerivative() const;

		const VectorXf&	getCachedCurrentPosition() const;

	protected:
		virtual void OnFunctionEvaluationIteration(int iteration, const VectorXf& x, double fx);


	protected:
		void printSelf(std::wostream & os, Indent indent) const override;

		void setCostFunctionAdaptor(CostFunctionAdaptorPointer adaptor);

		CostFunctionAdaptorPointer getCostFunctionAdaptor() const;


	protected:
		SingleValuedVnlOptimizer();

	protected:
		CostFunctionAdaptorPointer m_CostFunctionAdaptor;
		mutable double m_CachedValue;
		mutable VectorXf	m_CachedCurrentPosition;
		mutable VectorXf m_CachedDerivative;
		int		m_numberOfFunctionEvaluations;
	};
}