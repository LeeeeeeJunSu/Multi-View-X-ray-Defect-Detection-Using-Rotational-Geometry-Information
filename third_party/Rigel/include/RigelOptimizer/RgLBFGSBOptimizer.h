#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgSingleValuedVnlOptimizer.h"



namespace rg
{
	rgPointerDeclaration(LBFGSBOptimizer);

	class RIGELOPTIMIZER_API LBFGSBOptimizer : public SingleValuedVnlOptimizer
	{
	public:
		using Self = LBFGSBOptimizer;
		using SuperClass = SingleValuedVnlOptimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(LBFGSBOptimizer);
		rgNewMacro(Self);

	public:
		enum BoundSelectionValue
		{
			Unbounded = 0,
			LowerBounded = 1,
			BothBounded = 2,
			UpperBounded = 3
		};

		using BoundSelectionType = std::vector<long>;

	public:
		virtual ~LBFGSBOptimizer();

	public:
		void setCostFunction(CostFunctionPtr costFunction) override;

	public:
		VectorXf getLowerBound() const;
		void setLowerBound(const VectorXf& val);

		VectorXf getUpperBound() const;
		void setUpperBound(const VectorXf& val);

		BoundSelectionType getBoundSelection() const;
		void setBoundSelection(const BoundSelectionType& val);

		void setBounds(const VectorXf& lowerBound, const VectorXf& upperBound);

	public:
		double getCostFunctionConvergenceFactor() const;
		void setCostFunctionConvergenceFactor(double val);

		double getProjectedGradientTolerance() const;
		void setProjectedGradientTolerance(double val);

		uint getMaximumNumberOfEvaluation() const;
		void setMaximumNumberOfEvaluation(uint val);

		uint getMaximumNumberOfCorrection() const;
		void setMaximumNumberOfCorrection(uint val);

		double getInfinityNormOfProjectedGradient() const;

	protected:
		LBFGSBOptimizer();

	protected:
		void internalRun() override;
		void printSelf(std::wostream& os, Indent indent) const override;
		void checkPrecondition();

	protected:
		void OnFunctionEvaluationIteration(int iteration, const VectorXf& x, double fx) override;

	private:
		LBFGSBOptimizer(const Self& rhs) = delete;
		Self& operator=(const Self& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
