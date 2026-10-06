#pragma once

struct compoundData;





namespace rg
{
	namespace rad
	{
        rgPointerDeclaration(Material);
		rgPointerDeclaration(SingleMaterial);
		rgPointerDeclaration(CompoundMaterial);

        /**
         * @ingroup RadEnum
         * @enum LengthUnit
         * @brief 감쇠 계수 단위를 나타내는 열거형
         *
         * CM : 센티미터 단위 (cm^-1)
         * MM : 밀리미터 단위 (mm^-1)
         */
        enum class LengthUnit {
            CM,  // 센티미터
            MM   // 밀리미터
        };
		





        rgPointerDeclaration(Material);

         /**
         * 	@ingroup RadClass
          * @class Material
          * @brief 추상 기본 클래스: 물질의 감쇠 계수를 계산하는 인터페이스
          *
          * 이 클래스는 질량 감쇠 계수(µ/ρ) 함수들을 순수 가상함수로 정의하며,
          * 선형 감쇠 계수(µ) 계산과 벡터 입력, 단위 변환 기능을 공통 구현으로 제공합니다.
          */
        class RIGELRAD_API Material : public Object 
        {
		public:
			using Self = Material;
			using Pointer = std::shared_ptr<Self>;

        public:
            /** @brief 기본 생성자 명시 */
            Material();
            /** @brief 소멸자 (가상) */
            virtual ~Material();


        public:
            /**
			 * \name 질량 감쇠 계수 (µ/ρ)
			 * 이 그룹은 물질의 질량 감쇠 계수를 계산하는 순수 가상 함수를 포함합니다.
			 * @{
			 */
            /**
             * @brief Rayleigh(탄성) 질량 감쇠 계수 µ/ρ (cm^2/g)
             * @param E 입력 에너지 (keV)
             * @return Rayleigh µ/ρ
             * @note 파생 클래스에서 구현해야 함
             */
            virtual double muRhoCoherent(double E) const = 0;

            /**
             * @brief Compton(비탄성) 질량 감쇠 계수 µ/ρ (cm^2/g)
             * @param E 입력 에너지 (keV)
             * @return Compton µ/ρ
             * @note 파생 클래스에서 구현해야 함
             */
            virtual double muRhoIncoherent(double E) const = 0;

            /**
             * @brief Photoelectric(광전자) 질량 감쇠 계수 µ/ρ (cm^2/g)
             * @param E 입력 에너지 (keV)
             * @return Photoelectric µ/ρ
             * @note 파생 클래스에서 구현해야 함
             */
            virtual double muRhoPhotoelectric(double E) const = 0;

            /**
             * @brief 총 질량 감쇠 계수 µ/ρ (cm^2/g)
             * @param E 입력 에너지 (keV)
             * @return Rayleigh + Compton + Photoelectric µ/ρ 합
             * @note 파생 클래스에서 총합을 그대로 오버라이드할 수도 있음
             */
            virtual double muRhoTotal(double E) const {
                return muRhoCoherent(E)
                    + muRhoIncoherent(E)
                    + muRhoPhotoelectric(E);
            }
            /** @} */

        public:

            /**
             * \name 선형 감쇠 계수 (단일 에너지 값에 대한)
             * 이 그룹은 단일 에너지에 대한 선형 감쇠 계수를 계산하는 함수를 포함합니다.
             * 단위 선택 기능을 제공합니다.
             * @{
             */

            /**
            * @brief Rayleigh 선형 감쇠 계수 µ (선택 단위)
            * @param E 입력 에너지 (keV)
            * @param unit 반환 단위 (cm 또는 mm)
            * @return 선택된 단위로 변환된 Rayleigh µ
            */
            double getCoherent(double E, LengthUnit unit) const {
                double value = muRhoCoherent(E) * rho_;
                return convertUnit(value, unit);
            }

            /**
             * @brief Compton 선형 감쇠 계수 µ (선택 단위)
             * @param E 입력 에너지 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Compton µ
             */
            double getIncoherent(double E, LengthUnit unit) const {
                double value = muRhoIncoherent(E) * rho_;
                return convertUnit(value, unit);
            }

            /**
             * @brief Photoelectric 선형 감쇠 계수 µ (선택 단위)
             * @param E 입력 에너지 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Photoelectric µ
             */
            double getPhotoelectric(double E, LengthUnit unit) const {
                double value = muRhoPhotoelectric(E) * rho_;
                return convertUnit(value, unit);
            }

            /**
             * @brief 총 선형 감쇠 계수 µ (탄성 포함, 선택 단위)
             * @param E 입력 에너지 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 총 µ
             */
            double getTotalWithCoherent(double E, LengthUnit unit) const {
                double value = muRhoTotal(E) * rho_;
                return convertUnit(value, unit);
            }

