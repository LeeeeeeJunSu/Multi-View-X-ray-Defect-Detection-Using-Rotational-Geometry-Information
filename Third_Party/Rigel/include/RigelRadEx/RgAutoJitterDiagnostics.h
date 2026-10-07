#pragma once
#include "RigelCore/RgObject.h"
#include <vector>

namespace rg
{
	namespace rad
	{
		/// @ingroup RadEnum
		/// @brief AutoJitterCorrection 진단 수집 수준.
		///        Off = 수집 없음(제품 기본 — 오버헤드 0). Trace = step별 곡선/focus/뷰별 등록 통계.
		///        TraceWithMatches = Trace + per-feature 매치(용량 큼 — 720뷰×150점×수 step ≈ 수십 MB).
		enum class JitterDiagnosticLevel : int { Off = 0, Trace, TraceWithMatches };

		rgPointerDeclaration(AutoJitterDiagnostics);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	AutoJitterCorrection 실행 과정 진단 데이터 컨테이너.
		///
		///			보정 산출물(AutoJitterCorrectionResult)과 분리된 진단 전용 채널이다 —
		///			AutoJitterCorrection::setDiagnosticLevel 로 수집을 켜고 getDiagnostics 로 받는다.
		///			step 은 전 구간(coarse 반복 → fine 반복 → smoothing) 단일 증가 인덱스이며
		///			국면은 Stage 태그로 구분한다. rgSerialize/rgDeserialize 로 XML/JSON 직렬화된다.
		///
		///			focus 해석 주의:
		///			 - coarse/fine step 의 focus 는 그 step 이 사용한 재구성(mayo/fine 격자)의 값이고,
		///			   Gate/Smoothing 결정(StageDecision)의 focus 는 게이트 격자 값이다 —
		///			   격자·FDK 파라미터가 달라 절대값을 서로 비교할 수 없다(추세 확인 용도).
		///			 - coarse step N 의 재구성은 step N-1 종료 시점 곡선의 기하로 만들어진다 — focus 는
		///			   accX/accY(step N 종료 곡선)와 반 박자 어긋난다.
		///			 - A-recon 시드(JITTER_ARECON_SEED)가 켜진 실행은 시드 곡선 자체가
		///			   Stage::AReconSeed step 으로 따로 남으므로 "시드 vs 정련 기여" 를 사후에
		///			   빼서 분리할 수 있다(coarse step 0 곡선 = 시드 + 첫 정련 증분).
		///
		///			제거된 단계(#818): 저주파 재탐색(lfx)과 게이지 재기준 2패스는 제거됐다. Stage 값
		///			3(LowFreqRefine)·6(GaugeRebase)은 **진단 파일 호환을 위해 예약**되어 있으며, 새
		///			실행은 이 값을 만들지 않는다(옛 진단 파일은 그대로 읽힌다).
		class RIGELRADEX_API AutoJitterDiagnostics : public Object
		{
		public:
			using Self = AutoJitterDiagnostics;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoJitterDiagnostics);
			rgNewMacro(Self);

			/// @brief step/결정이 속한 알고리즘 국면.
			///        **새 값은 반드시 맨 뒤에 추가한다** — cereal 이 int 로 직렬화하므로 중간에
			///        끼워 넣으면 기존 진단 파일의 stage 가 통째로 밀린다. 같은 이유로 제거된
			///        단계(#818: LowFreqRefine=3, GaugeRebase=6)의 값도 지우지 않고 예약해 둔다.
			enum class Stage : int { Coarse = 0, Fine, Gate, LowFreqRefine, Smoothing, AReconSeed, GaugeRebase };

			/// @brief per-feature 매치(InternalFeaturePatchRegistration::Match 1:1). 위치/변위는 그 단계 정합
			///        입력(고역통과 후) 이미지의 픽셀 인덱스 공간이다(spacing/direction 미적용).
			struct FeatureMatch
			{
				float posU = 0.f, posV = 0.f;     ///< 특징점 위치 [px, moving]
				float dispU = 0.f, dispV = 0.f;   ///< 매치 변위 moving→fixed [px]
				float peak = 0.f;                 ///< NCC peak
				bool  accepted = false;           ///< peak 게이트 통과 여부

