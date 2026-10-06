#pragma once
#include "RigelCore/RgVectorX.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ObjectScatterCorrectionParameter);
		class RIGELRADEX_API ObjectScatterCorrectionParameter : public Object
		{
		public:
			using Self = ObjectScatterCorrectionParameter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ObjectScatterCorrectionParameter);
			rgNewMacro(Self);
			static Pointer New(const rg::VectorXf& coeff, double downRegFactor) { return Pointer(new Self(coeff, downRegFactor)); }

		public:
			virtual ~ObjectScatterCorrectionParameter();

		public:
			const rg::VectorXf& getScatterCorrectionCoefficients() const;
			void setScatterCorrectionCoefficients(const rg::VectorXf& val);

			double getScatterDownregularizationFactor() const;
			void setScatterDownregularizationFactor(double val);

		private:
			ObjectScatterCorrectionParameter();
			ObjectScatterCorrectionParameter(const rg::VectorXf& coeff, double downRegFactor);

		private:
			rg::VectorXf m_scatterCorrectionCoefficients;
			double m_scatterDownregularizationFactor;
			static const uint NumOfParameter;
		};
	}
}


