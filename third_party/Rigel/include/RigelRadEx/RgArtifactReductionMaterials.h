#pragma once




namespace rg
{
	class Win32Event;

	namespace rad
	{
		rgPointerDeclaration(ArtifactReductionMaterials);
		class RIGELRADEX_API ArtifactReductionMaterials : public Object
		{
		public:
			using Self = ArtifactReductionMaterials;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ArtifactReductionMaterials);

		public:
			virtual ~ArtifactReductionMaterials();

		public:
			bool equals(const ArtifactReductionMaterials* other) const;
			void copyOf(const Self* other);
			Pointer copy() const
			{
				auto newObj = New();
				newObj->copyOf(this);
				return newObj;
			}

		public:
			int size() const;
			bool empty() const;
			// role 미지정(레거시). prior 생성용 일반 재질 등록.
			void add(rg::String name, float Threshold, bool SingleValMaterial, float MaterialValue);
			// role 을 명시하는 안전한 등록 경로. SMART 의 BHC/MAR 엔진 선택은 이 role 구성으로 결정된다.
			void addBase(rg::String name, float Threshold, bool SingleValMaterial, float MaterialValue);
			void addHighDensity(rg::String name, float Threshold, bool SingleValMaterial, float MaterialValue);
			void addMetal(rg::String name, float Threshold, bool SingleValMaterial, float MaterialValue);
			void clear();

		public:
			int getHighestDensityMaterialID() const;
			const rg::String& getName(int matID) const;
			float getThreshold(int matID) const;
			bool isSingleValueMaterial(int matID) const;
			float getMaterialValue(int matID) const;

			std::vector< rg::String> getNames() const;
			Pointer getSortedMaterials() const;

		public:
			// 인덱스 기반 수정(setter). 등록 후 개별 필드를 갱신한다.
			void setName(int matID, rg::String val);
			void setThreshold(int matID, float val);
			void setSingleValueMaterial(int matID, bool val);
			void setMaterialValue(int matID, float val);   // 재질 대표값(자동계산 결과/사용자 수정)

		public:
			// role 질의(타입 안전) — SMART 전략 결정에 사용된다.
			bool hasBase() const;
			bool hasHighDensity() const;
			bool hasMetal() const;
			float getBaseThreshold() const;          // 없으면 예외
			float getHighDensityThreshold() const;   // 없으면 예외
			float getMetalThreshold() const;         // 없으면 예외

		private:
			ArtifactReductionMaterials();

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		template <typename T, uint Dim>
		class RIGELRADEX_API PriorImageGenerator
		{
		public:
			static void execute(rg::Image<T, Dim>* input, const ArtifactReductionMaterials* materials, rg::Image<T, Dim>* output, rg::Stream* s = nullptr);
		};

		// 이미지로부터 각 재질의 대표값(MaterialValue)을 top-down 영역 분할 평균으로 계산해 materials 에 기록한다.
		//  입력 : rg::Image<T, Dim> (T = float / RgHalf, Dim = 2 / 3). 호스트 메모리 전제.
		//  절차 : threshold 오름차순 정렬 후 최고 임계값(Metal)부터 (value > threshold) 영역을 분할하고
		//         상위 영역을 하위 마스크에서 제외(Subtract)해 각 재질의 배타적 영역(밴드)을 얻어 평균을 set 한다.
		//         저밀도(Air) 영역은 평균이 ~0 으로 산출된다. 산출 후 사용자는 setMaterialValue 로 수정 가능.
		//  robustness : particleRemovalRadius > 0 이면 각 영역 마스크에 morphology open 을 적용해
		//               threshold 를 우연히 넘은 고립 노이즈/streak speck 을 제거한다(밴드 의미 보존).
		template <typename T, uint Dim>
		class RIGELRADEX_API MaterialValueEstimator
		{
		public:
			// stopEvent 가 주어지면 재질 경계마다 중단 요청을 확인하고 조기 반환한다(결과 미완성 — 호출자가 판정).
			static void execute(rg::Image<T, Dim>* image, ArtifactReductionMaterials* materials, int particleRemovalRadius = 0, Win32Event* stopEvent = nullptr);
		};
	}
}




