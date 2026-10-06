#pragma once
#include "RgGeometricMatching.h"
#include "RigelCore/RgMatrixRotation.h"

// =====================================================================================
// RgCorrMatching
//
// 상관(area) 기반 회전 대응 템플릿 매칭. 학습한 패턴을 입력 영상에서 찾아
// 위치(서브픽셀)와 회전각(서브도)을 반환한다. 2D 전용, 스케일은 1 고정이다.
//
// 회전을 전수 탐색하면 각도 수만큼 전체 매칭이 반복되어 비용이 과다하므로,
// coarse-to-fine 가우시안 피라미드로 최상층(저해상도)에서만 전 각도를 스윕하고
// 하강하며 후보 주변만 국소 탐색한다.
//
// 점수는 마스크드 정규화 상관계수(NCC)라 [-1, 1] 범위이며 1 이 완전 일치다.
// 조명(밝기 offset/gain) 변화에 불변이고, 고대비 방해 구조가 진짜 매칭을 이기지 않는다.
// 형상(윤곽) 기반인 GeometricMatching 과 달리 화소 밝기 분포 전체를 쓰므로
// 텍스처가 있는 패턴에 강하고, 큰 가림(occlusion)에는 약하다.
//
// 사용 흐름:
//   CorrMatchingParam 으로 패턴과 탐색 조건을 설정 -> train() -> CorrMatching::execute().
// 결과는 GeometricMatchingResult(중심/각도/score, scale=1, aspect=1)로 반환되어
// GeometricMatching 계열과 동일하게 소비할 수 있다.
//
// param 은 내부 작업 버퍼(피라미드/FFT plan/회전 템플릿 캐시)를 프레임 간 재사용하므로,
// 동일 param 인스턴스의 동시(멀티스레드 병행) execute 는 지원하지 않는다.
// 디바이스 자원은 첫 execute 에서 입력의 메모리 타입/디바이스/크기에 맞춰 만들어지고
// 캐시된다. 조건이 바뀌면 예외 없이 다시 만들지만, host 와 GPU 를 번갈아 호출하면
// 매번 재구축이라 권장하지 않는다.
//
// 좌표 규약: 매칭은 NCC 유효 영역 (W - w + 1) 안에서만 이루어지므로, 영상 경계에
// 걸친 인스턴스는 원리적으로 검출되지 않는다.
// =====================================================================================

namespace rg
{
	struct CorrMatchingParamImpl;

	// 채점(지지) 영역의 모양.
	enum class CorrSupportRegion
	{
		Circle,	// 템플릿 중심의 내접원. 회전 대칭이라 임의 각도 탐색에 안전하다(기본값).
		Rect,	// 템플릿 전체(사각). 회전 없음(setAngleRange(0, 0))에서만 허용된다.
	};

	template <typename T>
	class RIGELANALYSIS_API CorrMatchingParam : public Object
	{
	public:
		using Self = CorrMatchingParam;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(CorrMatchingParam);
		rgNewMacro(Self);

	public:
		CorrMatchingParam();
		~CorrMatchingParam() override;

		// 패턴(템플릿) 영상을 설정한다. 내부에서 즉시 float 로 캐스팅해 보관하므로
		// 호출 후 원본을 유지할 필요가 없다.
		//
		// 기본 채점 영역은 템플릿 중심의 내접원(반경 min(w, h)/2 - 2px)이다. 회전 보간이
		// 템플릿 경계 바깥의 0 을 끌어오지 않도록 2px 를 줄인다(setSupportRegion 참고).
		// userMask 를 주면 내접원과 AND 된다. 이 마스크는 회전과 함께 돌지 않는
		// 고정 마스크(뱅크 전체 공유)이므로, 회전 탐색에는 회전 대칭 마스크
		// (예: 중심 구멍 제외, 고리 영역)를 권장한다.
		void setTemplate(Image<T, 2>* templateImage, MaskImage<2>* userMask = nullptr);

