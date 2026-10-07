#pragma once

namespace rg
{
	enum RilFeatureConstants {
		RIL_DEFAULTS = 0,
		RIL_BASIC = 1,          ///< 기본 영상처리 · Viz · Pipeline
		RIL_CT = 2,             ///< CT 기본. 해석적 재구성(FDK)·기하 보정·전처리·토모신테시스·링 아티팩트·단일물질 BHC
		RIL_IRT = 3,            ///< 반복 재구성(SIR·ADMM-TV·ASD-POCS).	(Rigel 5.0 신설)
		RIL_XIQ = 4,            ///< Xray Image Quality - Measurement / Enhancement — NADE·Musica·APD·AxiClear/VertClear·BM3D·화질(QA).
		RIL_RADTOMO = 5,        ///< RadTomo 앱 이용 권한. RIL 코드가 아니라 앱에서 검사한다
		RIL_AAR = 6,            ///< Advanced Artifact Reduction — 산란 보정, SMART(SAR/MAR), OutOfPlane AR(비선형 역투영).
		RIL_MEC = 7,            ///< Mechanical Error Compensation — 기계적 오차 보정(Jitter 등).
		RIL_HCT = 8,			///< 나선 재구성(Helical FBP·기하·가중·자동 보정). (Rigel 5.0 신설)
		RIL_X3D = 9,            ///< X3D 앱 이용 권한. RIL 코드가 아니라 앱에서 검사한다

		RIL_DL_TRAINING = 10,           ///< 학습
		RIL_DL_INFER_IH = 11,           ///< 추론 — Image Enhancement
		RIL_DL_INFER_SEG = 12,          ///< 추론 — Segmentation 
		RIL_DL_INFER_CLASSIFY = 13,     ///< 추론 — Classification
		RIL_DL_INFER_DET = 14,          ///< 추론 — Object Detection
		RIL_DL_INFER_RECON = 15,        ///< 추론 — Reconstruction (LearningType 미정의, 향후)
		// ---------------------------------------------------------------------------------

		RIL_MBIR = 16,            ///< 예약됨. 모델 기반 반복 재구성. 물리 모델(검출기 응답·초점·갠트리 운동)이 MBIR 클래스 전용이라 IR 과 코드로 갈린다. (Rigel 5.0 신설)
		RIL_INSP = 17,            ///< 예약됨. 검사 기능군(Registration·Matching·Segmentation). (Rigel 5.0 신설)
		RIL_FEATURE_COUNT,

		// ---------------------------------------------------------------------------------
		// 구 이름. 4.x 공개 API 를 쓰던 코드를 위해 남긴다. 신규 코드는 위 이름을 쓴다.
		// 값이 같으므로 발급된 라이선스에는 영향이 없다.
		RIL_3D = RIL_CT,          ///< @deprecated RIL_CT 를 쓸 것 (Rigel 5.0)
		RIL_IR = RIL_IRT,         ///< @deprecated RIL_IRT 를 쓸 것 (Rigel 5.0)
		RIL_HELICAL = RIL_HCT,    ///< @deprecated RIL_HCT 를 쓸 것 (Rigel 5.0)
	};
}
