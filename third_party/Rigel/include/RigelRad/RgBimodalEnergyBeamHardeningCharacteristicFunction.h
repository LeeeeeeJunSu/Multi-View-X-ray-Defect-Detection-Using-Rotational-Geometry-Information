#pragma once
#include "RgBeamHardeningCharacteristicFunction.h"




namespace rg
{
	namespace rad
	{
		class RIGELRAD_API BimodalEnergyBeamHardeningCharacteristicFunction : public BeamHardeningCharacteristicFunction
		{
		public:
			using Self = BimodalEnergyBeamHardeningCharacteristicFunction;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			static Pointer New(double mu1, double mu2, double alpha, double offset) { return Pointer(new Self(mu1, mu2, alpha, offset)); }
			rgClassNameMacro(BimodalEnergyBeamHardeningCharacteristicFunction);

		public:
			virtual ~BimodalEnergyBeamHardeningCharacteristicFunction();

		public:
			void estimateParameter();
			void setParameter(double mu1, double mu2, double alpha, double offset);
			double evaluatePoly(double thickness) const override;
			double evaluateMono(double thickness) const override;
			ProjectionLinearizationFunctionPtr getCorrectionFunction(double mu_linear = 0.0) const  override;
			virtual double getMaximumThickness() const override;
			void setOffsetCorrection(bool val);
			bool getOffsetCorrection() const;

		public:
			double getMu1() const { return m_mu1; }
			double getMu2() const { return m_mu2; }
			double getAlpha() const { return m_alpha; }
			double getOffset() const { return m_offset; }
			double getMuLinear() const override;
			RgSignal<void(float)>& ProgressEvent() { return m_progress; }
			

		private:
			BimodalEnergyBeamHardeningCharacteristicFunction();
			BimodalEnergyBeamHardeningCharacteristicFunction(double mu1, double mu2, double alpha, double offset);

		private:
			BimodalEnergyBeamHardeningCharacteristicFunction(const Self&) = delete;
			BimodalEnergyBeamHardeningCharacteristicFunction& operator=(const Self&) = delete;

		private:
			double getMinimumAttenuation() const;
			void printSelf(std::wostream& os, Indent indent) const;

		private:
			RgSignal<void(float)> m_progress;
			double m_mu1;
			double m_mu2;
			double m_alpha;
			bool m_offsetCorrection;
			double m_offset;
		};
	}
}