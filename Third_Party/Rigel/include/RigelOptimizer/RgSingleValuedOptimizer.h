#pragma once
#include "RgOptimizer.h"
#include "RgSingleValuedCostFunction.h"



namespace rg
{
	class RIGELOPTIMIZER_API  SingleValuedOptimizer : public Optimizer
	{
	public:
		using Self = SingleValuedOptimizer;
		using SuperClass = Optimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(SingleValuedOptimizer);

	public:
		using CostFunctionType = SingleValuedCostFunction;
		using CostFunctionPtr = CostFunctionType::Pointer;

	public:
		virtual void setCostFunction(CostFunctionPtr costFunction);
		virtual CostFunctionPtr	getCostFunction() const;
		virtual float getValue(const VectorXf& parameters) const;

	public:
		float getCostHistory(size_t iter) const;
		bool supportGradientHistory() const;
		const VectorXf& getGradientHistory(size_t iter) const;
		void clearHistory() override;

		float getYTolerance() const;
		void setYTolerance(float val);

		float getXTolerance() const;
		void setXTolerance(float val);

	protected:
		SingleValuedOptimizer();
		virtual ~SingleValuedOptimizer();
		void printSelf(std::wostream& os, Indent indent) const override;
		void OnStart();
		size_t getNumOfParameters() const override;

	private:
		SingleValuedOptimizer(const Self &) = delete;
		void operator=(const Self &) = delete;

	protected:
		CostFunctionPtr		 m_costFunction;
		std::vector<float>	 m_costHistory;
		std::vector<VectorXf> m_gradientHistory;
		float m_YTolerance;
		float m_XTolerance;
	};
}
