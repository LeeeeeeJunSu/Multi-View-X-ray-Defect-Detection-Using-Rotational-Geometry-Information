#pragma once
#include "XraySpectrumConfig.h"
#include "RigelRad/RgXraySpectrum.h"
#include "RigelPipeline/RigelPipeline.h"
#include "RigelPipeline/RgPipelineDataObject.h"

// ---------------------------------------------------------------------------
//  XraySpectrumDataObject
//
//  X-ray 스펙트럼 시뮬레이션 결과를 파이프라인 터미널로 흘리는 데이터 객체.
//  터미널 연결은 dataType 문자열 정확 일치로 판정되므로, 전용 dataType
//  "XraySpectrum" 을 사용해 전용 스펙트럼 소비 Tool과만 타입 안전하게
//  연결된다. 범용 곡선 소비처에는 toCurve1D() 변환을 쓴다.
//
//  주의:
//   - payload 의 rad::XraySpectrum 에는 MC 지오메트리에 배치된 필터의 감쇠가
//     이미 반영되어 있다. filterList 에 필터를 다시 등록하면 소비 측에서
//     이중 감쇠가 일어나므로 등록하지 않는다.
//   - 런타임 payload 이므로 cereal 직렬화 등록을 하지 않는다(Job 저장 제외).
// ---------------------------------------------------------------------------

rgPointerDeclaration(XraySpectrumDataObject);
class RIGELSIM_API XraySpectrumDataObject : public rg::PipelineDataObject
{
public:
	using Self = XraySpectrumDataObject;
	using Pointer = XraySpectrumDataObjectPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XraySpectrumDataObject);

public:
	~XraySpectrumDataObject() override;

public:
	// 스펙트럼 본체(keV bin, normalize() 된 상대 강도).
	void setSpectrum(rg::rad::XraySpectrumPtr spectrum);
	rg::rad::XraySpectrumPtr getSpectrum() const;

	// 생성 조건 사본. 소비 Tool 이 관전압 등 생성 조건을 참조할 수 있게 한다.
	void setConfig(const XraySpectrumConfig& config);
	const XraySpectrumConfig& getConfig() const;

	void setNumOfElectrons(size_t n);
	size_t getNumOfElectrons() const;

	void setNumOfPhotons(size_t n);
	size_t getNumOfPhotons() const;

	void setElapsedTimeSec(double t);
	double getElapsedTimeSec() const;

	// 범용 곡선 변환. X=bin 대표 에너지(keV, representativeEnergy 규약),
	// Y=정규화 상대 강도. 매 호출마다 새 Curve1D 객체를 생성해 반환한다.
	// 스펙트럼이 없으면 빈 곡선을 반환한다.
	rg::PipelineCurve1DDataObjectPtr toCurve1D() const;

protected:
	XraySpectrumDataObject();

private:
	rg::rad::XraySpectrumPtr m_spectrum;
	XraySpectrumConfig m_config;
	size_t m_numOfElectrons = 0;
	size_t m_numOfPhotons = 0;
	double m_elapsedTimeSec = 0.0;
};
