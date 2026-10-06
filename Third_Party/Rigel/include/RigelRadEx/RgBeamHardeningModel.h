#pragma once
#include "RigelRad/RgProjectionLinearizationFunction.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(BeamHardeningModel);

		class RIGELRADEX_API BeamHardeningModel : public rg::Object
		{
		public:
			using Self = BeamHardeningModel;  ///< The self >
			using Pointer = std::shared_ptr<Self>;  ///< The pointer >
			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(BeamHardeningModel);
			rgNewMacro(Self);

		public:
			BeamHardeningModel();
			virtual ~BeamHardeningModel();

		public:
			bool equals(const Self* other) const;
			void copyOf(const Self* other);
			Pointer copy() const;

		public:
			void setMaterialName(const String& val);
			String getMaterialName() const;

			void setMaxEnergy(double val);
			double getMaxEnergy() const;
			
			void addFilter(const String& name, double thickness);
			void clearFilters();
			String getFilterNameAt(size_t idx) const;
			double getFilterThicknessAt(size_t idx) const;
			size_t getNumFilters() const;

		public:
			// Attenuation 정보는 동등성 비교에서 제외된다.
			void setAttenuationCoefficient(double val);
			double getAttenuationCoefficient() const;


			void setTimeStamp(const rg::Time& time);
			rg::Time getTimeStamp() const;

		public:
			void setProjectionLinearizationFunction(ProjectionLinearizationFunctionPtr val);
			ProjectionLinearizationFunctionPtr getProjectionLinearizationFunction() const;

		public:
			// Serialization
			friend class cereal::access;
			template <typename Archive>	void save(Archive& archive, const uint version) const;
			template <typename Archive>	void load(Archive& archive, const uint version);

			// --- INI IO ---
			bool loadFromIni(const String& filename);
			bool saveToIni(const String& filename) const;

		private:
			void printSelf(std::wostream& os, rg::Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}