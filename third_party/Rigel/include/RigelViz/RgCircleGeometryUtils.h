#pragma once
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgMatrix.hpp"
#include "RigelCore/RgSphere.hpp"

namespace rg
{
	namespace viz
	{
		namespace internals
		{
			/// @ingroup VizClass
			/// @brief `CircleArcSweep` 구조체는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
			/// @details
			/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
			struct CircleArcSweep
			{
				/// @brief `startAngle` 값을 저장합니다.
				float startAngle;
				/// @brief `sweepAngle` 값을 저장합니다.
				float sweepAngle;
			};

			/// @ingroup VizFunction
			/// @brief `DistanceSquared` 작업을 수행합니다.
			/// @param p1 `p1` 인자를 전달합니다.
			/// @param p2 `p2` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			double DistanceSquared(const RgPoint2f& p1, const RgPoint2f& p2);
			/// @ingroup VizFunction
			/// @brief `IsDistinctAtScale` 조건의 만족 여부를 반환합니다.
			/// @param distanceSq `distanceSq` 인자를 전달합니다.
			/// @param maxSideSq `maxSideSq` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool IsDistinctAtScale(double distanceSq, double maxSideSq);
			/// @ingroup VizFunction
			/// @brief `IsDistinctCirclePoint` 조건의 만족 여부를 반환합니다.
			/// @param p1 `p1` 인자를 전달합니다.
			/// @param p2 `p2` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool IsDistinctCirclePoint(const RgPoint2f& p1, const RgPoint2f& p2);
			/// @ingroup VizFunction
			/// @brief `IsFirstPairDistinctAtCircleScale` 조건의 만족 여부를 반환합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @param pt3 `pt3` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool IsFirstPairDistinctAtCircleScale(const RgPoint2f& pt1, const RgPoint2f& pt2, const RgPoint2f& pt3);

			/// @ingroup VizFunction
			/// @brief `TryComputeCircumcircle` 작업을 수행합니다.
			/// @param pt1 `pt1` 인자를 전달합니다.
			/// @param pt2 `pt2` 인자를 전달합니다.
			/// @param pt3 `pt3` 인자를 전달합니다.
			/// @param circle `circle` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool TryComputeCircumcircle(
				const RgPoint2f& pt1,
				const RgPoint2f& pt2,
				const RgPoint2f& pt3,
				Sphere<float, 2>& circle);

			/// @ingroup VizFunction
			/// @brief `ComputeAdaptiveCircleSegments` 작업을 수행합니다.
			/// @param circle `circle` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int ComputeAdaptiveCircleSegments(const Sphere<float, 2>& circle, const RgMatrix3x3f& localToViewportTransform);
			/// @ingroup VizFunction
			/// @brief `ComputeAdaptiveArcSegments` 작업을 수행합니다.
			/// @param radius `radius` 인자를 전달합니다.
			/// @param sweepAngle `sweepAngle` 인자를 전달합니다.
			/// @param center `center` 인자를 전달합니다.
			/// @param localToViewportTransform `localToViewportTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			int ComputeAdaptiveArcSegments(float radius, float sweepAngle, const RgPoint2f& center, const RgMatrix3x3f& localToViewportTransform);

			/// @ingroup VizFunction
			/// @brief `NormalizeAnglePositive` 작업을 수행합니다.
			/// @param angle `angle` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float NormalizeAnglePositive(float angle);
			/// @ingroup VizFunction
			/// @brief `AngleOfPoint` 작업을 수행합니다.
			/// @param center `center` 인자를 전달합니다.
			/// @param point `point` 좌표 값을 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float AngleOfPoint(const RgPoint2f& center, const RgPoint2f& point);
			/// @ingroup VizFunction
			/// @brief `PointOnCircle` 작업을 수행합니다.
			/// @param center `center` 인자를 전달합니다.
			/// @param radius `radius` 인자를 전달합니다.
			/// @param angle `angle` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			RgPoint2f PointOnCircle(const RgPoint2f& center, float radius, float angle);

			/// @ingroup VizFunction
			/// @brief `TryComputeArcSweepThroughPoint` 작업을 수행합니다.
			/// @param center `center` 인자를 전달합니다.
			/// @param startPoint `startPoint` 좌표 값을 전달합니다.
			/// @param throughPoint `throughPoint` 좌표 값을 전달합니다.
			/// @param endPoint `endPoint` 좌표 값을 전달합니다.
			/// @param sweep `sweep` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool TryComputeArcSweepThroughPoint(
				const RgPoint2f& center,
				const RgPoint2f& startPoint,
				const RgPoint2f& throughPoint,
				const RgPoint2f& endPoint,
				CircleArcSweep& sweep);

			/// @ingroup VizFunction
			/// @brief `IsAngleOnSweep` 조건의 만족 여부를 반환합니다.
			/// @param angle `angle` 인자를 전달합니다.
			/// @param startAngle `startAngle` 인자를 전달합니다.
			/// @param sweepAngle `sweepAngle` 인자를 전달합니다.
			/// @param angleTolerance `angleTolerance` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool IsAngleOnSweep(float angle, float startAngle, float sweepAngle, float angleTolerance);
			/// @ingroup VizFunction
			/// @brief `DistanceToSegment` 작업을 수행합니다.
			/// @param pt `pt` 인자를 전달합니다.
			/// @param p1 `p1` 인자를 전달합니다.
			/// @param p2 `p2` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			float DistanceToSegment(const RgPoint2f& pt, const RgPoint2f& p1, const RgPoint2f& p2);
			/// @ingroup VizFunction
			/// @brief `SegmentIntersectsBox` 작업을 수행합니다.
			/// @param p1 `p1` 인자를 전달합니다.
			/// @param p2 `p2` 인자를 전달합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool SegmentIntersectsBox(const RgPoint2f& p1, const RgPoint2f& p2, const RgBox2f& box);
			/// @ingroup VizFunction
			/// @brief `BoxIntersectsCircleOutline` 작업을 수행합니다.
			/// @param box `box` 인자를 전달합니다.
			/// @param center `center` 인자를 전달합니다.
			/// @param radius `radius` 인자를 전달합니다.
			/// @return 조건을 만족하면 `true`, 그렇지 않으면 `false`를 반환합니다.
			bool BoxIntersectsCircleOutline(const RgBox2f& box, const RgPoint2f& center, float radius);
		}
	}
}