		// 채점 영역의 모양을 고른다. 기본 Circle.
		//
		// Rect 는 템플릿 전체(사각)를 채점 영역으로 쓰므로 모서리에만 특징이 있는 패턴에
		// 유리하다. 다만 사각 영역은 회전 대칭이 아니라 회전 보간이 만든 템플릿 밖의 0 이
		// 채점 영역 안으로 들어와 점수를 오염시킨다. 그래서 회전 없음
		// (setAngleRange(0, 0)) 에서만 허용하며, 그 외의 각도 범위로 train() 하면
		// InvalidArgument 를 던진다.
		// Rect 에서 userMask 를 주면 내접원과 AND 하지 않고 userMask 자체가 채점 영역이 된다.
		void setSupportRegion(CorrSupportRegion region);
		CorrSupportRegion getSupportRegion() const;

		// 탐색 영상 크기를 미리 고정한다(FFT plan 크기 결정). 지정하지 않으면
		// 첫 execute 의 입력 크기를 사용한다.
		void setSearchImageSize(const Size<uint, 2>& size);
		Size<uint, 2> getSearchImageSize() const;

		// 탐색할 회전 각도 범위(degree). 기본 (-180, 180].
		// 범위 자체는 +180 을 넘어도 되지만(예: 170 ~ 190), 결과 각도는 항상 (-180, 180] 로
		// 정규화되어 반환된다.
		void setAngleRange(float minDeg, float maxDeg);
		void getAngleRange(float& minDeg, float& maxDeg) const;

		// 검출 수용 임계값(0~1, 1=완전 일치). 기본 0.7.
		void setMinScore(float score0to1);
		float getMinScore() const;

		// 찾을 최대 인스턴스 수. 기본 1.
		void setMaxMatches(int n);
		int getMaxMatches() const;

		// 중복 제거 거리 비율(템플릿 대각 기준). 기본 0.4.
		void setMinDistanceRatio(float ratio);
		float getMinDistanceRatio() const;

		// 해상도 계층 수(0 = 자동). 자동은 최상층 마스크 반경이 6px 이상 남는 최대 계층이다.
		// 지정값이라도 내부 상한(6)과 최소 마스크 반경 조건에 걸리면 조용히 줄어들 수 있으므로,
		// 실제로 사용된 계층 수는 train() 후 getLevelsUsed() 로 확인한다.
		void setNumLevels(int levels);
		int getNumLevels() const;

		// 설정한 패턴/조건으로 모델(템플릿 피라미드, 레벨별 각도 스텝, 최상층 회전 템플릿)을
		// 학습한다(execute 전 1회). 디바이스 자원은 첫 execute 에서 만들어진다.
		void train();

		// train 이 실제로 사용한 계층 수
		int getLevelsUsed() const;

		// train 이 산출한 레벨별 각도 스텝(degree). 0 = 최하층(원본 해상도).
		float getAngleStepDeg(int level) const;

		// 최상층 전 각도 스윕에서 평가되는 각도 수
		int getTopAngleCount() const;

		// 최근 execute 의 최상층 스윕 소요 시간(ms, 진단용).
		double getLastTopSweepTime() const;

	public:
		std::unique_ptr<CorrMatchingParamImpl> m_impl;
	};



	template <typename T>
	class RIGELANALYSIS_API CorrMatching
	{
	public:
		// 학습한 패턴을 입력 영상에서 찾는다. GPU/CPU 는 입력 이미지의 메모리 타입으로 자동 선택된다.
		static GeometricMatchingResultListPtr execute(Image<T, 2>* input, CorrMatchingParam<T>* param);
	};
}


template <typename T>
rg::GeometricMatchingResultListPtr rgCorrMatching(rg::Image<T, 2>* input, rg::CorrMatchingParam<T>* param)
{
	return rg::CorrMatching<T>::execute(input, param);
}




