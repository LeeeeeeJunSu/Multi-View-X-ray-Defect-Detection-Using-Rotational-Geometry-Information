#pragma once
#include "RigelSim.h"
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
//  GgemsMaterialBridge
//
//  RigelSim 이 사용하는 물질 이름 목록을 GGEMS materials.txt 텍스트로 변환한다.
//  물질 조성/밀도는 기존 Geant4 헬퍼(g4sim/g4simulUtil::getMaterialByName,
//  즉 G4NistManager + RigelRad)로 조회한다. 이 브리지는 GGEMS 헤더에 의존하지
//  않고 텍스트만 생성한다(파서 규격은 GGEMS fork 의 GGEMSTextReader.cc 기준).
//
//  GGEMS materials.txt 포맷(공백은 파서가 제거하므로 정렬은 자유):
//      <Name>: d=<density> g/cm3; n=<k>;
//          +el: name=<ElementName>; f=<massFraction>
//          ... (k 줄)
//
//  원소명은 GGEMS 내장 화학원소 데이터베이스의 철자를 사용한다
//  (GGEMSMaterialsDatabaseManager::LoadChemicalElements). 표준 철자와 다른 항목
//  주의: Z=13 Aluminium, Z=15 Phosphor, Z=16 Sulfur, Z=23 Vandium, Z=55 Caesium.
// ---------------------------------------------------------------------------

// 주어진 물질 이름들에 대한 GGEMS materials.txt 전체 텍스트를 생성한다.
// - 각 물질은 getMaterialByName() 으로 조회한다(G4_ 접두사 자동 처리).
// - 조회 실패 물질 또는 GGEMS 미지원 원소(Z>100 등)는 예외를 던진다.
// - 반환 문자열은 UTF-8(ASCII) 이며 파일로 저장하면 GGEMS 가 바로 로드 가능.
RIGELSIM_API std::string buildGgemsMaterialsText(const std::vector<rg::String>& materialNames);

// buildGgemsMaterialsText 결과를 filePath 에 UTF-8 로 저장한다. 성공 시 true.
RIGELSIM_API bool saveGgemsMaterialsFile(const rg::String& filePath, const std::vector<rg::String>& materialNames);

// Z(원자번호) → GGEMS 화학원소명. 미지원(Z<1 또는 Z>100) 이면 빈 문자열.
RIGELSIM_API std::string ggemsElementNameFromZ(int z);
