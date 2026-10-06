#pragma once
#include "RgBeamHardeningCharacteristicFunction.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(PolynomialBeamHardeningCharacteristicFunction);
		class RIGELRAD_API PolynomialBeamHardeningCharacteristicFunction : public BeamHardeningCharacteristicFunction
		{
		public:
			using Self = PolynomialBeamHardeningCharacteristicFunction;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			static Pointer New(const rg::PolynomialFunction<double>& func, double maxThickness) { return Pointer(new Self(func, maxThickness)); }
			rgClassNameMacro(PolynomialBeamHardeningCharacteristicFunction);

		public:
			virtual ~PolynomialBeamHardeningCharacteristicFunction();

		public:
			void setPolynomialDegree(uint val);
			uint getPolynomialDegree() const;
			void setOffsetCorrection(bool val);
			bool getOffsetCorrection() const;
			void estimateParameter() override;
			void setParameter(const rg::PolynomialFunction<double>& func, double maxThickness);
			virtual double getMaximumThickness() const { return m_maxThickness; }
			double getMuLinear() const override;

		public:
			double evaluatePoly(double thickness) const override;
			double evaluateMono(double thickness) const override;
			ProjectionLinearizationFunctionPtr getCorrectionFunction(double mu_linear = 0.0) const  override;

		public:
			const rg::PolynomialFunction<double>& getPolynomial() const { return m_function; }

		private:
			PolynomialBeamHardeningCharacteristicFunction();
			PolynomialBeamHardeningCharacteristicFunction(const rg::PolynomialFunction<double>& func, double maxThickness);

		private:
			PolynomialBeamHardeningCharacteristicFunction(const Self&) = delete;
			PolynomialBeamHardeningCharacteristicFunction& operator=(const Self&) = delete;

		protected:
			virtual void printSelf(std::wostream& os, Indent indent) const;

		private:
			uint m_polynomialDegree;
			bool m_offsetCorrection;
			rg::PolynomialFunction<double> m_function;
			RgSignal<void(float)> m_progress;
			double m_a;
			double m_b;
			double m_maxThickness;
		};

	}
}
