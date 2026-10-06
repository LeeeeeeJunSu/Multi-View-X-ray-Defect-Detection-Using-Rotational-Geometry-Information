#pragma once
#include "RigelRad/RgXraySpectrum.h"
#include "RigelRadEx/RgScatterModel.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ScatterKernel);
		rgPointerDeclaration(ScatterKernelGroup);
		rgPointerDeclaration(ScatterKernelStack);




		class RIGELRADEX_API ScatterKernel : public Object
		{
		public:
			using Self = ScatterKernel;  ///< The self >
			using Pointer = std::shared_ptr<Self>;  ///< The pointer >
			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(ScatterKernel);
			rgNewMacro(Self);
			static Pointer New(const std::vector<float>& data, float pitch);

		public:
			ScatterKernel();
			ScatterKernel(const std::vector<float>& data, float pitch);
			virtual ~ScatterKernel();

		public:
			bool equals(const Self* other) const;
			void copyOf(const Self* other);
			Pointer copy() const 
			{
				auto newKernel = Self::New();
				newKernel->copyOf(this);
				return newKernel;
			}

		public:
			// PSF 이미지로부터 커널 빌드
			void buildFromPSFImage(RgImage2f* psfImage);

			// 산란 측정의 기본 재질에 대한 등가 물질 두께
			void   setThickness(float t);     // [mm 등 프로젝트 단위]
			float  getThickness() const;

			// 측정 신호 대비 산란 신호 비율을 Scatter Fraction로 설정
			void   setScatterFraction(float scatterFraction);
			float  getScatterFraction() const;

			// Primary 대비 Scatter 비율 계산
			float getScatterToPrimaryRatio() const;

			// 커널의 샘플링 피치 리턴 (Pitch 는 buildFromPSFImage() 함수에서 설정됨)
			float  getPitch() const;

			const std::vector<float>& getKernelData() const;
			size_t getKernelSize() const;

			double getPrimaryEnergy() const;
			void setPrimaryEnergy(double energy);

			double getScatterEnergy() const;
			void setScatterEnergy(double energy);

		public:
			bool renderPSF2DInto(RgImage2f* out) const;

			// Serialization
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

			RIGELRADEX_API friend std::ostream& operator<<(std::ostream& os, const ScatterKernel& kernel);
			RIGELRADEX_API friend std::wostream& operator<<(std::wostream& os, const ScatterKernel& kernel);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const ScatterKernel& kernel);
		RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const ScatterKernel& kernel);

		
		class RIGELRADEX_API ScatterKernelStack : public Object
		{
		public:
			using Self = ScatterKernelStack;  ///< The self >
			using Pointer = std::shared_ptr<Self>;  ///< The pointer >
			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(ScatterKernelStack);
			rgNewMacro(Self);

		public:
			ScatterKernelStack();
			virtual ~ScatterKernelStack();

		public:
			bool equals(const Self* other) const;
			void copyOf(const Self* other);
			Pointer copy() const {
				auto newKernel = Self::New();
				newKernel->copyOf(this);
				return newKernel;
			}
		public:
			String getMaterialName() const;
			void setMaterialName(const String& name);

			void setXraySpectrum(const XraySpectrumPtr& spectrum);
			XraySpectrumPtr getXraySpectrum() const;
			double getEffectiveEnergy_kVp() const;

			double getLinearAttenuationCoefficientAtEffectiveEnergyPerMm() const;
			void setLinearAttenuationCoefficientAtEffectiveEnergyPerMm(double val);

			// Compatibility API. The value is a linear attenuation coefficient [1/mm].
			double getAttenuationCoefficientAtEffectiveEnergy() const;
			void setAttenuationCoefficientAtEffectiveEnergy(double val);

			size_t getNumberOfPhotons() const;
			void setNumberOfPhotons(size_t numPhotons);

			double getTotalEnergy() const;
			void setTotalEnergy(double energy);

			double getSOD() const;
			void setSOD(double sod);

			double getSDD() const;
			void setSDD(double sdd);

		public:
			size_t getNumKernels() const;

			ScatterKernelPtr add(RgImage2f* psfImage, float thickness, float scatterFraction, size_t numOfPhoton = 0);
			void add(const ScatterKernelPtr& layer);

			ScatterKernelPtr getKernel(size_t index) const;
			const std::vector<ScatterKernelPtr>& getAllKernels() const;

			// 두께를 기준으로 레이어 리턴
			ScatterKernelPtr getKernelByThickness(float thickness) const;

		public:
			void buildGroups(std::vector<int> kernelGroup = {});
			size_t getNumGroups() const;
			float getThicknessOfGroup(int groupdIdx) const;
			void renderFormFactorOfGroup(int groupIdx, RgImage2f* out) const;
			RgVec3f getAmplitudeFactorParametersOfGroup(int groupIdx) const;
			RgVec3f getFormFactorParametersOfGroup(int groupIdx) const;
			
			std::vector<ScatterKernelGroupPtr> getKernelGroups() const;
			bool hasValidGroups() const;
			void invalidateGroups();
			void ensureGroupsBuilt() const;

			std::vector<float> getFittedPsfData(int kernelIdx) const;
			std::vector<float> getRawPsfData(int kernelIdx) const;

		public:
			ScatterModelPtr getScatterModel() const;

		public:
			// Serialization
			friend class cereal::access;
			template <typename Archive>	void save(Archive& archive, const uint version) const;
			template <typename Archive>	void load(Archive& archive, const uint version);

			bool saveKernelsToCSV(
				const rg::String& filename,
				bool writeKernel,   // fitted / original kernels
				bool writeRaw,      // raw kernel
				bool writeBOM = true, 
				bool writeHeader = true) const;

			bool saveMeasurementToCSV(const rg::String& filename,bool writeBOM = true,bool writeHeader = true) const;

		private:
			RIGELRADEX_API friend std::ostream& operator<<(std::ostream& os, const ScatterKernelStack& kernel);
			RIGELRADEX_API friend std::wostream& operator<<(std::wostream& os, const ScatterKernelStack& kernel);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const ScatterKernelStack& kernel);
		RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const ScatterKernelStack& kernel);
	}
}



rgRegisterSerializableClass(rg::rad::ScatterKernel, rg::Object, 0);
rgRegisterSerializableClass(rg::rad::ScatterKernelStack, rg::Object, 0);
