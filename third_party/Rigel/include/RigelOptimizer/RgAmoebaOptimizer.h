#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgSingleValuedVnlOptimizer.h"



namespace rg
{
	rgPointerDeclaration(AmoebaOptimizer);

	class RIGELOPTIMIZER_API AmoebaOptimizer : public SingleValuedVnlOptimizer
	{
	public:
		using Self = AmoebaOptimizer;
		using SuperClass = SingleValuedVnlOptimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(AmoebaOptimizer);
		rgNewMacro(Self);

	public:
		virtual ~AmoebaOptimizer();

	public:
		bool	getAutomaticInitialSimplex()const;
		void	setAutomaticInitialSimplex(bool val);

		VectorXf	getInitialSimplexDelta()const;
		void	setInitialSimplexDelta(const VectorXf& val);

	public:
		// Stopping condition
		double	getFunctionConvergenceTolerance() const;
		void	setFunctionConvergenceTolerance(double val);

		double	getParameterConvergenceTolerance() const;
		void	setParameterConvergenceTolerance(double val);

	public:
		float  getCurrentValue() const;

	public:
		void setCostFunction(CostFunctionPtr costFunction) override;
		void stop();

	protected:
		void printSelf(std::wostream & os, Indent indent) const override;

		void internalRun() override;

		void checkPrecondition();

	protected:
		AmoebaOptimizer();

	protected:
		void OnFunctionEvaluationIteration(int iteration, const VectorXf& x, double fx) override;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};


}
