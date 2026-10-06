#pragma once
#include "XrayScatterConfig.h"
#include "RigelRadEx/RgScatterKernel.h"
#include <functional>

rgPointerDeclaration(XrayScatterResult);
class RIGELSIM_API XrayScatterSimulation
{
public:
	using ProgressCallback = std::function<void(float, const rg::String&)>;
	using CancelPredicate = std::function<bool()>;

	XrayScatterSimulation();
	~XrayScatterSimulation();
	XrayScatterSimulation(const XrayScatterSimulation& rhs) = delete;
	XrayScatterSimulation& operator=(const XrayScatterSimulation& rhs) = delete;

public:
	const XrayScatterConfig& getScatterConfig() const;
	void setScatterConfig(const XrayScatterConfig& config);

public:
	void initialize();
	XrayScatterResultPtr run(size_t numOfPhotons);
	XrayScatterResultPtr run(size_t numOfPhotons,
		const CancelPredicate& isCanceled,
		const ProgressCallback& progress);

private:
	struct impl;
	std::unique_ptr<impl> m_impl;
};


class RIGELSIM_API XrayScatterResult : public rg::Object
{
public:
	using Self = XrayScatterResult;
	using Pointer = std::shared_ptr<Self>;
	rgNewMacro(Self);
	rgClassNameMacro(XrayScatterResult);

public:
	XrayScatterResult() = default;
	~XrayScatterResult() override = default;

	void setInfo(const XrayScatterConfig& config);
	const XrayScatterConfig& getInfo() const;

	void setScatterKernelData(rg::rad::ScatterKernelStackPtr kernels);
	rg::rad::ScatterKernelStackPtr getScatterKernelData() const;

	void setNumOfPhotons(size_t n);
	size_t getNumOfPhotons() const;
	void setTotalTransportedPhotons(size_t n);
	size_t getTotalTransportedPhotons() const;
	void setElapsedTimeSec(double t);
	double getElapsedTimeSec() const;

private:
	XrayScatterConfig m_info;
	rg::rad::ScatterKernelStackPtr m_data;
	size_t m_numOfPhotons = 0;
	size_t m_totalTransportedPhotons = 0;
	double m_elapsedTimeSec = 0.0;
};

RIGELSIM_API std::ostream& operator<<(std::ostream& os, const XrayScatterResult& result);
