#pragma once
#include "RigelCore/RgVectorX.h"
#include "RigelCore/RgSignal.hpp"
#include "RgOptimizerScaleEstimator.h"


namespace rg
{
	enum class ScaleEstimationType { NoEstimation, FirstIteration, EveryIteration };




	class RIGELOPTIMIZER_API Optimizer : public Object
	{
	public:
		using Self = Optimizer;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(Optimizer);
		using ScalesEstimatorType = OptimizerParameterScaleEstimator;
		using ScalesEstimatorPointer = typename OptimizerParameterScaleEstimator::Pointer;

	public:
		uint getMaximumNumberOfIteration() const;
		void setMaximumNumberOfIteration(int val);
		uint getCurrentIteration() const;
		uint getNumberOfFunctionEval() const;

	public:
		virtual VectorXf	getInitialPosition() const;
		virtual void setInitialPosition(const VectorXf & val);
		virtual VectorXf	getCurrentPosition() const;
		virtual void setCurrentPosition(const VectorXf& val);
		virtual String getStopConditionDescription() const;
		OptimizerStopContition getStopCondition() const;

	public:
		void setScales(const VectorXf& val);
		const VectorXf& getScales() const;
		const VectorXf& getInverseScales() const;
		bool scaleInitialized() const;
		void setScalesEstimator(ScalesEstimatorPointer val);

	public:
		virtual void clearHistory();
		size_t getNumberOfHistory() const;
		const VectorXf& getPositionHistory(size_t idx) const;

	public:
		void run();

	public:
		virtual void internalRun() = 0;
		RgSignal<void()> StartEvent;
		RgSignal<void()> EndEvent;
		RgSignal<void(size_t iteration, const VectorXf& position)> IterationEvent;

	protected:
		virtual void printSelf(std::wostream& os, Indent indent) const;

		virtual size_t getNumOfParameters() const = 0;

	protected:
		Optimizer();
		virtual ~Optimizer();

	protected:
		uint	m_currentIteration;
		VectorXf	m_initialPosition;
		VectorXf	m_CurrentPosition;
		VectorXf	m_scales;
		VectorXf	m_inverseScales;
		uint m_maxNumOfIteration;
		mutable uint m_numOfFuncEval;
		std::vector<VectorXf>	m_positionHistory;
		ScalesEstimatorPointer m_scalesEstimator;
		ScaleEstimationType m_scaleEstimationPeriod;
		bool m_ScalesAreIdentity;
		String m_StopConditionDescription;
		OptimizerStopContition m_StopCondition;
	};
}



