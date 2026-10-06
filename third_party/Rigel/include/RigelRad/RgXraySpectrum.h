#pragma once



namespace rg
{
	namespace rad
	{
		class XrayFilterMaterialInfo
		{
		public:
			XrayFilterMaterialInfo() = default;
			XrayFilterMaterialInfo(const String& name, double thicknessMM)
				: name(name), thicknessMM(thicknessMM) {
			}
			~XrayFilterMaterialInfo() {}
			bool operator==(const XrayFilterMaterialInfo& other) const { return (name == other.name) && (thicknessMM == other.thicknessMM); }
			bool operator!=(const XrayFilterMaterialInfo& other) const { return !(*this == other); }
			XrayFilterMaterialInfo& operator=(const XrayFilterMaterialInfo& other) {
				if (this != &other) {
					name = other.name;
					thicknessMM = other.thicknessMM;
				}
				return *this;
			}
		public:
			// Serialization
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const
			{
				archive(rgMakeNvp2("name", name));
				archive(rgMakeNvp2("thicknessMM", thicknessMM));
			}
			template <typename Archive>
			void load(Archive& archive, const uint version)
			{
				archive(rgMakeNvp2("name", name));
				archive(rgMakeNvp2("thicknessMM", thicknessMM));
			}
		public:
			String name;
			double thicknessMM = 0.0;
		};

		RIGELRAD_API std::ostream& operator<<(std::ostream& os, const XrayFilterMaterialInfo& spec);
		RIGELRAD_API std::wostream& operator<<(std::wostream& os, const XrayFilterMaterialInfo& spec);



		rgPointerDeclaration(XraySpectrum);
		class RIGELRAD_API XraySpectrum
		{
		public:
			using Self = XraySpectrum;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);

		public:
			virtual ~XraySpectrum() = default;

		public:
			Pointer copy() const;
			void copyOf(const Self* val);
			bool equals(const Self* val) const;

		public:
			void initialize(double minEnergyKeV, double energyBinKeV, size_t numOfBins);
			void cleanUp() { spectrum.clear(); m_minEnergyKeV = 1.0; m_energyBinKeV = 1.0; }

			size_t numOfBins() const { return spectrum.size(); }
			double minEnergyKeV() const { return m_minEnergyKeV; }
			double energyBinKeV() const { return m_energyBinKeV; }
			double maxEnergyKeV() const {
				int n = (std::max)(0, (int)spectrum.size() - 1);
				return m_minEnergyKeV + m_energyBinKeV * static_cast<double>(n);
			}
			void addBin(size_t bin, double count = 1.0);
			void zeroBin();
			const std::vector<double>& getSpectrum() const { return spectrum; }
			const void setSpectrum(const std::vector<double>& spec);

			void normalize();
			double representativeEnergy(int binIndex) const;

			// N개씩 묶어 더 큰 bin으로 재구성 (새 객체 반환)
			Pointer rebinByFactor(std::size_t factor) const;
			double effectiveEnergyKeV() const;

		public:
			void addFilter(const XrayFilterMaterialInfo& filterInfo);
			void clearFilter();
			void setFilterList(const std::vector<XrayFilterMaterialInfo>& filters);
			void removeFilterAt(size_t index);

		public:
			// Serialization
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const
			{
				archive(rgMakeNvp2("MinEnergyKeV", m_minEnergyKeV));
				archive(rgMakeNvp2("EnergyBinKeV", m_energyBinKeV));
				archive(rgMakeNvp2("Spectrum", spectrum));
				archive(rgMakeNvp2("FilterList", filterList));
			}
			template <typename Archive>
			void load(Archive& archive, const uint version)
			{
				archive(rgMakeNvp2("MinEnergyKeV", m_minEnergyKeV));
				archive(rgMakeNvp2("EnergyBinKeV", m_energyBinKeV));
				archive(rgMakeNvp2("Spectrum", spectrum));
				archive(rgMakeNvp2("FilterList", filterList));
			}

		private:
			XraySpectrum() = default;

		public:
			std::vector<double> spectrum; // keV 단위
			double m_minEnergyKeV = 1.0;
			double m_energyBinKeV = 1.0;
			std::vector<XrayFilterMaterialInfo> filterList;
		};

		// 출력 연산자 구현
		RIGELRAD_API std::ostream& operator<<(std::ostream& os, const XraySpectrum& spec);
		RIGELRAD_API std::wostream& operator<<(std::wostream& os, const XraySpectrum& spec);
		RIGELRAD_API XraySpectrumPtr loadSpectrumData(const String& filename);
		RIGELRAD_API void saveSpectrumData(const String& filename, XraySpectrumPtr data);

		RIGELRAD_API XraySpectrumPtr loadFromSpetkrFile(const String& filename);


	}
}
