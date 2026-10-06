#pragma once
#include "RigelCore/RgVectorX.h"



namespace rg
{
	class OptimizerParameterScaleEstimator : public Object
	{
	public:
		using Self = OptimizerParameterScaleEstimator;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgClassNameMacro(OptimizerParameterScaleEstimator);

		using ScalesType = VectorXf;
		using ParameterType = VectorXf;

	public:
		virtual ScalesType estimateScales() = 0;

		virtual float estimateStepScale(const ParameterType & step) = 0;

		virtual float estimateMaximumStepSize() = 0;

	protected:
		OptimizerParameterScaleEstimator() = default;

		virtual ~OptimizerParameterScaleEstimator() = default;

		void printSelf(std::wostream& os, Indent indent) const override
		{
			SuperClass::printSelf(os, indent);
		}
	};
}