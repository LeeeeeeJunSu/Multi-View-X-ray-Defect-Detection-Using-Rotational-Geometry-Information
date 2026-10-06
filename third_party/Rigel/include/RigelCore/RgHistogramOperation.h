///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgHistogramOperation.h

#ifndef __RG_HISTOGRAM_OPERATION__
#define __RG_HISTOGRAM_OPERATION__

namespace rg
{
    /**
     * @ingroup CoreFunction
     * @brief 원본 히스토그램에서 특정 밝기 범위([minVal, maxVal])에 해당하는 구간만 추출하여 새로운 히스토그램을 생성합니다.
     * * @details
     * 이 함수는 전체 데이터 중 특정 관심 대역(ROI)의 분포만 집중적으로 분석하고자 할 때 사용합니다.
     * 특히, 배경 노이즈나 무관한 거대 피크가 통계치(Otsu의 분산, Kapur의 엔트로피 등)를 왜곡하는 것을 방지할 수 있습니다.
     * * @note
     * 생성된 서브 히스토그램은 인자로 전달된 minVal, maxVal을 새로운 물리적 범위(Range)로 가지며,
     * 이를 통해 모든 Threshold 알고리즘을 'In-Range' 모드로 동작하게 만드는 유틸리티 역할을 수행합니다.
     * * @param src 원본 히스토그램 객체
     * @param minVal 추출할 범위의 시작 값 (예: CT의 경우 특정 HU 시작점)
     * @param maxVal 추출할 범위의 끝 값 (예: CT의 경우 특정 HU 끝점)
     * @return rg::HistogramPtr 추출된 범위를 담은 새로운 히스토그램 객체. 유효하지 않은 범위일 경우 nullptr 반환.
     * * @code
     * // [활용 예시: CT 데이터에서 뼈(Bone) 영역 내의 세부 임계값 찾기]
     * // 1. 전체 히스토그램에서 뼈 조직 대역(200 HU ~ 2000 HU)만 추출
     * auto boneHist = rg::histogramSubRange(fullHist, 200.0f, 2000.0f);
     * * // 2. 추출된 히스토그램을 기반으로 Otsu 임계값 계산
     * // 전체 영상의 Air(-1000)나 Fat 피크에 방해받지 않고, 오직 뼈 조직 내에서의
     * // 치밀골(Cortical)과 해면골(Cancellous)을 가르는 최적의 임계값을 얻을 수 있음.
     * float boneThreshold = rg::HistogramOtsuThreshold(boneHist);
     * @endcode
     */
    RIGELCORE_API rg::HistogramPtr histogramSubRange(
        const rg::HistogramPtr src,
        float minVal,
        float maxVal);

    /**
     * @ingroup CoreFunction
     * @brief 히스토그램의 특정 백분위 범위를 계산합니다.
     * @details 상/하위 노이즈 빈을 제외한 유효 데이터 범위를 파악할 때 유용합니다.
     * @param lowPercentile 하위 컷오프 비율 (0.0~1.0, 예: 0.01은 하위 1%)
     * @param highPercentile 상위 컷오프 비율 (0.0~1.0, 예: 0.99는 상위 1% 제외)
     * @return float2 x: 시작 값, y: 끝 값
     */
    RIGELCORE_API rg::float2 histogramTrimmedRange(
        const rg::HistogramPtr hist,
        float lowPercentile,
        float highPercentile
    );

    /**
     * @ingroup CoreFunction
     * @brief 양방향 마진 비율을 이용해 히스토그램 범위를 계산합니다.
     * @param lowMargin 하위 컷 비율
     * @param highMargin 상위 컷 비율
     */
    inline float2 histogramRangeByMargin(
        const rg::HistogramPtr hist,
        float lowMargin,
        float highMargin
    )
    {
        return histogramTrimmedRange(hist, lowMargin, 1.0f - highMargin);
    }

    /** * @ingroup CoreFunction
     * @brief 히스토그램의 산술 평균을 계산합니다.
     */
    RIGELCORE_API float histogramMean(const rg::HistogramPtr hist);

    /** * @ingroup CoreFunction
     * @brief 빈도수가 가장 높은 최빈값(Peak point)을 반환합니다.
     */
    RIGELCORE_API float histogramMode(const rg::HistogramPtr hist);

