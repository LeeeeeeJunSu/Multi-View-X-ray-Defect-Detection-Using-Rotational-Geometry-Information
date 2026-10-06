#pragma once
#include "RigelRad/RgXraySpectrum.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ScatterModel);
		class RIGELRADEX_API ScatterModel : public Object
		{
		public:
			using Self = ScatterModel;  ///< The self >
			using Pointer = std::shared_ptr<Self>;  ///< The pointer >
			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(ScatterModel);
			rgNewMacro(Self);
			static Pointer New(size_t numGroups, size_t numSheet)
			{
				return std::make_shared<Self>(numGroups, numSheet);
			}

		public:
			ScatterModel();
			ScatterModel(size_t numGroups, size_t numSheet);
			virtual ~ScatterModel();

		public:
			bool equals(const Self* other) const;
			void copyOf(const Self* other);
			Pointer copy() const;

		public:
			size_t getNumGroups() const;
			size_t getNumSheets() const;

			double getSheetThickness() const;
			void setSheetThickness(double val);

			void setMaterialName(const String& val);
			String getMaterialName() const;

			void setMaxEnergy(double val);
			double getMaxEnergy() const;

			void setSDD(double val);
			double getSDD() const;

			void setSOD(double val);
			double getSOD() const;

			void addFilter(const String& name, double thickness);
			void clearFilters();
			String getFilterNameAt(size_t idx) const;
			double getFilterThicknessAt(size_t idx) const;
			size_t getNumFilters() const;

			void setTotalEnergy(double val);
			double getTotalEnergy() const;

			void setTimeStamp(const rg::Time& time);
			rg::Time getTimeStamp() const;

		public:
			double getLinearAttenuationCoefficientAtEffectiveEnergyPerMm() const;
			void setLinearAttenuationCoefficientAtEffectiveEnergyPerMm(double val);

			// Compatibility API. The value is a linear attenuation coefficient [1/mm].
			double getAttenuationCoefficientAtEffectiveEnergy();
			void setAttenuationCoefficientAtEffectiveEnergy(double val);

			void setAmplitudeFactorParametersOfGroup(size_t groupIdx, const RgVec3f& val);
			RgVec3f getAmplitudeFactorParametersOfGroup(size_t groupIdx) const;

			void setFormFactorParametersOfGroup(size_t groupIdx, const RgVec3f& val);
			RgVec3f getFormFactorParametersOfGroup(size_t groupIdx) const;

			void setThicknessOfGroup(size_t groupIdx, double val);
			double getThicknessOfGroup(size_t groupIdx) const;

			void setPrimaryEnergyOfSheet(size_t sheetIdx, double val);
			double getPrimaryEnergyOfSheet(size_t sheetIdx) const;

			void setScatterEnergyOfSheet(size_t sheetIdx, double val);
			double getScatterEnergyOfSheet(size_t sheetIdx) const;



		public:
			// Serialization
			friend class cereal::access;
			template <typename Archive>	void save(Archive& archive, const uint version) const;
			template <typename Archive>	void load(Archive& archive, const uint version);

			// --- INI IO ---
			bool loadFromIni(const String& filename);
			bool saveToIni(const String& filename) const;

		private:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;	
		};


		RIGELRADEX_API
		std::vector<float> evaluateScatterPsf(
			ScatterModelPtr scatterParam,
			int sheetNo,
			float pixelPitchMM,
			size_t psfSize);


		//RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const rg::rad::ScatterModel& p);
	}
}



