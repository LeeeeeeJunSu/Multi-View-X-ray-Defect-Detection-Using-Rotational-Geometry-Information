#pragma once
#include "RigelRad/RgXraySpectrum.h"



class RIGELSIM_API XraySourceConfig
{
public:
	XraySourceConfig()
	{
		m_position = rg::double3(0, 0, 0);
		m_meanDirection = rg::double3(0, 0, 1); // +Z
		m_color = rg::rgba(255, 255, 0, 255); // yellow
		m_spectrum = nullptr;
	}
	~XraySourceConfig() = default;
	XraySourceConfig(const XraySourceConfig& rhs) = default;
	XraySourceConfig& operator=(const XraySourceConfig& rhs) = default;

public:
	const rg::double3& getPosition() const { return m_position; }
	void setPosition(const rg::double3& pos) { m_position = pos; }

	const rg::double3& getMeanDirection() const { return m_meanDirection; }
	void setMeanDirection(const rg::double3& dir) { m_meanDirection = dir; }

	rg::rad::XraySpectrumPtr getSpectrum() const { return m_spectrum; }
	void setSpectrum(const rg::rad::XraySpectrumPtr& spec) { m_spectrum = spec; }

	double getFocalSpotSize_mm() const { return m_focalSpotSize_mm; }        // U(측면, 검출기 u)
	double getFocalSpotSizeV_mm() const { return m_focalSpotSizeV_mm; }      // V(축방향, 검출기 v)
	// 등방(기존 시그니처 유지): u=v=s.
	void setFocalSpotSize_mm(double s) { m_focalSpotSize_mm = s; m_focalSpotSizeV_mm = s; }
	// 이방 오버로드: u=검출기 u, v=검출기 v. GGEMS 경로 전용(Geant4 는 스칼라 원판).
	void setFocalSpotSize_mm(double u, double v) { m_focalSpotSize_mm = u; m_focalSpotSizeV_mm = v; }

	const rg::rgba& getColor() const { return m_color; }
	void setColor(const rg::rgba& c) { m_color = c; }

	bool isPencilBeam() const { return m_pencilBeam; }
	void setPencilBeam(bool val) { m_pencilBeam = val; }

	void setMonochromatic(bool val) { m_monochromatic = val; }
	bool isMonochromatic() const { return m_monochromatic; }

	void setMonochromaticEnergy_keV(double energyKeV){m_monochromaticEnergy_keV = energyKeV;}
	double getMonochromaticEnergy_keV() const { return m_monochromaticEnergy_keV; }

private:
	rg::double3 m_position; // in mm
	rg::double3 m_meanDirection; // unit vector
	double m_focalSpotSize_mm = 0.0;  // U(검출기 u) [mm] (기존 미초기화 개선 — 무회귀)
	double m_focalSpotSizeV_mm = 0.0; // V(검출기 v) [mm]
	rg::rad::XraySpectrumPtr m_spectrum; // X-ray spectrum parameters
	rg::rgba m_color; // for visualization
	bool m_pencilBeam = false; // if true, use pencil beam (no focal spot size)
	bool m_monochromatic = false; // if true, use monochromatic beam
	double m_monochromaticEnergy_keV = 60.0; // in keV
};