    /** * @ingroup CoreFunction
     * @brief 누적 빈도가 50%가 되는 중앙값을 반환합니다.
     */
    RIGELCORE_API float histogramMedian(const rg::HistogramPtr hist);

    /** * @ingroup CoreFunction
     * @brief 히스토그램의 정보 무질서도(Entropy)를 계산합니다.
     */
    RIGELCORE_API float histogramEntropy(const rg::HistogramPtr hist);

    // -------------------------------------------------------------------------
    // Threshold (임계값 설정)
    // -------------------------------------------------------------------------

    /**
     * @ingroup CoreFunction
     * @brief 오츠(Otsu) 임계값 계산
     * @details 배경과 객체 사이의 클래스 간 분산을 최대화하는 지점을 찾습니다.
     * 두 집단의 크기가 비슷하고 이봉 분포(Bimodal)일 때 가장 효과적입니다.
     */
    RIGELCORE_API float histogramOtsuThreshold(const rg::HistogramPtr hist);

    /**
     * @ingroup CoreFunction
     * @brief Isodata (Ridler-Calvard) 반복적 임계값 선택 알고리즘
     * * @details
     * 배경과 전경 두 집단의 평균값의 산술적 중앙치를 임계값으로 채택하는 방식입니다.
     * 반복(Iteration)을 통해 배경 평균(mB)과 전경 평균(mF)을 구하고,
     * T = (mB + mF) / 2 가 수렴할 때까지 임계값을 갱신합니다.
     * * [특징]
     * 1. 두 집단의 크기가 불균형할 때 Otsu보다 안정적인 결과를 내는 경향이 있습니다.
     * 2. 히스토그램이 이봉 분포(Bimodal)를 따를 때 수학적으로 최적의 균형점을 찾습니다.
     * 3. CT 영상에서 특정 밀도 범위를 반복적으로 좁혀가며 탐색할 때 유용합니다.
     * * @param eps 수렴 판정 임계치. 보통 1e-4 정도면 충분한 정밀도를 얻습니다.
     */
    RIGELCORE_API float histogramIsodataThreshold(
        const rg::HistogramPtr hist,
        int maxIterations = 100,
        float eps = 1e-4f,
        float initialThreshold = -1.0f);

    /**
     * @ingroup CoreFunction
     * @brief 피크(Peak) 기반 임계값 계산
     * @details 히스토그램의 두 주요 로컬 맥시멈 사이의 가장 깊은 계곡(Valley)을 찾습니다.
     * 시각적으로 명확한 골짜기가 존재할 때 직관적인 결과를 제공합니다.
     */
    RIGELCORE_API float histogramPeakThreshold(const rg::HistogramPtr hist);


	enum class TriangleSide {
		Auto,   // 피크 위치를 분석하여 자동으로 더 먼 쪽 끝점을 선택 (기본값)
		Left,   // 피크 기준 왼쪽(Min) 끝점과 연결 강제 (밝은 배경/어두운 객체)
		Right   // 피크 기준 오른쪽(Max) 끝점과 연결 강제 (어두운 배경/밝은 객체)
	};

    /**
	 * @ingroup CoreFunction
	 * @brief 삼각형(Triangle / Zack) 임계값 계산
	 * * @details
	 * 히스토그램의 최고 피크(Peak)와 데이터의 끝점(End)을 잇는 가상의 직선을 긋고,
	 * 그 직선에서 히스토그램 곡선까지의 수직 거리가 최대가 되는 지점을 임계값으로 결정합니다.
	 * 배경이 지배적이고 객체가 적은(Unbalanced) 분포에서 에지(Edge)를 찾는 데 매우 효과적입니다.
	 * * @param hist 대상 히스토그램
	 * @param side 직선을 연결할 방향 설정
	 * - TriangleSide::Auto: 피크 위치를 분석하여 더 먼 쪽 꼬리(Tail)를 자동으로 선택합니다.
	 * - TriangleSide::Left: 피크와 왼쪽 시작점(Min)을 연결합니다. (예: 밝은 배경 속 어두운 물체 탐색 시)
	 * - TriangleSide::Right: 피크와 오른쪽 끝점(Max)을 연결합니다. (예: 어두운 배경 속 밝은 물체 탐색 시)
	 * * @return 결정된 임계값 (물리적 단위)
	 * * @code
	 * // [활용 예시]
	 * // 1. 일반적인 상황 (어두운 배경에서 밝은 뼈 분리): 자동으로 오른쪽 꼬리 탐색
	 * float t1 = rg::histogramTriangleThreshold(hist);
	 * * // 2. 특수한 상황 (밝은 연조직 내부에 포함된 어두운 지방층 탐색): 왼쪽 방향 강제
	 * float t2 = rg::histogramTriangleThreshold(hist, rg::TriangleSide::Left);
	 * @endcode
	 */
	RIGELCORE_API float histogramTriangleThreshold(
		const rg::HistogramPtr hist,
		TriangleSide side = TriangleSide::Auto
	);