            /**
             * @brief 총 선형 감쇠 계수 µ (탄성 제외, 선택 단위)
             * @param E 입력 에너지 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 총 µ (탄성 제외)
             */
            double getTotalWithoutCoherent(double E, LengthUnit unit) const {
                double tot = muRhoTotal(E) * rho_;
                double coh = muRhoCoherent(E) * rho_;
                return convertUnit(tot - coh, unit);
            }

            /**
             * @brief Pair Production 선형 감쇠 계수 µ (선택 단위)
             * @param E 입력 에너지 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Pair Production µ
             */
            double getPairProduction(double E, LengthUnit unit) const {
                double tot = muRhoTotal(E) * rho_;
                double coh = muRhoCoherent(E) * rho_;
                double inc = muRhoIncoherent(E) * rho_;
                double pho = muRhoPhotoelectric(E) * rho_;
                double value = tot - (coh + inc + pho);
                return convertUnit(value, unit);
            }
            /** @} */

        public:
            /**
             * \name 선형 감쇠 계수 (에너지 배열)
             * 이 그룹은 여러 에너지 배열에 대한 선형 감쇠 계수를 계산하는 벡터 함수를 포함합니다.
             * 단위 선택 기능을 제공합니다.
             * @{
             */

            /**
             * @brief Rayleigh 선형 감쇠 계수 µ 벡터 (선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Rayleigh µ 벡터
             */
            std::vector<double> getCoherent(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getCoherent, energies, unit);
            }

            /**
             * @brief Compton 선형 감쇠 계수 µ 벡터 (선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Compton µ 벡터
             */
            std::vector<double> getIncoherent(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getIncoherent, energies, unit);
            }

            /**
             * @brief Photoelectric 선형 감쇠 계수 µ 벡터 (선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Photoelectric µ 벡터
             */
            std::vector<double> getPhotoelectric(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getPhotoelectric, energies, unit);
            }

            /**
             * @brief 총 선형 감쇠 계수 µ 벡터 (탄성 포함, 선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 총 µ 벡터
             */
            std::vector<double> getTotalWithCoherent(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getTotalWithCoherent, energies, unit);
            }

            /**
             * @brief 총 선형 감쇠 계수 µ 벡터 (탄성 제외, 선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 총 µ 벡터 (탄성 제외)
             */
            std::vector<double> getTotalWithoutCoherent(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getTotalWithoutCoherent, energies, unit);
            }

            /**
             * @brief Pair Production 선형 감쇠 계수 µ 벡터 (선택 단위)
             * @param energies 에너지 값 벡터 (keV)
             * @param unit 반환 단위 (cm 또는 mm)
             * @return 선택된 단위로 변환된 Pair Production µ 벡터
             */
            std::vector<double> getPairProduction(const std::vector<double>& energies, LengthUnit unit) const {
                return mapUnit(&Material::getPairProduction, energies, unit);
            }
            /** @} */



            double getDensity() const { return rho_; }


        protected:
            double rho_;  // 밀도 (g/cm3)

        private:
            typedef double (Material::* Func)(double, LengthUnit) const;
            std::vector<double> mapUnit(Func f, const std::vector<double>& energies, LengthUnit unit) const;
            double convertUnit(double value, LengthUnit unit) const;
        };



        /**
         * @ingroup RadClass
         * 단일 물질 클래스: SingleMaterial
         */

        
        class RIGELRAD_API SingleMaterial : public Material 
        {
        public:
			using Self = SingleMaterial;
			using Pointer = std::shared_ptr<Self>;
            static Pointer New(const String& symbol) {
                return std::make_shared<Self>(symbol);
            }

        public:
			SingleMaterial(const String& symbol);
            virtual ~SingleMaterial() {}

        public:
            double muRhoCoherent(double E) const override;
            double muRhoIncoherent(double E) const override;
            double muRhoPhotoelectric(double E) const override;
            double muRhoTotal(double E) const override;
			int getAtomicNumber() const { return Z_; }

        private:
            int Z_;
        };



        /**
         * @ingroup RadClass
         * 복합 물질 클래스: CompoundMaterial
         */

        
        class RIGELRAD_API CompoundMaterial : public Material 
        {
        public:
			using Self = CompoundMaterial;
			using Pointer = std::shared_ptr<Self>;
            static Pointer New(const String& formula, double density_g_cm3)
			{return std::make_shared<Self>(formula, density_g_cm3);}

        public:
            CompoundMaterial(const String& formula, double density_g_cm3);
            virtual ~CompoundMaterial();

		public:
			String getFormula() const { return rg::String(formula_); }
		

        public:
            double muRhoCoherent(double E) const override;
            double muRhoIncoherent(double E) const override;
            double muRhoPhotoelectric(double E) const override;
            double muRhoTotal(double E) const override;

        private:
            std::string formula_;
            struct compoundData* cd_;
        };

	}
}

RIGELRAD_API rg::String toString(rg::rad::LengthUnit unit);