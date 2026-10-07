#pragma once

/**
 * @file RgQaComparableSeries.h
 * @brief 완료 RunRecord에서 deterministic comparable series를 재구성한다.
 * @ingroup Qa
 */

#include "RgQaApi.h"
#include "RgQaValues.h"

#include <memory>
#include <string>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4251)
#endif

namespace rg
{
	/**
	 * @brief comparable series에 포함할 연속 환경 조건의 inclusive 허용 범위이다.
	 * @details QaComparableSeriesPolicy가 key 오름차순으로 정규화하고 projection 동안 값으로 소유한다.
	 * @ingroup QaClass
	 */
	struct QaComparableConditionRange final
	{
		std::string key;           ///< QaRunEnvironmentCondition::key와 정확히 대응하는 안정 조건 코드이다.
		std::string canonicalUnit; ///< 조건 값과 경계에 공통으로 적용되는 비어 있지 않은 canonical 단위이다.
		double minInclusive = 0.0; ///< canonicalUnit 단위의 유한한 inclusive 최솟값이다.
		double maxInclusive = 0.0; ///< canonicalUnit 단위의 유한한 inclusive 최댓값이다.
	};

	/**
	 * @brief comparable projection에 적용하는 연속 환경 조건 gate이다.
	 * @details 생성 시 조건을 검증하고 key 순서로 고정하므로 여러 projection에서 안전하게 재사용할 수 있다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaComparableSeriesPolicy final
	{
	  public:
		/**
		 * @param ranges 조건 key가 고유하고 경계가 유한하며 minInclusive가 maxInclusive 이하인 범위 목록.
		 * @return 검증 후 key 오름차순으로 정렬한 정책 또는 첫 진단.
		 */
		static QaCreateResult<QaComparableSeriesPolicy> create(std::vector<QaComparableConditionRange> ranges);
		/** @return 이 객체 수명 동안 유효한 key 오름차순 조건 범위. */
		const std::vector<QaComparableConditionRange>& ranges() const noexcept;

