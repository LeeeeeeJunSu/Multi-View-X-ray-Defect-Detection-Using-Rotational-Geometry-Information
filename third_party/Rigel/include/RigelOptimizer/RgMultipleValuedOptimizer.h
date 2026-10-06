#pragma once
#include "RgOptimizer.h"
#include "RgMultipleValuedCostFunction.h"



namespace rg
{
	class RIGELOPTIMIZER_API   MultipleValuedOptimizer : public Optimizer
	{
	public:
		using Self = MultipleValuedOptimizer;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(MultipleValuedOptimizer);

	public:
		using CostFunctionType = MultipleValuedCostFunction;
		using CostFunctionPtr = CostFunctionType::Pointer;
		using DerivativeType = CostFunctionType::DerivativeType;
		using ParameterType = CostFunctionType::ParameterType;

	public:
		virtual void setCostFunction(CostFunctionPtr costFunction);
		virtual CostFunctionPtr	getCostFunction() const;

	public:
		const VectorXf& getCostHistory(int iter) const;
		const DerivativeType& getGradientHistory(int iter) const;
		void clearHistory() override;

		float getYTolerance() const;
		void setYTolerance(float val);

		float getXTolerance() const;
		void setXTolerance(float val);

	protected:
		MultipleValuedOptimizer();
		virtual ~MultipleValuedOptimizer();
		void printSelf(std::wostream& os, Indent indent) const override;

		void OnStart();

		size_t getNumOfParameters() const override;

	private:
		MultipleValuedOptimizer(const Self &) = delete;
		void operator=(const Self &) = delete;

	protected:
		CostFunctionPtr	m_costFunction;
		std::vector<VectorXf> m_costHistory;
		std::vector<DerivativeType> m_gradientHistory;
		float m_YTolerance;
		float m_XTolerance;
	};
}
