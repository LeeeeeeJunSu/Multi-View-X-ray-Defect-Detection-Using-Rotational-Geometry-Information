#pragma once
#include "RigelCore/RgRotatedBox.hpp"
#include "RigelCore/RgMatrix.hpp"

// =====================================================================================
// RgGeometricMatching
//
// 학습한 패턴(템플릿)을 입력 영상에서 찾아 위치/회전/스케일(pose)을 반환하는 패턴 매칭.
// 회전·스케일·부분 가림·조명 변화에 강건하며, 한 영상에서 다중 인스턴스를 검출한다.
// GPU/CPU 는 입력 이미지의 메모리 타입(RgMemGpu/RgMemHost)으로 자동 선택된다.
//
// 사용 흐름:
//   GeometricMatchingParam 으로 패턴과 탐색 조건을 설정 → train() → GeometricMatching::execute().
// 결과 pose/region(RotatedBox/affine)은 RigelViz 와 호환된다.
// param 은 내부 작업 버퍼(그래디언트 피라미드/스크래치)를 프레임 간 재사용하므로,
// 동일 param 인스턴스의 동시(멀티스레드 병행) execute/verify 는 지원하지 않는다.
// =====================================================================================

namespace rg
{
	struct GeometricMatchingParamImpl;
	struct GeometricMatchingResultImpl;
	rgPointerDeclaration(GeometricMatchingResultList);

	// 패턴과 영상 간 명암 대비(극성) 처리 방식.
	enum class GeometricPolarity
	{
		UsePolarity,          // 학습 시와 동일한 명암 대비에서만 매칭(가장 엄격).
		IgnoreGlobalPolarity, // 객체 전체의 명암이 반전되어도 매칭.
		IgnoreLocalPolarity,  // 부위별 명암이 달라도 매칭(가장 관대).
	};

	// 윤곽 프리미티브 종류(시각화/디버그용).
	enum class GeometricPrimitiveType { Line, Arc /*, EllipseArc (확장 여지) */ };

	// 추출된 윤곽 프리미티브(그래픽 출력용). 좌표는 해당 영상 픽셀 기준.
	//  Line: p1–p2 선분.
	//  Arc : center 중심, radius 반지름의 원호를 startAngleDeg→endAngleDeg 로 그림(부채꼴 아님).
	//        각도는 sweep 방향이 원본 윤곽을 따르도록 채워진다(시작→끝으로 그대로 그리면 됨).
	struct GeometricPrimitive
	{
		GeometricPrimitiveType type = GeometricPrimitiveType::Line;
		RgPoint2f p1, p2;          // 양 끝점
		RgPoint2f center;          // 호 중심(Arc)
		float radius = 0.0f;       // 호 반지름(Arc)
		float startAngleDeg = 0.0f, endAngleDeg = 0.0f; // 호 범위(Arc)

		template <class Ar> void serialize(Ar& ar)
		{
			ar(type, p1[0], p1[1], p2[0], p2[1], center[0], center[1], radius, startAngleDeg, endAngleDeg);
		}
	};

	// 학습된 dense 모델 피처(템플릿 중심 기준 위치 + 단위 그래디언트 방향).
	// 상위 계층(shape 매칭의 point-GHT 폴백 등)이 모델 피처를 재활용할 때 사용한다.
	struct GeometricModelFeature { float x, y, nx, ny; };

	// ---------------------------------------------------------------- 모델/파라미터

	template <typename T>
	class RIGELANALYSIS_API GeometricMatchingParam : public Object
	{
	public:
		using Self = GeometricMatchingParam;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(GeometricMatchingParam);
		rgNewMacro(Self);

	public:
		GeometricMatchingParam();
		~GeometricMatchingParam() override;

		// 패턴(템플릿) 영상/마스크를 설정한다. 임계값은 setEdgeStrength 로 별도 지정.
		// mask: 학습 영역 제한(선택). 실제 모델 학습은 train() 에서 수행.
		void setTemplate(Image<T, 2>* templateImage, MaskImage<2>* mask = nullptr);

