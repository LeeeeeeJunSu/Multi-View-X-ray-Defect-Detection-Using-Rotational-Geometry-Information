#pragma once


// 검출기 blur(2차 캐리어 확산) 모델 선택.
// 시뮬레이션의 이상 스코어링(Galactic/threshold-0) 영상에 후처리로 적용된다.
enum class DetectorBlurModel
{
	None,		// blur 없음(기본, 기존 동작 불변)
	Gaussian,	// 가우시안 PSF: MTF(f) = exp(-2*pi^2*sigma^2*f^2), pre-sampling blur(픽셀 aperture 미포함)
	MtfCurve,	// 실측/문헌 MTF LUT (radial 등방 가정)
};


class RIGELSIM_API XrayDetectorConfig
{
public:
	XrayDetectorConfig()
	{
		m_position = rg::double3(0, 0, 1000.0f); // 1 m away from the origin
		m_pixelPitch = rg::double2(0.2f, 0.2f); // 0.2 mm
		m_numOfPixels = rgSize2u(512, 512);
		m_material = "Si";
		m_thickness_mm = 0.5; // 0.5 mm
		m_color = rg::rgba(0, 255, 255, 255); // cyan
	}
	~XrayDetectorConfig() = default;
	XrayDetectorConfig(const XrayDetectorConfig& rhs) = default;
	XrayDetectorConfig& operator=(const XrayDetectorConfig& rhs) = default;

public:
	const rg::double3& getNormalDirection() const { return m_normalDir; }
	void setNormalDirection(const rg::double3& dir) { m_normalDir = dir; }

	const rg::double3& getUpDirection() const { return m_upDir; }
	void setUpDirection(const rg::double3& dir) { m_upDir = dir; }

	const rg::double3& getPosition() const { return m_position; }
	void setPosition(const rg::double3& pos) { m_position = pos; }

	const rg::double2& getPixelPitch_mm() const { return m_pixelPitch; }
	void setPixelPitch_mm(const rg::double2& pitch) { m_pixelPitch = pitch; }

	const RgSize2u& getNumOfPixels() const { return m_numOfPixels; }
	void setNumOfPixels(const RgSize2u& num) { m_numOfPixels = num; }

	const rg::String& getMaterial() const { return m_material; }
	void setMaterial(const rg::String& mat) { m_material = mat; }

	double getThickness_mm() const { return m_thickness_mm; }
	void setThickness_mm(double t) { m_thickness_mm = t; }

	const rg::rgba& getColor() const { return m_color; }
	void setColor(const rg::rgba& c) { m_color = c; }

	// ---------------- 검출기 blur (MTF/PSF) 설정 ----------------
	// 엔진(Geant4/GGEMS)과 무관하게 XrayImageSimulation::run() 후처리에서 적용된다.
	// 전제: 이상 스코어링(material="Galactic" entrance-plane / GGEMS threshold 0).
	// 실물질(edep) 스코어링과 병용하면 변환층 blur 일부가 이중계산되므로 금지.
	DetectorBlurModel getBlurModel() const { return m_blurModel; }
	void setBlurModel(DetectorBlurModel model) { m_blurModel = model; }

	// Gaussian 모델의 PSF 표준편차 sigma(mm). MTF(f)=exp(-2*pi^2*sigma^2*f^2).
	double getGaussianSigma_mm() const { return m_gaussianSigma_mm; }
	void setGaussianSigma_mm(double sigma) { m_gaussianSigma_mm = sigma; }

	// MtfCurve 모델의 LUT. freq_lpmm(lp/mm, 오름차순)과 mtf(무차원) 쌍.
	// 적용 시 전처리: MTF(0)=1 정규화 -> Nyquist 절단 -> (aperture 포함 시) 1D sinc 나눔
	// -> 범위 밖은 나눈 후 마지막 값으로 clamp. 2D 필터는 radial 조회.
	void setMtfCurve(const std::vector<double>& freq_lpmm, const std::vector<double>& mtf)
	{
		m_mtfFreq_lpmm = freq_lpmm;
		m_mtfValues = mtf;
	}
	const std::vector<double>& getMtfCurveFreq_lpmm() const { return m_mtfFreq_lpmm; }
	const std::vector<double>& getMtfCurveValues() const { return m_mtfValues; }

	// 입력 LUT가 presampled MTF(픽셀 aperture sinc 포함)인지 여부.
	// true 면 적용 전에 1D |sinc(pi*f*measurementPitch)| 로 나눠 aperture 성분을 제거한다
	// (시뮬레이션의 픽셀 binning 이 aperture 적분을 이미 수행하므로 직접 곱은 이중계산).
	// measurementPitch_mm: slanted-edge 측정축의 픽셀 피치. 0(기본)이면 이 config 의 pitch.x 사용.
	void setMtfIncludesPixelAperture(bool includes, double measurementPitch_mm = 0.0)
	{
		m_mtfIncludesAperture = includes;
		m_mtfMeasurementPitch_mm = measurementPitch_mm;
	}
	bool getMtfIncludesPixelAperture() const { return m_mtfIncludesAperture; }
	double getMtfMeasurementPitch_mm() const { return m_mtfMeasurementPitch_mm; }

	rg::ImageInfo<2>::Pointer getImageInfo() const;


private:
	rg::double3 m_normalDir;
	rg::double3 m_upDir;
	rg::double3 m_position; // in mm
	rg::double2 m_pixelPitch; // in mm
	RgSize2u m_numOfPixels; // number of pixels in each direction
	rg::String m_material; // e.g., "Si"
	double m_thickness_mm; // in mm
	rg::rgba m_color; // for visualization

	// 검출기 blur 설정 (기본 None: 기존 동작 불변)
	DetectorBlurModel m_blurModel = DetectorBlurModel::None;
	double m_gaussianSigma_mm = 0.0;
	std::vector<double> m_mtfFreq_lpmm;
	std::vector<double> m_mtfValues;
	bool m_mtfIncludesAperture = false;
	double m_mtfMeasurementPitch_mm = 0.0;
};
