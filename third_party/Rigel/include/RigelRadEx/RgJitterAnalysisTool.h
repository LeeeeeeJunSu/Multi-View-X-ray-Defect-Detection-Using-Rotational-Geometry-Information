#pragma once
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RgJitterAnalysisResult.h"

namespace rg
{
	/// JitterAnalysisTool 의 tool type id / 출력 터미널 이름 — Job 구성과 결과 조회가 함께 쓴다.
	constexpr const char* JitterAnalysisToolTypeId = "rigel.radex.jitterAnalysis";
	constexpr const char* JitterAnalysisOutputTerminal = "analysis";

	rgPointerDeclaration(JitterAnalysisTool);
	rgPointerDeclaration(JitterAnalysisToolFactory);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	Jitter 진단 파일 분석 Source Tool.
	///
	///			AutoJitterCorrection 진단 직렬화 파일(AutoJitterDiagnostics — XML/JSON)을 로드해
	///			파생 지표(레퍼런스 geometry 대비 step별 게이지 여집합 상관, per-view 잔차)를
	///			계산하고 분석 스냅샷(JitterAnalysisResult)을 출력한다. 입력 핀이 없는 Source Tool
	///			이며, 시각화는 run() 이 만드는 표준 display item(궤적/수렴/focus/채택률 차트,
	///			Tier-3 재구성·투영 시퀀스)으로 노출한다 — 전용 UI 는 두지 않는다. 매치 오버레이는
	///			별도 아이템이 아니라 투영 시퀀스 각 프레임의 그래픽으로 실린다(진단 수집이
	///			TraceWithMatches 레벨일 때만 — Trace 면 그래픽 없이 시퀀스만 남는다).
	///
	///			진단 파일은 Job 패키지에 포함하지 않는다(수백 MB 가능 — 경로 참조만 저장.
	///			패키지 이동 시 파일이 같은 경로에 있어야 한다).
	///
	///			표시 계층과의 계약(해석 쪽 = RigelPipelineUI 의 Jitter 차트 패널):
	///			 - 시퀀스 프레임 이름은 선두 토큰이 항상 `step%d` 다. 투영은 `step%d view %04d`,
	///			   재구성은 `step%d (stage)` 또는 `step%d` 형태다.
	///			 - **투영 시퀀스 프레임은 view 우선으로 놓인다**(같은 뷰의 step 들이 연속). 초기와
	///			   처리 완료 재투영을 몇 장 넘겨 비교하는 것이 이 아이템들의 목적이라, step 우선이면
	///			   두 프레임이 덤프 뷰 수만큼 떨어져 목적이 성립하지 않는다. 이름 규약은 그대로다.
	///			   부작용: coarse/fine 는 재구성 격자가 달라 프레임 크기가 바뀌는데, view 우선에서는
	///			   그 변화가 뷰마다 반복되므로 프레임을 넘길 때 pan/zoom 이 튈 수 있다(표시 창은
	///			   범위가 겹치면 유지된다). 재구성 시퀀스는 step 당 1장이라 step 순서 그대로다.
	///			 - per-view 통계 차트(acceptance / raw-increment) 제목은 기준 step 을 `(step %d)`
	///			   토큰으로 싣는다 — 표시 계층이 이 값으로 다른 step 프레임에서의 하이라이트를
	///			   억제한다.
	///			 - `proj-triptych` / `proj-triptych-hp` 는 `[fixed | moving | 차이]` 를 가로로 이은
	///			   합성 프레임이다(폭 3W+8, 4px 구분선). 한 이미지에 창이 하나뿐이라 **패널별 밝기를
	///			   합성 시점에 값으로 굽는다** — 픽셀은 물리량이 아니라 [0,1] 표시용 정규화 값이고,
	///			   프레임마다 기준이 달라 **step 간 절대 비교는 불가**하다. 매치 마커는 패널별 x
	///			   오프셋으로 3벌이 실린다. 차이만 담은 단일 패널 아이템은 두지 않는다 — 표시 계층에
	///			   커서 아래 픽셀 값을 읽는 기능이 없어 단일 패널의 이점이 없고, 원본 두 장을 전체
	///			   해상도로 보는 자리는 `proj-fixed`/`proj-moving` 이 담당한다.
	///			 - diffHighpassSigma > 0 이면 고역통과 산출물(`proj-triptych-hp`, `residual-rms`
	///			   차트)을 낸다 — 양쪽에 LoG(σ) 를 건 도메인이다. 덤프가 고역통과 **이전** 영상이라
	///			   원본 차이는 강도 도메인 불일치가 지배하고(정합 잔차는 전체 RMS 의 10% 수준),
	///			   등록이 보는 도메인의 잔차는 이쪽에 드러난다. σ 커널이 덤프 프레임보다 크면 이
	///			   산출물만 생략하고 결과 메시지에 사유를 남긴다(만들어 두면 표시 계층이 예외를
	///			   삼켜 빈 화면이 된다).
	///			 - `residual-rms` 는 고역통과 잔차 RMS 차트다(x = view, step 마다 시리즈). 곡선이
	///			   아래로 내려가면 개선이며, 육안으로 판별 못 하는 수 % 감소를 숫자로 보여준다.
	///			차트는 display item 으로 계속 만들되 표시 스냅샷에서는 감춘다
	///			(ToolDisplayItem::HiddenFromSelector) — 아이템 콤보에는 영상 시퀀스만 남고
	///			차트는 워크스페이스 하단 탭이 그린다. 결과 객체에는 그대로 남는다.
	class RIGELRADEX_API JitterAnalysisTool : public PipelineTool
	{
	public:
		using Self = JitterAnalysisTool;
		using Pointer = JitterAnalysisToolPtr;
		rgNewMacro(Self);
		rgClassNameMacro(JitterAnalysisTool);

