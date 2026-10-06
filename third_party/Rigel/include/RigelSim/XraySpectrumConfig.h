#pragma once


// 전자→제동복사 방식 X선원의 물리 원형. (동위원소 선원은 여기 해당 없음)
// 사용자가 타입을 고르면 applySourcePreset()이 일관된 기본값 묶음을 적용한다.
enum class XraySourceType {
	ReflectionTube,          // 반사 W 타깃, kVp        (진단/일반 NDT)
	MicrofocusTransmission,  // 얇은 투과 W, kVp        (고분해능 NDT)
	MegavoltAccelerator,     // 얇은 투과 W + Cu backing, MV (LINAC/Betatron)
	Custom                   // 프리셋 없음(수동 구성)
};

// 타깃 기하. MV는 별도 기하가 아니라 backing이 켜진 Transmission이다.
enum class TargetGeometry {
	Reflection,    // 애노드각으로 X선을 측면 방출
	Transmission   // X선을 전자와 같은 방향으로 전방 방출
};


// (1) 물리 소스 — "무엇을 쏘는가" (반사/투과가 공유하는 부분)
struct SpectrumSourceParams {
	double     tubeVoltage_kVp = 120.0;   // 관전압. 전자에너지=kVp*keV. 1 MV=1000 kVp
	double     energyBin_keV   = 1.0;     // 스펙트럼 히스토그램 bin 폭(keV)
	rg::String targetMaterial  = L"W";    // 타깃(애노드) 재질. 제동복사 발생부, 보통 텅스텐
	rg::String windowMaterial  = L"Be";   // 출구창 재질(보통 베릴륨)
	double     windowThickness_mm = 0.8;  // 출구창 두께(mm)
	std::vector<rg::String> filterMaterials;    // 빔 하드닝 필터 스택(재질), 추가 순서대로 배치
	std::vector<double>     filterThickness_mm; // 필터 스택(두께 mm)
	double     energySpreadSigma_percent = 0.0; // 빔 에너지 퍼짐(공칭 대비 sigma %). 0=단색(kV관), 가속기 1~5%
};

// (2a) 반사 타깃 전용
struct ReflectionTargetParams {
	double anodeAngle_deg = 12.0;   // 애노드각(heel effect를 좌우). 두께는 내부 고정이라 필드 없음
};

// (2b) 투과 타깃 전용
struct TransmissionTargetParams {
	double     thickness_mm        = 1.0;   // 타깃 두께(전자 정지 vs X선 투과 균형)
	rg::String backingMaterial     = L"Cu"; // 전자흡수 backing 재질(저Z)
	double     backingThickness_mm = 0.0;   // 0=backing 없음. MV는 수 mm(관통 전자 정지)
};

// (3) 시뮬레이션 기법 — "어떻게 계산하는가" (소스 종류와 무관한 몬테카를로 knob)
struct SpectrumSimulationParams {
	// 타깃/필터 production cut(마이크로미터). 저에너지 제동복사 생성 정확도를 좌우.
	// <= 0 이면 관전압 기반 자동값(<=450 kVp -> 1 um, 초과 -> kVp/100 um clamp[1,100]).
	double productionCut_um     = 0.0;
	// 제동복사 분할 계수(분산 감소). 전자 1개당 brem 광자를 이 배수만큼 생성(가중치 1/배수).
	// 스펙트럼 값은 불변, 노이즈/속도만 개선. <=1 비활성. 프로세스 최초 init 시점 값만 적용.
	int    bremSplittingFactor  = 1;
	// 온축 원뿔 반각(도). 이 각도 이내로 방출된 광자만 집계(축대칭이라 전방위 수집).
	// <= 0 이면 컷 없음(전방 전체 수집). MV처럼 전방 집중 스펙트럼의 온축 측정에 사용.
	double maxEmissionAngle_deg = 0.0;
};


class RIGELSIM_API XraySpectrumConfig
{
public:
	XraySpectrumConfig() = default;
	~XraySpectrumConfig() = default;
	XraySpectrumConfig(const XraySpectrumConfig& rhs) = default;
	XraySpectrumConfig& operator=(const XraySpectrumConfig& rhs) = default;

	// 소스 타입 프리셋: 기하 선택 + 물리적으로 일관된 기본값 묶음을 일괄 적용한다.
	// 시작점을 세팅할 뿐이며 이후 개별 필드 override 가능. Custom은 아무 것도 바꾸지 않는다.
	void applySourcePreset(XraySourceType type);

	// 파생/편의
	size_t numOfBins() const;                 // round(관전압 / bin폭)
	double resolveProductionCut_um() const;   // sim.productionCut_um<=0이면 관전압 기반 자동값
	bool   isTransmission() const { return geometry == TargetGeometry::Transmission; }

	void   addFilter(const rg::String& mat, double thicknessMM);
	void   clearFilters();
	size_t getNumOfFilters() const;
	rg::String getFilterMaterial(size_t idx) const;
	double getFilterThickness_mm(size_t idx) const;

public:
	// 4영역 공개 필드(공통 / 기하 2 / 기법)
	SpectrumSourceParams       source;
	TargetGeometry             geometry = TargetGeometry::Reflection;
	ReflectionTargetParams     reflection;      // geometry==Reflection 일 때 유효
	TransmissionTargetParams   transmission;    // geometry==Transmission 일 때 유효
	SpectrumSimulationParams   sim;
};

// 변경 감지용 비교(재초기화 유발 여부 판단에 사용). 부동소수 == 는 정확 복사본 비교라 안전.
inline bool operator==(const SpectrumSourceParams& a, const SpectrumSourceParams& b) {
	return a.tubeVoltage_kVp == b.tubeVoltage_kVp && a.energyBin_keV == b.energyBin_keV
		&& a.targetMaterial == b.targetMaterial && a.windowMaterial == b.windowMaterial
		&& a.windowThickness_mm == b.windowThickness_mm
		&& a.filterMaterials == b.filterMaterials && a.filterThickness_mm == b.filterThickness_mm
		&& a.energySpreadSigma_percent == b.energySpreadSigma_percent;
}
inline bool operator==(const ReflectionTargetParams& a, const ReflectionTargetParams& b) {
	return a.anodeAngle_deg == b.anodeAngle_deg;
}
inline bool operator==(const TransmissionTargetParams& a, const TransmissionTargetParams& b) {
	return a.thickness_mm == b.thickness_mm && a.backingMaterial == b.backingMaterial
		&& a.backingThickness_mm == b.backingThickness_mm;
}
inline bool operator==(const SpectrumSimulationParams& a, const SpectrumSimulationParams& b) {
	return a.productionCut_um == b.productionCut_um && a.bremSplittingFactor == b.bremSplittingFactor
		&& a.maxEmissionAngle_deg == b.maxEmissionAngle_deg;
}
inline bool operator==(const XraySpectrumConfig& a, const XraySpectrumConfig& b) {
	return a.source == b.source && a.geometry == b.geometry
		&& a.reflection == b.reflection && a.transmission == b.transmission && a.sim == b.sim;
}
inline bool operator!=(const XraySpectrumConfig& a, const XraySpectrumConfig& b) { return !(a == b); }

RIGELSIM_API std::ostream& operator<< (std::ostream& os, const XraySpectrumConfig& param);
