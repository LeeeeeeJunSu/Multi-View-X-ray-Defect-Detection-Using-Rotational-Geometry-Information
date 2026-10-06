#pragma once
#include "RgArtifactReductionMaterials.h"
#include "RigelRadEx/RgEBHC.h"
#include "RigelRadEx/RgMdBHC.h"




namespace rg
{
	namespace rad
	{
		// SMART(Streak & Metal Artifact Reduction Technique) 가 선택할 수 있는 보정 엔진.
		// Auto 면 ArtifactReductionMaterials 의 Role 구성으로 결정한다(RgSMARTStrategy).
		enum class BhcEngine { Auto, None, EBHC, MdBHC };
		// OMAR 는 명시 선택 전용(Auto 는 LIMAR/NMAR 만 자동 결정한다).
		// O-MAR 는 금속이 공기/폐 근접 시 신규 아티팩트를 유발할 수 있어(논문 금기증) 사용자 opt-in 으로만 동작한다.
		enum class MarEngine { Auto, None, LIMAR, NMAR, OMAR };

		// MAR(metal artifact reduction) 실행 파라미터. PreviewMAR 와 SMART 가 공유한다(BHC 의 MdBHCParameter 대칭).
		// UI 흐름: PreviewMAR 로 설정/검증한 MarParameter 를 그대로 SMARTParameter.Mar 로 전달한다.
		// Materials(threshold/role)는 BHC 와 공통 소스라 SMARTParameter 최상위에서 별도 전달한다.
		struct MarParameter
		{
			MarEngine Engine = MarEngine::Auto;          // 엔진 선택(Auto=Metal 있으면 LIMAR. NMAR/OMAR 는 명시 선택 전용, #609)
			float Epsilon = 0.01f;                       // NMAR 정규화 epsilon
			float Sigma = 1.0f;                          // metal segmentation
			int   MetalGrowingRadius = 1;
			int   ParticleRemovalRadius = 2;
			float ExtensionRatio = 0.2f;
			// NMAR prior 의 air 영역에 남는 밝은 speck 잡음을 in-plane opening 으로 제거(0=off).
			// closing 보다 먼저 수행한다 — closing 이 speck 을 주변과 이어 붙이기 전에 제거해야 한다.
			// 실제 구조(얇은 조직)가 깎이지 않도록 작은 반지름을 유지한다.
			int   PriorNoiseOpeningRadius = 2;
			int   PriorHoleClosingRadius = 3;            // NMAR prior 의 아티팩트 hole 을 in-plane closing 으로 메움(0=off)
			// NMAR prior 분할을 f0 이 아니라 max(f0, LI-MAR 선보정 재구성)에서 수행.
			// LI 선보정(NMAR 논문 방식)으로 dark band 의 air 오분류(hole)를 줄이고,
			// LI 가 만드는 신규 dark streak/undershoot 는 f0 값(max)으로 보완한다.
			bool  PriorLIPrecorrection = true;
			// NMAR prior 다중 임계값 분할 전 입력 볼륨의 in-plane 가우시안 스무딩(0=off).
			// 논문(Meyer 2009)의 "smoothing of f_ini" — streak 이 임계값을 넘나들며 만드는
			// 오분류를 분할 전에 억제한다. 분할 입력에만 적용되고 대표값 추정/재구성 basis 는
			// 비블러 볼륨을 유지한다. OMAR prior(고밀도 밴드 원본 텍스처 유지)에는 적용하지 않는다.
			float PriorSigma = 1.0f;
			// Sinogram 도메인 metal trace 마진(0=off). metal 재투영 사이노그램을 slice 별
			// grayscale dilate 해 trace 를 detector u·v 등방으로 넓힌다. MetalGrowingRadius(이미지
			// 도메인, in-plane 전용)가 만들지 못하는 v방향 마진으로 오염 앵커를 회피한다.
			// NMAR/LIMAR 전용(OMAR 는 보정 적용 영역 의미가 달라 미적용).
			int   TraceDilateRadius = 0;
			// O-MAR 반복 횟수(논문의 "re-enter to iterate", OMAR 전용).
			// 매 반복: 보정 재구성 -> tissue 재분류 -> 오차 사이노그램 재계산. 1 이면 단일 적용.
			int   OmarIterations = 3;
		};

		// SMART 구동 파라미터.
		//  - Materials(필수): Base/HighDensity/Metal Role + threshold. 엔진 선택과
		//    metal 분할/NMAR prior 생성/metal replace 의 단일 소스다.
		//  - BHC 계수/변환 파라미터는 SMART 가 추정하지 않는다. PreviewSAR(=PreviewEBHC/PreviewMdBHC)
		//    가 도출한 값을 Bhc(BhcParameterPtr) 로 주입받아 적용만 한다.
		//  - MAR 파라미터는 PreviewMAR 와 공유하는 MarParameter 로 주입받는다.
		struct SMARTParameter
		{
			ArtifactReductionMaterialsPtr Materials;            // 필수

			// --- BHC (엔진은 Materials 로 선택, 파라미터는 외부 주입) ---
			BhcEngine BhcOverride = BhcEngine::Auto;
			// EBHC 선택 시 EBHCParameterPtr, MdBHC 선택 시 MdBHCParameterPtr 를 담는다(BhcParameter 공통 핸들).
			// PreviewSAR.getParameter(idx) 결과를 그대로 주입한다.
			bhc::BhcParameterPtr Bhc;

			// --- MAR (엔진은 Materials 로 선택, 파라미터는 PreviewMAR 와 공유) ---
			MarParameter Mar;
		};
	}
}