template <typename T, uint Dim>
void rgPriorImageGenerator(rg::Image<T, Dim>* input, const rg::rad::ArtifactReductionMaterials* materials, rg::Image<T, Dim>* output, rg::Stream* s = nullptr)
{rg::rad::PriorImageGenerator<T, Dim>::execute(input, materials, output, s);}


template <typename T, uint Dim>
void rgEstimateMaterialValues(rg::Image<T, Dim>* image, rg::rad::ArtifactReductionMaterials* materials, int particleRemovalRadius = 0, rg::Win32Event* stopEvent = nullptr)
{rg::rad::MaterialValueEstimator<T, Dim>::execute(image, materials, particleRemovalRadius, stopEvent);}


// NMAR prior 용 metal-free 재질: metal threshold 이상(metal)을 제외한 재질만 남긴다.
// metal 픽셀은 그 다음 고밀도(bone) 클래스로 분류돼 bone 대표값으로 대체된다.
// NMAR prior 는 각 클래스가 상수인 조각-상수(piecewise-constant) 이미지여야 하므로
// (Air / Tissue / Bone) 남기는 모든 재질을 SingleValue=true 로 강제한다.
// → prior 가 원본 텍스처를 잃고 상수로 평탄화된다(입력 재질의 SingleValue 플래그와 무관).
// (PreviewMAR 와 RgMetalArtifactReductionFilter 가 공유해 동일 prior 를 생성한다.)
inline rg::rad::ArtifactReductionMaterialsPtr rgMakeMetalFreePriorMaterials(rg::rad::ArtifactReductionMaterials* materials)
{
	const float metalThreshold = materials->getMetalThreshold();
	auto out = rg::rad::ArtifactReductionMaterials::New();
	for (int i = 0; i < materials->size(); i++)
	{
		if (materials->getThreshold(i) >= metalThreshold)
			continue;
		// SingleValue 를 true 로 강제 → 상수 prior. MaterialValue(대표값)는 그대로 사용.
		out->add(materials->getName(i), materials->getThreshold(i), true, materials->getMaterialValue(i));
	}
	return out;
}


// O-MAR(Philips 2012) tissue-classified prior 재질.
//  - Base(tissue) 밴드 : 대표값으로 평탄화(SingleValue=true). 논문의 "tissue pixels set to a single value".
//  - Base 초과 ~ Metal 미만 밴드(HighDensity 등) : 원본 유지(SingleValue=false). bone 디테일 보존.
//  - Metal 밴드 : tissue 대표값으로 대체. 논문의 첫 반복 LI seed 가 metal 위치를 tissue 로 모사하는 것에 대응.
//  - 최저 임계값 미만(air) : PriorImageGenerator 규약대로 0.
// NMAR prior(전 밴드 상수화)와 달리 고밀도 밴드의 텍스처가 prior 전방투영에 그대로 반영된다.
inline rg::rad::ArtifactReductionMaterialsPtr rgMakeOmarPriorMaterials(rg::rad::ArtifactReductionMaterials* materials)
{
	const float metalThreshold = materials->getMetalThreshold();
	const float baseThreshold = materials->getBaseThreshold();

	// Base(tissue) 대표값 조회(임계값은 동일 저장소 값이라 동등비교 안전).
	float tissueValue = 0.0f;
	for (int i = 0; i < materials->size(); i++)
	{
		if (materials->getThreshold(i) == baseThreshold)
		{
			tissueValue = materials->getMaterialValue(i);
			break;
		}
	}

	auto out = rg::rad::ArtifactReductionMaterials::New();
	for (int i = 0; i < materials->size(); i++)
	{
		const float thr = materials->getThreshold(i);
		if (thr >= metalThreshold)
			out->add(materials->getName(i), thr, true, tissueValue);                        // metal -> tissue 값
		else if (thr == baseThreshold)
			out->add(materials->getName(i), thr, true, materials->getMaterialValue(i));     // tissue 평탄화
		else
			out->add(materials->getName(i), thr, false, materials->getMaterialValue(i));    // bone 등 원본 유지
	}
	return out;
}