    /**
     * @ingroup CoreFunction
     * @brief 카푸르(Kapur) 엔트로피 임계값 계산
     * @details 임계값으로 나뉜 두 집단의 엔트로피 합을 최대화합니다.
     * 오츠보다 정보 분포의 균일성을 중시하며, 노이즈 환경에서 정교한 에지를 잡는 특징이 있습니다.
     */
    RIGELCORE_API float histogramKapurThreshold(const rg::HistogramPtr hist);

    // -------------------------------------------------------------------------
    // Comparison (분포 비교 및 유사도)
    // -------------------------------------------------------------------------

    /**
     * @ingroup CoreFunction
     * @brief 피어슨 상관계수(Correlation)
     * @details 두 히스토그램의 형태적 유사성을 측정합니다. (1.0: 일치, 0: 무관, -1.0: 반전)
     */
    RIGELCORE_API float histogramCorrelation(const rg::HistogramPtr h1, const rg::HistogramPtr h2);

    /**
     * @ingroup CoreFunction
     * @brief 카이제곱(Chi-Square) 거리
     * @details 빈도수의 차이를 측정합니다. 0에 가까울수록 동일하며 낮은 빈도 구간의 차이에 민감합니다.
     */
    RIGELCORE_API float histogramChiSquare(const rg::HistogramPtr h1, const rg::HistogramPtr h2);

    /**
     * @ingroup CoreFunction
     * @brief 히스토그램 교차(Intersection)
     * @details 두 분포가 공통으로 포함하는 영역의 크기를 계산합니다. (1.0: 완전 중첩)
     */
    RIGELCORE_API float histogramIntersection(const rg::HistogramPtr h1, const rg::HistogramPtr h2);

    /**
     * @ingroup CoreFunction
     * @brief 바타차야 거리(Bhattacharyya Distance)
     * @details 두 확률 분포의 겹침 정도를 형태적으로 측정합니다.
     * 0이면 완벽 일치, 1이면 완전히 다른 분포를 의미하며 정합 분석에 효과적입니다.
     */
    RIGELCORE_API float histogramBhattacharyya(const rg::HistogramPtr h1, const rg::HistogramPtr h2);

    // -------------------------------------------------------------------------
    // Transformation & Processing (변환 및 처리)
    // -------------------------------------------------------------------------

    /**
     * @ingroup CoreFunction
     * @brief 누적 히스토그램(CDF) 생성
     * @details 빈도수를 순차적으로 누적한 히스토그램을 반환합니다. 평활화나 백분위 탐색의 기초가 됩니다.
     */
    RIGELCORE_API rg::HistogramPtr histogramCumulative(const rg::HistogramPtr hist);

    /**
     * @ingroup CoreFunction
     * @brief 히스토그램 스무딩 (Smoothing)
     * @details 이동 평균 또는 가우시안 필터를 적용하여 노이즈를 제거합니다.
     * Threshold 알고리즘 적용 전처리 단계로 권장됩니다.
     * @param sigma 표준편차 (값이 클수록 부드러워짐, 0이면 이동평균)
     * @param kernelSize 필터 창 크기 (홀수)
     */
    RIGELCORE_API rg::HistogramPtr histogramSmooth(const rg::HistogramPtr hist, float sigma, int kernelSize);
}

#endif