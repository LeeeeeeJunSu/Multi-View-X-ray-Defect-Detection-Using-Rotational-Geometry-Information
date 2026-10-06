#pragma once
#include "RigelAnalysis/RgAnalysisDef.h"
#include "RigelCore/RgObject.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(Mtf);

	enum class MtfAngleValidity
	{
		Unknown,
		Valid,
		Invalid
	};

	/**
	 * @brief 저장 및 교환 가능한 1차원 MTF 곡선과 측정 조건을 보관한다.
	 */
	class RIGELANALYSIS_API Mtf : public Object
	{
	public:
		using Self = Mtf;
		using Pointer = MtfPtr;
		rgNewMacro(Self);
		rgClassNameMacro(Mtf);

	public:
		~Mtf() override;

		void initialize(
			const std::vector<double>& frequencyLpPerMm,
			const std::vector<double>& values,
			double measurementPitchMm,
			bool includesPixelAperture,
			MtfAngleValidity angleValidity = MtfAngleValidity::Unknown);

		const std::vector<double>& getFrequencyLpPerMm() const;
		const std::vector<double>& getValues() const;
		double getMeasurementPitchMm() const;
		bool getIncludesPixelAperture() const;
		MtfAngleValidity getAngleValidity() const;

		MtfPtr copy() const;
		String validate() const;
		void save(const String& filename) const;
		static MtfPtr load(const String& filename);

	protected:
		Mtf();

	private:
		std::vector<double> m_frequencyLpPerMm;
		std::vector<double> m_values;
		double m_measurementPitchMm;
		bool m_includesPixelAperture;
		MtfAngleValidity m_angleValidity;
	};
}
