#pragma once
#include "RgSingleValuedCostFunction.h"



namespace rg
{
	rgPointerDeclaration(BoundPenaltyCostFunction);

	/// @ingroup OptimizerClass
	/// @brief	A cost function decorator that adds a quadratic exterior penalty for
	/// 		parameter box bounds to an inner cost function.
	/// 		Inside the bounds the value and derivative are identical to the inner
	/// 		cost function. Outside the bounds a penalty proportional to the squared
	/// 		normalized bound violation is added, which softly constrains optimizers
	/// 		that do not support box constraints natively.
	class RIGELOPTIMIZER_API BoundPenaltyCostFunction : public SingleValuedCostFunction
	{
	public:
		using Self = BoundPenaltyCostFunction;
		using SuperClass = SingleValuedCostFunction;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(BoundPenaltyCostFunction);
		rgNewMacro(Self);

	public:
		virtual ~BoundPenaltyCostFunction();

	public:
		void setCostFunction(SingleValuedCostFunction::Pointer val);
		SingleValuedCostFunction::Pointer getCostFunction() const;

		void setBounds(const VectorXf& lowerBound, const VectorXf& upperBound);
		VectorXf getLowerBound() const;
		VectorXf getUpperBound() const;

		/// @brief	Sets the penalty weight applied to the squared normalized bound violation.
		/// 		The violation is normalized by the bound range of each parameter, so the
		/// 		penalty is dimensionless. The weight must be chosen relative to the scale
		/// 		of the inner cost function value.
		void setPenaltyWeight(float val);
		float getPenaltyWeight() const;

		float getPenaltyValue(const VectorXf& param) const;

	public:
		size_t getNumOfParameters() const override;
		bool hasGradient() const override;
		float getValue(const VectorXf& param) const override;
		void getDerivative(const VectorXf& parameters, VectorXf& derivative) const override;
		void getValueAndDerivative(const VectorXf& parameters, float& value, VectorXf& derivative) const override;

	protected:
		BoundPenaltyCostFunction();
		void printSelf(std::wostream& os, Indent indent) const override;

	private:
		void checkPrecondition(const VectorXf& param) const;
		void addPenaltyDerivative(const VectorXf& param, VectorXf& derivative) const;

	private:
		BoundPenaltyCostFunction(const Self&) = delete;
		Self& operator=(const Self&) = delete;

	private:
		SingleValuedCostFunction::Pointer m_costFunction;
		VectorXf m_lowerBound;
		VectorXf m_upperBound;
		float m_penaltyWeight;
	};
}
