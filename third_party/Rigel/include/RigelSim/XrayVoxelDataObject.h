#pragma once
#include "RigelCore/RgImage.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"

// 연속된 uchar 물질 인덱스 볼륨과 index -> Geant4 material 이름의 ordered
// mapping을 함께 전달하는 런타임 Pipeline payload이다. 영상 payload는 Job
// 패키지에 직렬화하지 않는다.
rgPointerDeclaration(XrayVoxelDataObject);
class RIGELSIM_API XrayVoxelDataObject : public rg::PipelineImage3DDataObject
{
public:
	using Self = XrayVoxelDataObject;
	using Pointer = XrayVoxelDataObjectPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayVoxelDataObject);

public:
	~XrayVoxelDataObject() override;

	void setVolumeData(RgImage3bPtr indexVolume, const std::vector<rg::String>& materialNames);
	RgImage3bPtr getIndexVolume() const;
	const std::vector<rg::String>& getMaterialNames() const;

protected:
	XrayVoxelDataObject();

private:
	RgImage3bPtr m_indexVolume;
	std::vector<rg::String> m_materialNames;
};

// Assignment 출력과 외부에서 직접 구성된 XrayVoxelDataObject가 동일한 실행
// 계약을 지키는지 검사한다. 빈 문자열이면 유효하다.
RIGELSIM_API rg::String validateXrayVoxelData(
	RgImage3bPtr indexVolume,
	const std::vector<rg::String>& materialNames);

