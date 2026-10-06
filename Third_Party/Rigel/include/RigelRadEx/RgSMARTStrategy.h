#pragma once
#include "RgSMARTParameter.h"




namespace rg
{
	namespace rad
	{
		// Materials 의 Role 구성으로 BHC/MAR 엔진을 결정한다.
		// 결정 규칙(Override 가 Auto 일 때):
		//   BHC : Base+HighDensity -> MdBHC, HighDensity 만 -> EBHC, 없음 -> None
		//         (#609 에서 EBHC 고정으로 단순화했으나 #612 에서 MdBHC 자동 승격 복원)
		//   MAR : Metal 있음 -> LIMAR, 없음 -> None (NMAR/OMAR 는 명시 선택 전용)
		// Override 가 Auto 가 아니면 Materials 구성과 무관하게 그 값을 강제한다(요건 검증은 validateSmartParam).
		RIGELRADEX_API BhcEngine resolveBhcEngine(const SMARTParameter& param);
		// Materials + Override 만으로 BHC 엔진 결정(PreviewSAR 등에서 재사용; 위 오버로드가 이 함수에 위임).
		RIGELRADEX_API BhcEngine resolveBhcEngine(const ArtifactReductionMaterialsPtr& materials, BhcEngine bhcOverride);
		RIGELRADEX_API MarEngine resolveMarEngine(const SMARTParameter& param);
		// Materials + Override(MarParameter.Engine) 만으로 MAR 엔진 결정(PreviewSMART 등에서 재사용;
		// 위 오버로드가 이 함수에 위임). Override 가 Auto 가 아니면 그 값을 강제한다.
		RIGELRADEX_API MarEngine resolveMarEngine(const ArtifactReductionMaterialsPtr& materials, MarEngine marOverride);
		// raw 포인터 오버로드(PreviewMAR 등 비소유 포인터 보유처용; shared_ptr 오버로드가 이 함수에 위임).
		RIGELRADEX_API MarEngine resolveMarEngine(const ArtifactReductionMaterials* materials, MarEngine marOverride);

		// 선택된 엔진이 요구하는 입력이 갖춰졌는지 검증한다. 충족하지 못하면 예외.
		RIGELRADEX_API void validateSmartParam(const SMARTParameter& param);
	}
}
