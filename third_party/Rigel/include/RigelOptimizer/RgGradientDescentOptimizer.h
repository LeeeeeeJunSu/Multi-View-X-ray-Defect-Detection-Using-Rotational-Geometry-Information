#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgGradientDescentOptimizerBase.h"





namespace rg
{
	class RIGELOPTIMIZER_API GradientDescentOptimizer : public GradientDescentOptimizerBase
	{
	public:
		using Self = GradientDescentOptimizer;
		using SuperClass = GradientDescentOptimizerBase;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(GradientDescentOptimizer);
		rgNewMacro(Self);

	public:
		virtual ~GradientDescentOptimizer();
		

	public:
		float getLearningRate() const;
		void setLearningRate(float val);

	protected:
		void printSelf(std::wostream & os, Indent indent) const override;
		void internalRun() override;
		void advanceOneStep(void);

	protected:
		GradientDescentOptimizer();

	private:
		GradientDescentOptimizer(const Self& rhs) = delete;
		Self& operator=(const Self& rhs) = delete;
	};
}