	public:
		~JitterAnalysisTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		/// @brief 진단 파일 경로(필수) — AutoJitterDiagnostics 직렬화 XML/JSON.
		void setDiagnosticsFile(const String& path);
		const String& getDiagnosticsFile() const;

		/// @brief 레퍼런스 geometry 파일(선택) — 표준 Geometry.txt 형식(rg::rad::loadGeometry).
		///        base geometry 와의 per-view ProjectionOffset 차가 비교 기준 궤적이 된다.
		void setReferenceGeometryFile(const String& path);
		const String& getReferenceGeometryFile() const;

		/// @brief Tier-3 raw(재구성 슬라이스·투영 쌍) 상대 경로 해석 기준 폴더(선택).
		///        빈 값(기본)이면 진단 파일의 부모 폴더를 쓴다.
		void setDumpDir(const String& path);
		const String& getDumpDir() const;

		/// @brief 고역통과 차이 시퀀스(proj-diff-hp)의 LoG σ [px]. 0 이면 그 시퀀스를 만들지 않는다.
		///        등록 단계가 쓰는 값과 같아야 의미가 있는데 **진단 파일에는 σ 가 기록되지 않으므로**
		///        여기서 받는다. 기본값 4 는 제품 경로가 LoG σ4 상시인 데서 온다.
		void setDiffHighpassSigma(float sigma);
		float getDiffHighpassSigma() const;

		rgPipelineToolDefaultSerialization(JitterAnalysisTool);

	protected:
		JitterAnalysisTool();
	};

	class RIGELRADEX_API JitterAnalysisToolFactory : public PipelineToolFactory
	{
	public:
		using Self = JitterAnalysisToolFactory;
		using Pointer = JitterAnalysisToolFactoryPtr;
		rgNewMacro(Self);
		rgClassNameMacro(JitterAnalysisToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~JitterAnalysisToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		JitterAnalysisToolFactory();
	};
}

rgRegisterSerializableClass(rg::JitterAnalysisTool, rg::PipelineTool, 0);