// =====================================================================================
// RgCorrMatching3 (3D)
//
// 3D 볼륨의 상관(area) 기반 템플릿 매칭. 이동(translation)과 3 축 오일러 회전을 다루며
// 스케일은 1 고정이다.
//
// 2D 와 같은 coarse-to-fine 가우시안 피라미드 구조를 쓴다. 최상층(가장 작은 레벨)에서만
// 전역 매칭(FFT 기반 NCC)을 수행하고, 하강하면서 후보 주변만 국소 평가한다. 최하층에서
// (x, y, z) 3 축 2 차 피팅으로 서브복셀 정밀화를 한다. 회전을 켜면 최상층에서 각도 격자를
// 전수 스윕하고(마스크를 공유하는 템플릿 뱅크라 분모 계산이 격자 전체에서 1 회로 줄어든다),
// 하강하면서 각도도 함께 좁힌다.
//
// 채점(지지) 영역은 자동으로 정해지며 별도 설정 API 가 없다.
//   회전 없음 : 템플릿 전체(사각)
//   회전 있음 : 템플릿 중심의 내접구(반경 min(w,h,d)/2 - 2). 회전 대칭이라 임의 각도에서
//               같은 복셀 집합을 채점한다.
//   사용자 마스크는 위 규칙과 항상 AND 된다. 이 마스크는 회전과 함께 돌지 않는 고정
//   마스크이므로, 회전 탐색에는 회전 대칭 마스크(예: 구 껍질, 중심 구멍 제외)를 권장한다.
//
// 점수는 (마스크드) 정규화 상관계수(NCC)라 [-1, 1] 범위이며 1 이 완전 일치다.
//
// 결과는 CorrMatching3ResultList 로 반환된다. 중심 좌표(서브복셀) + 오일러 각(서브도)이며
// getExecutionTime 은 ms 다(2D CorrMatching 과 같은 규약). 템플릿 좌상단(전면) 앵커가
// 필요하면 CorrMatching3Result::location() 을 쓴다.
//
// param 은 내부 작업 버퍼(피라미드/FFT plan/회전 템플릿 캐시)를 프레임 간 재사용하므로,
// 동일 param 인스턴스의 동시(멀티스레드 병행) execute 는 지원하지 않는다. 디바이스 자원은
// 첫 execute 에서 입력의 메모리 타입/디바이스/크기에 맞춰 만들어지고 캐시된다. 조건이 바뀌면
// 예외 없이 다시 만들지만, host 와 GPU 를 번갈아 호출하면 매번 재구축이라 권장하지 않는다.
//
// 메모리: 입력 볼륨의 float 피라미드가 상주한다(레벨 0 이 전체 볼륨 float, 총 약 1.14 배).
// 회전을 켜면 최상층 뱅크가 추가로 (격자 항목 수) x (최상층 탐색 볼륨의 FFT 크기) x 8 바이트를
// 차지한다. 이 값이 커지지 않도록 격자 항목 수와 총 바이트에 내부 상한이 걸려 있다(train 참고).
// =====================================================================================

namespace rg
{
	struct CorrMatching3ParamImpl;
	struct CorrMatching3ResultListImpl;

	// ---------------------------------------------------------------- 결과(3D)

	// 3D 매칭 인스턴스 하나. 위치는 매치 중심(서브복셀), 자세는 오일러 각(degree, 서브도)이다.
	class RIGELANALYSIS_API CorrMatching3Result
	{
	public:
		CorrMatching3Result();
		CorrMatching3Result(const RgPoint3f& center, const RgVec3f& anglesDeg, RotationOrder order,
			float score, const RgSize3u& templSize);
		~CorrMatching3Result();

	public:
		RgPoint3f center() const { return m_center; }			// 매치 중심(서브복셀)
		RgVec3f angles() const { return m_angles; }				// (rx, ry, rz) degree
		RotationOrder rotationOrder() const { return m_order; }
		float score() const { return m_score; }					// -1 ~ 1
		RgSize3u templateSize() const { return m_templSize; }

