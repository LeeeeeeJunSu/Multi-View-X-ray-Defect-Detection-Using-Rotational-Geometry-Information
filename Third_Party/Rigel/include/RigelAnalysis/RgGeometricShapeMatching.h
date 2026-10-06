#pragma once
#include "RgGeometricMatching.h"

// =====================================================================================
// RgGeometricShapeMatching
//
// 형상(line/arc 프리미티브) 기반 패턴 매칭. 학습한 패턴의 윤곽을 기하 프리미티브로
// 표현하고, 영상 프리미티브의 대응 투표로 pose 후보를 생성한 뒤 RgGeometricMatching
// 으로 확정·정밀화한다. 넓은 회전·다중 인스턴스에 강하다.
//
// 사용 흐름: GeometricShapeMatchingParam 설정 → train() → GeometricShapeMatching::execute().
// 결과는 RgGeometricMatching 과 동일 타입(GeometricMatchingResultList) → RigelViz 호환.
// =====================================================================================

namespace rg
{
	struct GeometricShapeMatchingParamImpl;
	// GeometricPrimitiveType / GeometricPrimitive 는 RgGeometricMatching.h 에 정의(결과 객체 공용).

	// pose 가설 생성 프론트엔드 전략(verify 백엔드는 전략과 무관하게 공유).
	//  Voting          : 프리미티브 투표(voteHypotheses). 소수 도형이어도 폴백하지 않음.
	//  AssociationGraph: 연관 그래프 최대 클리크 대응 매칭. 소수 프리미티브·클러터에 강건.
	//  Auto(기본)      : 프리미티브 충분(투표 성립)＋다중 인스턴스(maxMatches≥2)＋등방이면
	//                    연관 그래프(승격 — 실측 recall·위치정확도 우위), 그 외는 투표 +
	//                    (단순 도형) dense/point 자동 폴백.
	enum class ShapeMatchStrategy { Voting, AssociationGraph, Auto };

	template <typename T>
	class RIGELANALYSIS_API GeometricShapeMatchingParam : public Object
	{
	public:
		using Self = GeometricShapeMatchingParam;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(GeometricShapeMatchingParam);
		rgNewMacro(Self);

	public:
		GeometricShapeMatchingParam();
		~GeometricShapeMatchingParam() override;

		// 패턴(템플릿) 영상으로 모델을 학습한다. mask: 학습 영역 제한(선택).
		void setTemplate(Image<T, 2>* templateImage, MaskImage<2>* mask = nullptr);

		// 탐색할 회전 각도 범위(degree).
		void setAngleRange(float minDeg, float maxDeg);
		// 탐색할 스케일 범위.
		void setScaleRange(float minScale, float maxScale);
		// 탐색할 종횡비(aspect = 템플릿 y축 scale / x축 scale) 범위. 기본 (1,1) = 등방.
		// dense 검증(verify) 단계에서 탐색된다. 투표는 aspect=1 가설을 유지하므로 큰
		// 편차(~±20% 초과)는 투표 피크가 약해질 수 있고, dense 폴백(단순 도형) 경로는
		// aspect 를 탐색하지 않는다(상세는 알고리즘 문서 참조).
		void setAspectRange(float minAspect, float maxAspect);
		// 탐색 영상 방향장 스무딩 σ(px, dense 검증에 적용). 미세한 에지 어긋남
		// (디포커스·미세 변형) 내성을 높인다. 0=끔.
		void setDirectionSmoothing(float sigma);
		// 피처별 국소 허용(±px, dense 검증에 적용): 법선 방향 ±tol px 최적 응답으로 채점해
		// 미지 변형 내성을 높인다. 비용 ×(2·tol+1). 0=끔.
		void setLocalTolerance(int px);
		// 검출 수용 임계값(0~1, 1=완전 일치).
		void setMinScore(float score0to1);
		// 찾을 최대 인스턴스 수.
		void setMaxMatches(int n);
		// pose 가설 생성 전략 선택(기본 Auto = 기존 동작). 직렬화되지 않는 런타임 선택.
		void setMatchStrategy(ShapeMatchStrategy strategy);
		ShapeMatchStrategy getMatchStrategy() const;

		// 내부 균질(empty) 영역 페널티 λ(기본 0=끔). dense 검증 점수에서 "윤곽만 흉내 낸
		// 오검출"(인접 부품 조합 등)을 감산으로 억제한다. 상세는 RgGeometricMatching.h 의
		// setEmptyRegionPenalty 참조(train/load 후 변경 가능, dense 검증에 전달).
		void setEmptyRegionPenalty(float lambda);
		float getEmptyRegionPenalty() const;

		// 명암 극성 처리 방식.
		void setPolarity(GeometricPolarity polarity);

		// --- 고급 파라미터(영상/스케일별 튜닝용, 미설정 시 합리적 기본값) ---
		// 윤곽 강도 임계값을 0~1 정규화로 지정(영상 무관, 사용 권장). train 시 템플릿
		// 그래디언트 분포의 robust max(상위 1% 제외 p99) 비율로 Canny/dense 절대
		// 임계값을 자동 산출한다. 0=관대 ~ 1=엄격. 기본 0.3.
		void setEdgeStrength(float strength);
		// 프리미티브로 만들 최소 윤곽 길이(px). 작은 패턴/영상은 낮춘다. 기본 20.
		void setMinContourLength(int lengthPx);
		// 직선/호 분할 허용 오차(px). 클수록 큰 프리미티브. 기본 2.0.
		void setContourTolerance(float tolPx);
		// 탐색 속도-누락 트레이드오프(0~1, dense). 기본 0.5.
		void setGreediness(float g);
		// 중복 제거 거리 비율(모델 대각 기준). 기본 0.4.
		void setMinDistanceRatio(float ratio);

