#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelCore/RgObject.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(Nps);

	enum class NpsNormalization
	{
		Nps,
		Nnps
	};

	class RIGELANALYSIS_API Nps : public Object
	{
	public:
		using Self = Nps;
		using Pointer = NpsPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Nps);

	public:
		~Nps() override;

		void initialize(
			const std::vector<double>& frequencyLpPerMm,
			const std::vector<double>& values,
			double measurementPitchMm,
			NpsNormalization normalization);

		const std::vector<double>& getFrequencyLpPerMm() const;
		const std::vector<double>& getValues() const;
		double getMeasurementPitchMm() const;
		NpsNormalization getNormalization() const;

		NpsPtr copy() const;
		String validate() const;
		void save(const String& filename) const;
		static NpsPtr load(const String& filename);

	protected:
		Nps();

	private:
		std::vector<double> m_frequencyLpPerMm;
		std::vector<double> m_values;
		double m_measurementPitchMm;
		NpsNormalization m_normalization;
	};
}