		// 템플릿 좌상단(전면) 앵커 = center - templSize/2.
		// 회전이 없을 때 이동 전용 매칭의 앵커 좌표와 같은 기준이다.
		RgVec3f location() const;

		// 템플릿 좌표 -> 영상 좌표 변환(3x4 = [R | t]). 회전 중심은 템플릿 중심(templSize/2)이다.
		RgMatrix3x4f pose() const;

	private:
		RgPoint3f m_center;
		RgVec3f m_angles;
		RotationOrder m_order;
		float m_score;
		RgSize3u m_templSize;
	};

	RIGELANALYSIS_API std::wostream& operator<<(std::wostream& os, const CorrMatching3Result& val);


	class RIGELANALYSIS_API CorrMatching3ResultList : public Object
	{
	public:
		using Self = CorrMatching3ResultList;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(CorrMatching3ResultList);
		rgNewMacro(Self);

	public:
		~CorrMatching3ResultList() override;

		uint numFound() const;

		// 총 소요 시간(ms). 2D CorrMatching 과 같은 단위다.
		double getExecutionTime() const;
		void setExecutionTime(double milliseconds);

		CorrMatching3Result getResult(int idx) const;		// score 내림차순

		// 결과를 리스트 끝에 그대로 덧붙인다(정렬·중복 억제 없음).
		// 정렬/억제/절단은 결과를 만드는 엔진의 책임이므로, 호출자는 score 내림차순으로 넣어야
		// getResult(idx) 의 순서 규약이 유지된다.
		void addResult(const CorrMatching3Result& result);

	protected:
		CorrMatching3ResultList();
		void printSelf(std::wostream& os, Indent indent) const override;

	public:
		std::unique_ptr<CorrMatching3ResultListImpl> m_impl;
	};

	rgPointerDeclaration(CorrMatching3ResultList);

	// ---------------------------------------------------------------- 파라미터(3D)

	template <typename T>
	class RIGELANALYSIS_API CorrMatching3Param : public Object
	{
	public:
		using Self = CorrMatching3Param;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(CorrMatching3Param);
		rgNewMacro(Self);

	public:
		CorrMatching3Param();
		~CorrMatching3Param() override;

		// 패턴(템플릿) 볼륨을 설정한다. 내부에서 즉시 float 로 캐스팅해 보관하므로
		// 호출 후 원본을 유지할 필요가 없다.
		//
		// 기본 채점 영역은 템플릿 전체(사각)다. userMask 를 주면 채점 영역이 그 마스크로
		// 제한된다(마스크 밖 복셀은 평균·분산·상관 어디에도 들어가지 않는다). 결함/이물처럼
		// 프레임마다 달라지는 부분을 템플릿에서 빼고 싶을 때 쓴다.
		// 마스크는 템플릿과 같은 크기여야 하며, 상위 계층으로 올라갈 때는 부모 8 복셀이 모두
		// 유효할 때만 유효한 보수적 축소가 적용된다. 그래서 성긴 마스크는 계층 수를 줄인다
		// (train() 후 getLevelsUsed() 로 확인).
		void setTemplate(Image<T, 3>* templateImage, MaskImage<3>* userMask = nullptr);

		// 탐색 볼륨 크기를 미리 고정한다(FFT plan 크기 결정). 지정하지 않으면
		// 첫 execute 의 입력 크기를 사용한다.
		void setSearchImageSize(const Size<uint, 3>& size);
		Size<uint, 3> getSearchImageSize() const;