		// train 에서 Auto 로 산출된 Canny 절대 임계값 조회.
		float getEdgeThreshold() const;     // high
		float getEdgeThresholdLow() const;  // low
		// Canny 절대 임계값 직접 고정(설정 시 train 의 Auto 산출을 건너뜀).
		void setEdgeThresholdAbsolute(float high, float low);

		// 설정한 패턴/조건으로 모델을 학습한다(execute 전 1회).
		void train();

		// 학습된 모델(R-table + dense)을 파일로 저장/로드한다(train 대체, 템플릿 영상 불필요).
		void saveModel(const rg::String& path) const;
		bool loadModel(const rg::String& path);

		// --- 셋업 시각화(학습 결과를 사용자에게 표시) ---
		// 학습 시 추출한 에지 검출 이미지(템플릿 해상도). 로드된 모델은 null.
		RgImage2bPtr getEdgeImage() const;
		// 학습 시 추출한 윤곽 프리미티브(Line/Arc, 템플릿 픽셀 좌표).
		std::vector<GeometricPrimitive> getPrimitives() const;
		// 위 프리미티브를 찾은 결과 pose 로 변환해 반환(입력 영상 좌표, 결과 오버레이용).
		std::vector<GeometricPrimitive> getPrimitivesAtPose(const GeometricMatchingResult& result) const;

		// 탐색(execute) 시 검출 에지/프리미티브를 결과에 담을지 여부(디버깅용, 기본 off).
		void setKeepRunVisuals(bool enable);
		bool getKeepRunVisuals() const;

		// train/load 후, 프리미티브가 투표에 부족(단순 도형)해 dense 전수 탐색으로 폴백하는지.
		// true 면 execute 가 투표 front-end 대신 GeometricMatching 전수 탐색을 사용한다.
		bool getUseDenseFallback() const;

	public:
		std::unique_ptr<GeometricShapeMatchingParamImpl> m_impl;
		typename Image<T, 2>::Pointer m_templ;             // 학습 템플릿 원본
		typename GeometricMatchingParam<T>::Pointer m_dense; // dense 검증 모델(train 에서 1회 구축)
		GeometricMatchingScratch::Pointer m_scratch;        // verify GPU 작업 버퍼(execute 간 재사용)
	};

	template <typename T>
	class RIGELANALYSIS_API GeometricShapeMatching
	{
	public:
		static GeometricMatchingResultListPtr execute(Image<T, 2>* input, GeometricShapeMatchingParam<T>* param);
	};

	// --- 진단: 연관 그래프(AssociationGraph) 경로 구간 계측(기본 off, 성능 분석 전용) ---
	// setShapeMatchGraphTimingEnabled(true) 후 그래프 경로로 execute 하면(명시
	// AssociationGraph, 또는 Auto 승격 조합) 마지막 실행의 구간 시간(ms)이 채워진다.
	// 투표/dense 경로는 채우지 않으며, off 시 오버헤드 없음. 단일 스레드 진단 용도(전역 최신값 1벌).
	struct ShapeMatchGraphTiming
	{
		double edgePrepMs = 0.0; // GPU 그래디언트+Canny+에지맵 host 다운로드
		double frontCpuMs = 0.0; // linkChains+primsFromChains+collinear 파편 병합(CPU)
		double gpuThinMs = 0.0;  // frontCpu 세부: GPU 세선화+다운로드(host thinEdge 대체)
		double linkMs = 0.0;     // frontCpu 세부: linkChains(에지 링킹+junction 제거; 세선화 제외)
		double thinMs = 0.0;     // link 세부: thinEdge(세선화, 병렬 스텐실)
		double junctionMs = 0.0; // link 세부: junction 검출·제거(픽셀당 병렬)
		double traceMs = 0.0;    // link 세부: 윤곽 추적(순차 walk)
		double bridgeMs = 0.0;   // link 세부: bridgeChains(4패스 O(ends²) 끝점 매칭)
		double segMs = 0.0;      // frontCpu 세부: primsFromChains(재귀 line/arc 분할)
		double mergeMs = 0.0;    // frontCpu 세부: mergeImagePrims(O(n²) 전수 쌍)
		double graphMs = 0.0;    // matchAssociationGraph 전체
		double verifyMs = 0.0;   // dense 검증·정밀화(GPU)
		double totalMs = 0.0;    // execute 전체(업로드 포함)
		// 그래프 내부 세부(graphMs 의 분해):
		double nodeMs = 0.0;     // 노드(대응) 생성·단항 프루닝
		double edgeMs = 0.0;     // 간선 호환성 행렬(쌍 검사)
		double bkMs = 0.0;       // 클리크 열거+점수+정렬
		double fitMs = 0.0;      // 클리크 전수 LS 피팅+잔차 게이트
		double poolMs = 0.0;     // 가설 풀 선정+근접중복 수집
		int numImgPrims = 0, numNodes = 0, numCliques = 0, numHyps = 0;
	};
	RIGELANALYSIS_API void setShapeMatchGraphTimingEnabled(bool on);
	RIGELANALYSIS_API bool getShapeMatchGraphTimingEnabled();
	RIGELANALYSIS_API const ShapeMatchGraphTiming& getLastShapeMatchGraphTiming();
}

template <typename T>
rg::GeometricMatchingResultListPtr rgGeometricShapeMatching(rg::Image<T, 2>* input, rg::GeometricShapeMatchingParam<T>* param)
{
	return rg::GeometricShapeMatching<T>::execute(input, param);
}