		// 윤곽 강도 임계값을 0~1 정규화로 지정(영상 무관, 사용 권장). train 시 템플릿
		// 그래디언트 분포의 robust max(상위 1% 제외 p99)에 대한 비율로 절대 임계값을
		// 자동 산출한다. 0=관대(약한 에지 포함) ~ 1=엄격. 기본 0.3.
		void setEdgeStrength(float strength);

		// 탐색할 회전 각도 범위(degree).
		void setAngleRange(float minDeg, float maxDeg);
		void getAngleRange(float& minDeg, float& maxDeg) const;

		// 탐색할 스케일 범위.
		void setScaleRange(float minScale, float maxScale);
		void getScaleRange(float& minScale, float& maxScale) const;

		// 탐색할 종횡비(aspect = 템플릿 y축 scale / x축 scale, sy = scale×aspect) 범위.
		// 기본 (1,1) = 등방(기존과 동일 동작·비용). verify/정밀화 단계에서만 탐색되며,
		// 전수 탐색(execute)은 aspect=1 고정이다(상세는 알고리즘 문서 참조).
		void setAspectRange(float minAspect, float maxAspect);
		void getAspectRange(float& minAspect, float& maxAspect) const;

		// 탐색 영상 방향장 스무딩 σ(px). 에지 주변으로 방향 정보를 번지게 해 미세한
		// 에지 어긋남(디포커스·미세 변형)에 대한 내성을 높인다. 0=끔.
		void setDirectionSmoothing(float sigma);
		float getDirectionSmoothing() const;

		// 피처별 국소 허용(±px): 각 피처를 법선 방향 ±tol px 범위에서 최적 응답으로
		// 채점해 미지 변형(잔여 scale/perspective 오차) 내성을 높인다. 레벨0 채점에만
		// 적용되며 비용이 (2·tol+1)배가 된다. 0=끔.
		void setLocalTolerance(int px);
		int  getLocalTolerance() const;

		// 해상도 계층 수(0=영상 크기로 자동). 탐색 속도/강건성을 조절한다.
		void setPyramidLevels(int levels);
		int  getPyramidLevels() const;

		// 검출 수용 임계값(0~1, 1=완전 일치).
		void setMinScore(float score0to1);
		float getMinScore() const;

		// 탐색 속도-누락 트레이드오프(0~1). 클수록 빠르나 약한 매칭을 놓칠 수 있다.
		void setGreediness(float g);
		float getGreediness() const;

		// 찾을 최대 인스턴스 수.
		void setMaxMatches(int n);
		int  getMaxMatches() const;

		// 중복 제거 거리 비율(모델 대각 기준). 서로 가까운 중복 매치를 제거한다.
		void setMinDistanceRatio(float ratio);
		float getMinDistanceRatio() const;

		// 명암 극성 처리 방식.
		void setPolarity(GeometricPolarity polarity);
		GeometricPolarity getPolarity() const;

		// 내부 균질(empty) 영역 페널티 λ(기본 0=끔). 윤곽만 흉내 내는 오검출(예: 인접 부품
		// 2개의 외곽 조합이 템플릿 윤곽과 일치)을 억제한다. train 시 템플릿의 균질 내부
		// (모델 에지 convex hull 안쪽, 에지에서 충분히 떨어진 저그래디언트 지점)에서 샘플을
		// 자동 추출해 두고, 채점 시 그 자리에 에지가 존재하는 비율(오염비율)로 감산한다:
		//   score' = max(0, score − λ·ramp(오염비율))   (≤2% 무시 ~ ≥15% 전액, 선형)
		// 데드존(2%)이 내부 소결함(포어)·노이즈를, 감산 상한(λ)이 중첩 투영(X-ray)을
		// 보호한다. 균질 내부가 없는 템플릿은 샘플이 추출되지 않아 자동 무효(무영향).
		// 권장 0.5~1(임계 근접 오검출 기각엔 0.8 안팎). 탐색 파라미터라 train/load 후 변경 가능.
		void setEmptyRegionPenalty(float lambda);
		float getEmptyRegionPenalty() const;
		// train 에서 추출된 empty 샘플 수(디버그/리포트용. 0 이면 페널티 비활성과 동일).
		size_t getEmptyRegionSampleCount() const;

