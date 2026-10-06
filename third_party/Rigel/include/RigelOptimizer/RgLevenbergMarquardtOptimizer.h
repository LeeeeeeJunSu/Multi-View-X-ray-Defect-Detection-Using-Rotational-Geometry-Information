#pragma once
#include "RgMultipleValuedVnlOptimizer.h"






namespace rg
{
	class RIGELOPTIMIZER_API LevenbergMarquardtOptimizer : public MultipleValuedVnlOptimizer
	{
	public:
		using Self = LevenbergMarquardtOptimizer;
		
		using SuperClass = MultipleValuedVnlOptimizer;
		
		using Pointer = std::shared_ptr<Self>;
		
		rgClassNameMacro(LevenbergMarquardtOptimizer);
		
		rgNewMacro(Self);

	public:
		virtual ~LevenbergMarquardtOptimizer();

	public:
		void setCostFunction(CostFunctionPtr costFunction) override;

		void setXTolerance(float val);
		float getXTolerance() const;

		void setYTolerance(float val);
		float getYTolerance() const;

		void setGradientTolerance(float val);
		float getGradientTolerance() const;

		float getInitialStepLength();
		void setInitialStepLength(float val);

	public:
		String getStopConditionDescription() const;

		VectorXf	getCurrentValue() const { return getCachedValue(); }

		
	protected:
		void internalRun() override;

	protected:
		LevenbergMarquardtOptimizer();

	protected:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}