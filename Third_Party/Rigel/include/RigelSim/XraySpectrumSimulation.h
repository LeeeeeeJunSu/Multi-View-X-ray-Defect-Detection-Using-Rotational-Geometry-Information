#pragma once
#include "XraySpectrumConfig.h"
#include "RigelRad/RgXraySpectrum.h"

namespace rg { class Win32Event; }
class XraySpectrumSimulationTool;





rgPointerDeclaration(XraySpectrumResult);
class RIGELSIM_API XraySpectrumSimulation
{
public:
	XraySpectrumSimulation();
	~XraySpectrumSimulation();
	XraySpectrumSimulation(const XraySpectrumSimulation& rhs) = default;
	XraySpectrumSimulation& operator=(const XraySpectrumSimulation& rhs) = default;

public:
	const XraySpectrumConfig& getSpectrumConfig() const;
	void setSpectrumConfig(const XraySpectrumConfig& config);

public:
	void initialize();

	XraySpectrumResultPtr run(size_t numOfElectrons);
	void openInteractiveWindow(size_t numOfElectrons);

private:
	friend class XraySpectrumSimulationTool;
	XraySpectrumResultPtr run(size_t numOfElectrons, rg::Win32Event& stopEvent);

	struct impl;
	std::unique_ptr<impl> m_impl;
};




class RIGELSIM_API XraySpectrumResult : public rg::Object
{
public:
	using Self = XraySpectrumResult;
	using Pointer = std::shared_ptr<Self>;
	rgNewMacro(Self);
	rgClassNameMacro(XraySpectrumResult);

public:
	XraySpectrumResult() = default;
	virtual ~XraySpectrumResult() = default;

public:
	void setInfo(const XraySpectrumConfig& params);
	void setSpectrum(const std::vector<double>& spec);
	double efficiency() const;

	void setNumOfElectrons(size_t n);
	size_t getNumOfElectrons() const;
	size_t getNumOfPhotons() const;
	void setElapsedTimeSec(double t);
	double getElapsedTimeSec() const;

	const XraySpectrumConfig& getInfo() const;
	rg::rad::XraySpectrumPtr getSpectrumData() const;

public:
	XraySpectrumConfig m_info;
	rg::rad::XraySpectrumPtr m_data;	// keV 단위의 스펙트럼 데이터
	size_t m_numOfElectrons = 0;	// 시뮬레이션에 사용된 전자 수
	size_t m_numOfPhotons = 0;		// 시뮬레이션에 생성된 광자 수
	double m_elapsedTimeSec = 0.0;	// 시뮬레이션에 소요된 시간(초)
};

RIGELSIM_API std::ostream& operator<< (std::ostream& os, const XraySpectrumResult& result);