		// 서브픽셀/서브도 정밀화 사용 여부.
		void setRefine(bool enable);
		bool getRefine() const;
		// GPU/CPU 는 입력 이미지의 메모리 타입(RgMemGpu/RgMemHost)으로 자동 결정한다.

		// 설정한 패턴/조건으로 모델을 학습한다(execute 전 1회).
		void train();

		// 학습된 모델 요소 수(디버그/리포트용).
		size_t getModelFeatureCount() const;

		// 학습된 레벨0 모델 피처 조회(상위 계층의 point-GHT 등 재활용용).
		void getModelFeatures(std::vector<GeometricModelFeature>& out) const;

		// train 에서 Auto(edgeStrength×p99)로 산출된 절대 임계값을 조회한다.
		float getEdgeThreshold() const;
		// 절대 임계값을 직접 고정한다(설정 시 train 의 Auto 산출을 건너뛴다).
		void setEdgeThresholdAbsolute(float threshold);

		// 셋업 시각화: 학습 에지 검출 이미지(레벨0, edge 임계화). 로드된 모델은 null.
		RgImage2bPtr getEdgeImage() const;

		// 탐색(execute) 시 검출 에지 이미지를 결과에 담을지 여부(디버깅용, 기본 off).
		void setKeepRunVisuals(bool enable);
		bool getKeepRunVisuals() const;

		// 학습된 모델을 파일로 저장/로드한다(train 대체, 템플릿 영상 불필요).
		// 확장자로 형식 결정(.bin/.json/.xml), 기본 바이너리.
		void saveModel(const rg::String& path) const;
		bool loadModel(const rg::String& path);

		// 내부 직렬화(상위 모듈 합성용 — 바이너리 블롭).
		std::string serializeModel() const;
		bool deserializeModel(const std::string& blob);

	public:
		std::unique_ptr<GeometricMatchingParamImpl> m_impl;
	};

	// ---------------------------------------------------------------- 결과

	class RIGELANALYSIS_API GeometricMatchingResult
	{
	public:
		GeometricMatchingResult();
		GeometricMatchingResult(const RgPoint2f& center, float angleDeg, float scale, float score,
			const RgSize2u& templSize, float aspect = 1.0f);
		~GeometricMatchingResult();

	public:
		RgPoint2f location() const;                    // match 영역 좌상단(축정렬 근사)
		RgPoint2f center() const { return m_center; }  // 매치 중심(서브픽셀)
		float angle() const { return m_angle; }        // degree
		float scale() const { return m_scale; }        // 템플릿 x축 scale(sx)
		float aspect() const { return m_aspect; }      // 종횡비(sy = scale×aspect, 등방=1)
		float score() const { return m_score; }        // 0~1
		RgSize2u templateSize() const { return m_templSize; }  // 학습 템플릿 크기(픽셀)

		RgMatrix2x3f pose() const;
		rg::RotatedBox matchRegion() const;

	private:
		friend class GeometricMatchingResultList;
		RgPoint2f m_center;
		float m_angle;
		float m_scale;
		float m_aspect;
		float m_score;
		RgSize2u m_templSize;
	};

	RIGELANALYSIS_API std::wostream& operator<<(std::wostream& os, const GeometricMatchingResult& val);

	class RIGELANALYSIS_API GeometricMatchingResultList : public Object
	{
	public:
		using Self = GeometricMatchingResultList;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(GeometricMatchingResultList);
		rgNewMacro(Self);

	public:
		~GeometricMatchingResultList() override;

		uint numFound() const;
		double getExecutionTime() const;
		void setExecutionTime(double ms);
		RgImage2bPtr getEdgeImage() const;
		void setEdgeImage(RgImage2bPtr edgeImage);
		GeometricMatchingResult getResult(int idx) const; // score 내림차순

		// 결과를 리스트 끝에 그대로 덧붙인다(정렬·중복 억제 없음).
		// 정렬/억제/절단은 결과를 만드는 엔진의 책임이며(기존 관례), 이 메서드는 이미 확정된
		// 결과를 담기 위한 seam 이다. 따라서 호출자는 score 내림차순으로 넣어야
		// getResult(idx) 의 "score 내림차순" 규약이 유지된다.
		void addResult(const GeometricMatchingResult& result);