	  private:
		explicit QaComparableSeriesPolicy(std::vector<QaComparableConditionRange> ranges);
		std::vector<QaComparableConditionRange> ranges_;
	};

	/**
	 * @brief 하나의 comparable series를 식별하는 모든 discrete 비교 축이다.
	 * @details 장비·촬영·계산 protocol과 metric 정의를 값으로 소유하며 canonical 축 순서로 비교한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaComparableSeriesKey final
	{
	  public:
		/** @return key 수명 동안 유효한 장비 identity 참조. */
		const std::string& equipmentIdentity() const noexcept;
		/** @return key 수명 동안 유효한 firmware identity 참조. */
		const std::string& firmwareIdentity() const noexcept;
		/** @return key 수명 동안 유효한 correction identity 참조. */
		const std::string& correctionIdentity() const noexcept;
		/** @return key 수명 동안 유효한 detector identity 참조. */
		const std::string& detectorIdentity() const noexcept;
		/** @return key 수명 동안 유효한 acquisition mode identity 참조. */
		const std::string& modeIdentity() const noexcept;
		/** @return key 수명 동안 유효한 geometry identity 참조. */
		const std::string& geometryIdentity() const noexcept;
		/** @return key 수명 동안 유효한 calibration identity 참조. */
		const std::string& calibrationIdentity() const noexcept;
		/** @return key 수명 동안 유효한 discrete environment identity 참조. */
		const std::string& environmentIdentity() const noexcept;
		/** @return 선택 Job 계산 protocol canonical payload의 64자리 lowercase SHA-256. */
		const std::string& calculationProtocolSha256() const noexcept;
		/** @return 정규화한 bound-acquisition protocol의 64자리 lowercase SHA-256. */
		const std::string& acquisitionProtocolSha256() const noexcept;
		/** @return key 수명 동안 유효한 metric 의미와 typed payload 정의 참조. */
		const QaMetricDefinition& metricDefinition() const noexcept;
		/** @param other 비교할 series key. @return canonical 축·metric 순서에서 현재 key가 앞서면 true. */
		bool operator<(const QaComparableSeriesKey& other) const noexcept;

	  private:
		friend class QaComparableSeriesProjection;
		friend class QaComparableSeriesKeyCodecAccess;
		QaComparableSeriesKey(std::vector<std::string> axes, QaMetricDefinition metric);
		std::vector<std::string> axes_;
		QaMetricDefinition metric_;
	};

	/**
	 * @brief 원래 typed metric과 Run/attempt/input provenance를 깊게 보존하는 series point이다.
	 * @details context는 원본 Run에 있을 때만 소유하며 numeric view는 원래 정수 정밀도를 double로 변환하지 않는다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaComparableSeriesPoint final
	{
	  public:
		/** @param other context를 포함해 깊게 복사할 point. */
		QaComparableSeriesPoint(const QaComparableSeriesPoint& other);
		/** @param other context를 포함해 깊게 복사할 point. @return 현재 point. */
		QaComparableSeriesPoint& operator=(const QaComparableSeriesPoint& other);
		/** @param other 소유 provenance를 이동할 point. */
		QaComparableSeriesPoint(QaComparableSeriesPoint&& other) noexcept = default;
		/** @param other 소유 provenance를 이동할 point. @return 현재 point. */
		QaComparableSeriesPoint& operator=(QaComparableSeriesPoint&& other) noexcept = default;
		/** @return 원본 Run을 식별하는 lowercase UUIDv4. */
		const std::string& runId() const noexcept;
		/** @return 원본 외부 Run identity이며 지정하지 않았으면 빈 문자열. */
		const std::string& externalRunId() const noexcept;
		/** @return 원본 attempt를 식별하는 lowercase UUIDv4. */
		const std::string& attemptId() const noexcept;
		/** @return series 정렬 기준인 원본 Run 시작 UTC Unix milliseconds. */
		std::int64_t runStartedAtUtcMs() const noexcept;
		/** @return 원본 Run 완료 UTC Unix milliseconds. */
		std::int64_t runFinalizedAtUtcMs() const noexcept;
		/** @return 원본 Observation의 대표 촬영 UTC Unix milliseconds. */
		std::int64_t observationEffectiveAtUtcMs() const noexcept;
		/** @return point 수명 동안 유효한 원본 target provenance 참조. */
		const QaToolTargetIdentity& target() const noexcept;
		/** @return point 수명 동안 유효한 원본 attempt의 exact input/acquisition binding snapshot. */
		const QaInputBindingSet& inputBindings() const noexcept;
		/** @return 원본 Run이 비교 context를 보유하면 true. */
		bool hasContext() const noexcept;
		/** @return point 수명 동안 유효한 원본 Run context. @throws std::logic_error context가 없으면 발생한다. */
		const QaRunContext& context() const;
		/** @return point 수명 동안 유효한 원본 typed Observation 참조. */
		const QaObservation& observation() const noexcept;
		/** @return observation이 Valid Float64, UInt64 또는 Int64 값을 가지면 true. */
		bool hasNumericValue() const noexcept;
		/** @return point 수명 동안 유효하며 원래 정밀도를 보존한 numeric value. @throws std::logic_error numeric view가
		 * 없으면 발생한다. */
		const QaMetricValue& numericValue() const;

	  private:
		friend class QaComparableSeriesProjection;
		QaComparableSeriesPoint(std::string runId, std::string externalRunId, std::string attemptId,
		                        std::int64_t runStartedAtUtcMs, std::int64_t runFinalizedAtUtcMs,
		                        std::int64_t observationEffectiveAtUtcMs, QaToolTargetIdentity target,
		                        QaInputBindingSet inputBindings, const QaRunContext* context,
		                        QaObservation observation);
		std::string runId_, externalRunId_, attemptId_;
		std::int64_t runStartedAtUtcMs_;
		std::int64_t runFinalizedAtUtcMs_;
		std::int64_t observationEffectiveAtUtcMs_;
		QaToolTargetIdentity target_;
		QaInputBindingSet inputBindings_;
		std::unique_ptr<QaRunContext> context_;
		QaObservation observation_;
	};

	/**
	 * @brief 한 canonical key에 속하는 comparable point의 결정적 정렬 목록이다.
	 * @details point는 Run 시작 시각, runId, attemptId, metric key 순서로 정렬된다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaComparableSeries final
	{
	  public:
		/** @return series 수명 동안 유효한 canonical comparable key 참조. */
		const QaComparableSeriesKey& key() const noexcept;
		/** @return series 수명 동안 유효한 Run 시작 시각, Run, attempt, metric 순서의 points. */
		const std::vector<QaComparableSeriesPoint>& points() const noexcept;

	  private:
		friend class QaComparableSeriesProjection;
		QaComparableSeries(QaComparableSeriesKey key, std::vector<QaComparableSeriesPoint> points);
		QaComparableSeriesKey key_;
		std::vector<QaComparableSeriesPoint> points_;
	};

	/**
	 * @brief 비교에서 제외됐지만 전체 원본 provenance를 보존하는 observation point이다.
	 * @details context가 없는 제외 사유도 point의 optional context 표현을 통해 손실 없이 유지한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaNotComparablePoint final
	{
	  public:
		/** @return 이 객체 수명 동안 유효한 제외 observation의 전체 원본 provenance 참조. */
		const QaComparableSeriesPoint& point() const noexcept;
		/** @return 이 객체 수명 동안 유효한 비교 제외 사유의 안정 코드 참조. */
		const std::string& reasonCode() const noexcept;

	  private:
		friend class QaComparableSeriesProjection;
		QaNotComparablePoint(QaComparableSeriesPoint point, std::string reasonCode);
		QaComparableSeriesPoint point_;
		std::string reasonCode_;
	};
	/**
	 * @brief 충돌하는 duplicate 때문에 Run 전체를 제외한 결과이다.
	 * @details projection 결과에서 runId 오름차순으로 정렬되며 결과 객체가 값을 소유한다.
	 * @ingroup QaClass
	 */
	struct QaRejectedRun final
	{
		std::string runId;      ///< 제외한 원본 Run의 lowercase UUIDv4이다.
		std::string reasonCode; ///< Run 전체 제외 사유를 나타내는 안정 코드이다.
	};

	/**
	 * @brief committed RunRecord에서 부작용 없이 comparable series를 투영한 결과이다.
	 * @details 입력 순서와 무관하게 series, not-comparable point, rejected Run을 각각 결정적으로 정렬한다.
	 * @ingroup QaClass
	 */
	class RIGELQA_API QaComparableSeriesProjection final
	{
	  public:
		/**
		 * @param records committed RunRecord snapshot 목록.
		 * @param policy 연속 환경 조건 허용 범위 정책.
		 * @return 입력 순서와 무관한 comparable, not-comparable, rejected 분류 결과 또는 첫 진단.
		 */
		static QaCreateResult<QaComparableSeriesProjection> create(const std::vector<QaRunRecord>& records,
		                                                           const QaComparableSeriesPolicy& policy);
		/** @return projection 수명 동안 유효한 canonical key 순서의 comparable series. */
		const std::vector<QaComparableSeries>& series() const noexcept;
		/** @return projection 수명 동안 유효한 Run 시작 시각, Run, attempt, metric 순서의 제외 point. */
		const std::vector<QaNotComparablePoint>& notComparablePoints() const noexcept;
		/** @return projection 수명 동안 유효한 runId 순서의 충돌 제외 Run. */
		const std::vector<QaRejectedRun>& rejectedRuns() const noexcept;

	  private:
		QaComparableSeriesProjection(std::vector<QaComparableSeries> series,
		                             std::vector<QaNotComparablePoint> notComparable,
		                             std::vector<QaRejectedRun> rejected);
		std::vector<QaComparableSeries> series_;
		std::vector<QaNotComparablePoint> notComparable_;
		std::vector<QaRejectedRun> rejected_;
	};
} // namespace rg

#ifdef _MSC_VER
#pragma warning(pop)
#endif
