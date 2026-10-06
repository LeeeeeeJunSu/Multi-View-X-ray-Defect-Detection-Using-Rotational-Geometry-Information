#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgGradientDescentOptimizerBase.h"




namespace rg
{
	class RIGELOPTIMIZER_API RegularStepGradientDescentOptimizer : public GradientDescentOptimizerBase
	{
	public:
		using Self = RegularStepGradientDescentOptimizer;
		using SuperClass = GradientDescentOptimizerBase;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(RegularStepGradientDescentOptimizer);
		rgNewMacro(Self);

	public:
		virtual ~RegularStepGradientDescentOptimizer();

	public:
		float getMinimumStepLength() const;
		void setMinimumStepLength(float val);

		float getRelaxationFactor() const;
		void setRelaxationFactor(float val);

		float getCurrentLearningRateRelaxation() const;

	protected:
		void internalRun() override;
		void printSelf(std::wostream & os, Indent indent) const override;
		void advanceOneStep() override;
		void estimateLearningRate() override;
		void modifyGradientByScales() override;
		void modifyGradientByLearningRate() override;

	protected:
		RegularStepGradientDescentOptimizer();

	private:
		RegularStepGradientDescentOptimizer(const Self& rhs) = delete;
		Self& operator=(const Self& rhs) = delete;

	protected:
		float m_MinimumStepLength;
		float m_CurrentLearningRateRelaxation;
		float m_RelaxationFactor;
	};
}
