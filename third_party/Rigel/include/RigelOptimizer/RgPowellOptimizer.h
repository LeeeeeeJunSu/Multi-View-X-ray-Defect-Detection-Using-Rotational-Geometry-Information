#pragma once
#include "RigelCore/RgVectorX.h"
#include "RgGradientDescentOptimizerBase.h"



namespace rg
{
	class RIGELOPTIMIZER_API PowellOptimizer : public SingleValuedOptimizer
	{
	public:
		using Self = PowellOptimizer;
		using SuperClass = SingleValuedOptimizer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(PowellOptimizer);
		rgNewMacro(Self);

	public:
		virtual ~PowellOptimizer();

	protected:
		PowellOptimizer();

	public:
		
		void stop();

	public:
		float getStepLength() const { return m_StepLength; }
		void setStepLength(float val) { m_StepLength = val; }

		uint getMaximumLineIteration() const { return m_MaximumLineIteration; }
		void setMaximumLineIteration(uint val) { m_MaximumLineIteration = val; }

	protected:
		void internalRun() override;
		void printSelf(std::wostream & os, Indent indent) const override;

	private:
		void setLine(const VectorXf& origin, const VectorXf& direction);

		void setSpaceDimension(uint dim);

		void setCurrentLinePoint(float x, float fx);

		float getLineValue(float x) const;

		float getLineValue(float x, VectorXf & tempCoord) const;

		void Swap(float * a, float * b) const;

	private:
		void LineBracket(float * ax, float * bx, float * cx, float * fa, float * fb, float * fc);

		void LineBracket(float * ax, float * bx, float * cx, float * fa, float * fb, float * fc, VectorXf& tempCoord);

		void
			BracketedLineOptimize(
				float   ax,
				float   bx,
				float   cx,
				float   fa,
				float   fb,
				float   fc,
				float * extX,
				float * extVal);

		void
			BracketedLineOptimize(
				float           ax,
				float           bx,
				float           cx,
				float           fa,
				float           fb,
				float           fc,
				float *         extX,
				float *         extVal,
				VectorXf & tempCoord);

	private:
		PowellOptimizer(const Self& rhs) = delete;
		Self& operator=(const Self& rhs) = delete;

	private:
		uint m_CurrentLineIteration;
		uint m_MaximumLineIteration;
		uint m_SpaceDimension;
		VectorXf m_LineOrigin;
		VectorXf m_LineDirection;
		float m_CurrentCost;
		float m_StepLength;
		bool m_Stop;
	};


}