		// 탐색(run) 시 검출 정보(setKeepRunVisuals(true) 일 때만 채워짐).
		std::vector<GeometricPrimitive> getPrimitives() const; // 탐색 윤곽 프리미티브(shape; dense 는 비움)
		void setPrimitives(const std::vector<GeometricPrimitive>& prims);

	protected:
		GeometricMatchingResultList();
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		std::unique_ptr<GeometricMatchingResultImpl> m_impl;
	};

	// ---------------------------------------------------------------- 작업 버퍼(선택)

	struct GeometricMatchingScratchImpl;

	// 유사 크기 영상을 반복 매칭할 때 GPU 작업 버퍼를 1회 할당해 재사용한다(선택).
	// 입력과 메모리타입/크기/디바이스가 일치하면 재사용되어 매 호출 할당 비용을 없앤다.
	// GPU 입력에만 의미가 있으며, 불일치 시 내부에서 자동으로 새로 할당한다.
	class RIGELANALYSIS_API GeometricMatchingScratch
	{
	public:
		using Self = GeometricMatchingScratch;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);

		template <typename T>
		static Pointer New(Image<T, 2>* input)
		{
			Pointer val = New();
			val->create(input->getMemType(), input->getSize(), input->getDeviceID());
			return val;
		}

	public:
		GeometricMatchingScratch();
		~GeometricMatchingScratch();

		template <typename T>
		void create(Image<T, 2>* input) { create(input->getMemType(), input->getSize(), input->getDeviceID()); }
		void create(RgMemType memType, const RgSize2u& size, int devID);

		template <typename T>
		bool valid(Image<T, 2>* input) const { return valid(input->getMemType(), input->getSize(), input->getDeviceID()); }
		bool valid(RgMemType memType, const RgSize2u& size, int devID) const;

	public:
		std::unique_ptr<GeometricMatchingScratchImpl> m_impl;
	};

	// ---------------------------------------------------------------- 실행

	// 검증 대상 후보 pose (verify 입력). aspect 는 NSDMI 기본값 1(기존 집합체 초기화 호환).
	struct GeometricPose { RgPoint2f center; float angleDeg; float scale; float aspect = 1.0f; };

	template <typename T>
	class RIGELANALYSIS_API GeometricMatching
	{
	public:
		// 전수 탐색으로 패턴을 찾는다.
		static GeometricMatchingResultListPtr execute(Image<T, 2>* input, GeometricMatchingParam<T>* param);

		// 주어진 후보 pose 들만 점수·정밀화한다(전수 탐색 없음).
		// 상위 계층(예: 형상 기반 매칭)이 생성한 가설을 확정·정밀화할 때 사용.
		// scratch: 동일 크기 영상을 반복 처리할 때 작업 버퍼 재사용(선택, nullptr=매 호출 할당).
		static GeometricMatchingResultListPtr verify(Image<T, 2>* input, GeometricMatchingParam<T>* param,
			const std::vector<GeometricPose>& candidates, GeometricMatchingScratch* scratch = nullptr);

		// verify 와 동일하나, 입력 영상 대신 외부에서 미리 계산한 gradient(dx,dy: blur σ=1 + Sobel,
		// GPU float)를 받아 blur+Sobel 재계산을 피한다. 상위 계층이 같은 gradient 로 Canny(프리미티브)
		// 와 dense 검증을 함께 수행할 때 프레임당 blur+Sobel 중복을 제거한다. GPU 전용.
		static GeometricMatchingResultListPtr verifyWithGradient(Image<float, 2>* dxGpu, Image<float, 2>* dyGpu,
			GeometricMatchingParam<T>* param, const std::vector<GeometricPose>& candidates,
			GeometricMatchingScratch* scratch = nullptr);
	};
}

template <typename T>
rg::GeometricMatchingResultListPtr rgGeometricMatching(rg::Image<T, 2>* input, rg::GeometricMatchingParam<T>* param)
{
	return rg::GeometricMatching<T>::execute(input, param);
}
