#pragma once
#include "RgSingleValuedOptimizer.h"




namespace rg
{
	class RIGELOPTIMIZER_API GradientDescentOptimizerBase : public SingleValuedOptimizer
	{
	public:
		using Self = GradientDescentOptimizerBase;
		using SuperClass = SingleValuedOptimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(GradientDescentOptimizerBase);

	public:
		void stop();

	public:
		float getCurrentValue() const { return m_Value; }
		VectorXf	getCurrentGradient() const { return m_Gradient; }
		VectorXf	getPreviousGradient() const { return m_PreviousGradient; }
		float	getLearningRate() const { return m_LearningRate; }

	public:
		// Stopping condition
		float getGradientTolerance() const;
		void setGradientTolerance(float val);

		float getInitialStepLength() const;
		void setInitialStepLength(float val);


	protected:
		void internalRun() override;
		virtual void beforeGradientCalculation() {}
		virtual void advanceOneStep() = 0;
		virtual void estimateLearningRate();
		virtual void modifyGradientByScales();
		virtual void modifyGradientByLearningRate();

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	protected:
		GradientDescentOptimizerBase();
		virtual ~GradientDescentOptimizerBase();

	protected:
		bool m_Stop;
		float m_Value;
		float m_GTolerance;
		float m_LearningRate;
		VectorXf m_Gradient;
		VectorXf m_PreviousGradient;
		float m_InitialStepSizeInPhysicalUnit;
	};
}