		// 축별 탐색 회전 범위(degree). 각 축 기본 (0, 0) = 회전 없음(이동 전용).
		// 한 축이라도 (0, 0) 이 아니면 회전 모드가 되어 채점 영역이 내접구로 바뀐다.
		// min == max 인 축은 탐색하지 않고 그 각도로 고정된다.
		// 결과 각도는 항상 (-180, 180] 로 정규화되어 반환된다.
		//
		// 최상층 격자는 활성 축 스텝의 데카르트 곱이라 축을 늘릴수록 항목 수가 곱으로 늘어난다.
		// 항목 수가 내부 상한(128)을 넘으면 train() 이 InvalidArgument 를 던지므로, 3 축을
		// 동시에 넓게 열지 말고 축 범위를 좁혀서 쓴다.
		void setAngleRangeX(float minDeg, float maxDeg);
		void setAngleRangeY(float minDeg, float maxDeg);
		void setAngleRangeZ(float minDeg, float maxDeg);
		void getAngleRangeX(float& minDeg, float& maxDeg) const;
		void getAngleRangeY(float& minDeg, float& maxDeg) const;
		void getAngleRangeZ(float& minDeg, float& maxDeg) const;

		// 오일러 각 적용 순서. 기본 RotationXYZ. 결과의 각도도 이 순서로 해석한다.
		void setRotationOrder(RotationOrder order);
		RotationOrder getRotationOrder() const;

		// 검출 수용 임계값(0~1, 1=완전 일치). 기본 0.7.
		void setMinScore(float score0to1);
		float getMinScore() const;

		// 찾을 최대 인스턴스 수. 기본 1.
		void setMaxMatches(int n);
		int getMaxMatches() const;

		// 중복 제거 거리 비율(템플릿 대각 기준). 기본 0.4.
		void setMinDistanceRatio(float ratio);
		float getMinDistanceRatio() const;

		// 해상도 계층 수(0 = 자동). 회전이 없으면 자동은 최상층 템플릿의 최소 변이 12 복셀 이상
		// 남는 최대 계층이고, 회전이 있으면 최상층 마스크 반경이 6 복셀 이상 남는 최대 계층이다
		// (2D 와 같은 규칙). 상한은 4 다. 지정값이라도 이 조건이나 마스크 소멸에 걸리면 조용히
		// 줄어들 수 있으므로, 실제로 사용된 계층 수는 train() 후 getLevelsUsed() 로 확인한다.
		void setNumLevels(int levels);
		int getNumLevels() const;

		// 설정한 패턴/조건으로 모델(템플릿 피라미드, 레벨별 각도 스텝, 최상층 회전 격자)을
		// 학습한다(execute 전 1회). 디바이스 자원은 첫 execute 에서 만들어진다.
		//
		// 최상층 격자 항목 수가 내부 상한(128)을 넘으면 InvalidArgument 를 던진다.
		void train();

		// train 이 실제로 사용한 계층 수
		int getLevelsUsed() const;

		// train 이 산출한 레벨별 각도 스텝(degree, 축 공통). 0 = 최하층(원본 해상도).
		float getAngleStepDeg(int level) const;

		// 최상층 각도 격자의 항목 수(회전이 없으면 1).
		int getTopGridCount() const;

		// 해당 축(0=X, 1=Y, 2=Z)이 실제로 탐색되는지(min < max) 여부.
		bool isAngleAxisActive(int axis) const;

		// 최근 execute 의 최상층 전역 매칭 소요 시간(ms, 진단용).
		double getLastTopMatchTime() const;

		// 최근 execute 의 레벨 하강(국소 정밀화) 소요 시간(ms, 진단용).
		// getLastTopMatchTime 과 합치면 execute 시간의 대부분을 설명한다.
		double getLastDescentTime() const;

	public:
		std::unique_ptr<CorrMatching3ParamImpl> m_impl;
	};



	template <typename T>
	class RIGELANALYSIS_API CorrMatching3
	{
	public:
		// 학습한 패턴을 입력 볼륨에서 찾는다. GPU/CPU 는 입력의 메모리 타입으로 자동 선택된다.
		static CorrMatching3ResultListPtr execute(Image<T, 3>* input, CorrMatching3Param<T>* param);
	};
}


template <typename T>
rg::CorrMatching3ResultListPtr
	rgCorrMatching3(rg::Image<T, 3>* input, rg::CorrMatching3Param<T>* param)
{
	return rg::CorrMatching3<T>::execute(input, param);
}
