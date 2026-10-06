#pragma once




namespace rg
{/**
 * @ingroup RadEnum
 * @enum RayCastParameterType
 * @brief X-ray 투영 기하학을 정의하거나 제어하기 위한 파라미터 열거형
 *
 * 이 열거형은 X-ray 시스템의 투영 관계(Projection Geometry)를 구성하거나 제어하기 위한
 * 다양한 파라미터들을 정의합니다. 각 항목은 소스, 디텍터, 회전축 사이의 거리, 위치 오프셋, 회전 등
 * 물리적 기하학 요소를 나타냅니다.
 *
 * 이 파라미터들은 다양한 연산(예: 시뮬레이션, 정렬 평가, 투영 생성 등)에서 사용될 수 있으며,
 * 그 중 하나로 동적 온라인 보정(Dynamic Online Calibration)에서도 **최적화 대상 파라미터**로
 * 동일하게 활용됩니다.
 *
 * 이 열거형은 예를 들어 다음과 같은 함수들과 함께 사용됩니다:
 * - `setOptimizationFlag(RayCastParameterType, bool)`
 * - `setOptimizationRange(RayCastParameterType, double)`
 *
 * @note 각 파라미터는 거리(mm) 또는 회전 각도(degree) 단위를 가지며, 용도에 따라 해석이 달라질 수 있습니다.
 */
    enum class RayCastParameterType
    {
        ProjOffsetX,     /**< 검출기의 수평 위치 오프셋 (u 방향), 단위: mm */
        ProjOffsetY,     /**< 검출기의 수직 위치 오프셋 (v 방향), 단위: mm */
        SID,             /**< 소스-이소센터 거리 (Source-to-Isocenter Distance), 단위: mm */
        InplaneRot,      /**< 검출기의 인플레인 회전 (수평축 기준, a-tilt), 단위: degree */
        OutOfPlaneRot,   /**< 검출기의 아웃오브플레인 회전 (수직축 기준, c-tilt), 단위: degree */
        GantryAngle,     /**< Gantry의 회전각 (보통 람다 λ), 단위: degree */
        SourceOffsetX,   /**< 소스의 수평 위치 오프셋 (x축 기준), 단위: mm */
        SourceOffsetY,   /**< 소스의 수직 위치 오프셋 (y축 기준), 단위: mm */
        SDD,             /**< 소스-디텍터 거리 (Source-to-Detector Distance), 단위: mm */
        ParameterCount   /**< 파라미터 개수 (내부용, 루프 또는 배열 크기 등 계산용) */
    };
}