				template <typename Archive> void serialize(Archive& archive);
			};

			/// @brief step 안의 뷰 하나에 대한 등록 기록.
			struct ViewRecord
			{
				int   view = 0;
				bool  valid = false;              ///< 등록 자체 성공 여부(특징점 부족 등이면 false)
				int   numFeatures = 0;            ///< 추출 특징점 수
				int   numAccepted = 0;            ///< peak 게이트 통과 특징점 수
				float medianPeak = 0.f;           ///< 채택 특징점 NCC peak 중앙값
				float dXmm = 0.f, dYmm = 0.f;     ///< reject 판정 전 원시 증분 [mm] (valid=false 면 0)
				bool  rejectedX = false;          ///< reject 창 기각 여부(X)
				bool  rejectedY = false;          ///< reject 창 기각 여부(Y)
				std::vector<FeatureMatch> matches;   ///< TraceWithMatches 일 때만 채움
				rg::String fixedDumpRelPath;      ///< Tier-3 fixed 투영 raw 상대 경로(없으면 빈 문자열)
				rg::String movingDumpRelPath;     ///< Tier-3 moving(재투영) raw 상대 경로

				template <typename Archive> void serialize(Archive& archive);
			};

			/// @brief 재구성→재투영→등록이 한 바퀴 돈 단위(step)의 기록.
			struct StepTrace
			{
				int    step = 0;                  ///< 전 구간 단일 증가 인덱스
				Stage  stage = Stage::Coarse;
				rg::String label;                 ///< 로그 대조용(sink 자동 생성 — 예: "coarse step3")
				std::vector<float> accX;          ///< step 종료 시점 누적 per-view X 곡선 [mm]
				std::vector<float> accY;          ///< step 종료 시점 누적 per-view Y 곡선 [mm]
				double focus = 0.0;               ///< 이 step 이 사용한 재구성의 focus(격자 주의 — 클래스 주석)
				bool   focusValid = false;        ///< false = focus 미계산(NaN 회피 — 플래그로 표현)
				std::vector<ViewRecord> views;
				rg::String axialSliceRelPath;     ///< Tier-3 재구성 중앙 슬라이스 raw 상대 경로(없으면 빈 문자열)
				rg::String coronalSliceRelPath;
				rg::String sagittalSliceRelPath;

				template <typename Archive> void serialize(Archive& archive);
			};

			/// @brief 게이트/스무딩 단계의 채택 결정 기록 — 실행된 단계만 기록된다.
			struct StageDecision
			{
				Stage  stage = Stage::Gate;
				double focusBase = 0.0;           ///< 게이트 격자 focus(현 상태)
				double focusCand = 0.0;           ///< 게이트 격자 focus(후보)
				bool   accepted = false;
				double marginPct = 0.0;           ///< (cand-base)/base × 100

				template <typename Archive> void serialize(Archive& archive);
			};

		public:
			AutoJitterDiagnostics();
			virtual ~AutoJitterDiagnostics();

			// ---- 순수 데이터 API (수집 로직은 내부 sink 가 담당) ----
			void addStep(StepTrace&& step);
			const std::vector<StepTrace>& getSteps() const;
			void addDecision(const StageDecision& decision);
			const std::vector<StageDecision>& getDecisions() const;

			void setLevel(JitterDiagnosticLevel val);
			JitterDiagnosticLevel getLevel() const;
			void setNumViews(uint val);
			uint getNumViews() const;
			/// @brief base geometry 저장 파일의 진단 파일 기준 상대 경로 — 저장은 호출자 규약
			///        (rg::rad::saveGeometry 로 옆에 저장 후 여기 기록).
			void setBaseGeometryRelPath(const rg::String& val);
			const rg::String& getBaseGeometryRelPath() const;

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
