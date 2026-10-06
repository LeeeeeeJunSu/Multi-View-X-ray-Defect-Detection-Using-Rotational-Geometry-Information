#pragma once
#include <cmath>
#include "RigelCore/RgPoint.hpp"
#include "RigelCore/RgSize.hpp"
#include "RigelCore/RgVector.hpp"
#include "RigelCore/RgRotatedBox.hpp"




namespace rg
{
    /**
     * @ingroup CoreClass
    * @brief RotatedBox로부터 파생된 2차원 타원 클래스
    * 회전된 박스의 기하학적 정보를 공유하며, 타원 전용 계산 로직을 제공합니다.
    */
    struct Ellipse2D : public RotatedBox
    {
        using Base = RotatedBox;

        /// @brief 기본 생성자
        _DEV_HOST_DEVICE_ Ellipse2D() : Base() {}

        /// @brief Center, Size, Angle을 이용한 생성자
        _DEV_HOST_DEVICE_ Ellipse2D(const PointType& center, const SizeType& size, float angleInDegree)
            : Base(center, size, angleInDegree) {
        }

        /// @brief 기존 RotatedBox로부터 복사 생성
        _DEV_HOST_DEVICE_ Ellipse2D(const RotatedBox& box) : Base(box) {}

        /**
         * @brief 대수적 타원 계수(Ax^2 + Bxy + Cy^2 + Dx + Ey + F = 0)로부터 Ellipse2D 생성
         */
        static Ellipse2D fromAlgebraic(float A, float B, float C, float D, float E, float F)
        {
            float num = B * B - 4 * A * C;
            float cx = (2 * C * D - B * E) / num;
            float cy = (2 * A * E - B * D) / num;

            float term = std::sqrt((A - C) * (A - C) + B * B);
            float a = std::sqrt(std::abs(2 * (A * cx * cx + C * cy * cy + B * cx * cy - F) / (A + C + term)));
            float b = std::sqrt(std::abs(2 * (A * cx * cx + C * cy * cy + B * cx * cy - F) / (A + C - term)));
            float angle = 0.5f * std::atan2(B, A - C);

            return Ellipse2D(PointType{ cx, cy }, SizeType{ a * 2.0f, b * 2.0f }, rg::toDegree(angle));
        }

        /**
         * @brief 타원의 장축 반경 (Semi-major axis, a)
         */
        _DEV_HOST_DEVICE_ float a() const { return (m_size[0] > m_size[1] ? m_size[0] : m_size[1]) * 0.5f; }

        /**
         * @brief 타원의 단축 반경 (Semi-minor axis, b)
         */
        _DEV_HOST_DEVICE_ float b() const { return (m_size[0] < m_size[1] ? m_size[0] : m_size[1]) * 0.5f; }

        /**
         * @brief 장축의 단위 벡터를 반환합니다.
         */
        _DEV_HOST_DEVICE_ VectorType getMajorAxisVector() const
        {
            float rad = rg::toRadian(m_angle);
            // m_size[0]이 장축인지 확인 후 벡터 방향 결정
            return (m_size[0] >= m_size[1]) ? VectorType{ std::cos(rad), std::sin(rad) }
            : VectorType{ -std::sin(rad), std::cos(rad) };
        }

        /**
         * @brief 단축의 단위 벡터를 반환합니다.
         */
        _DEV_HOST_DEVICE_ VectorType getMinorAxisVector() const
        {
            float rad = rg::toRadian(m_angle);
            // m_size[0]이 장축이면 m_size[1] 방향이 단축
            return (m_size[0] >= m_size[1]) ? VectorType{ -std::sin(rad), std::cos(rad) }
                : VectorType{std::cos(rad), std::sin(rad) };
        }

        /**
         * @brief 장축상의 두 경계점을 얻습니다.
         * @param out 결과점을 담을 배열 (크기 2)
         */
        _DEV_HOST_DEVICE_ void getMajorAxisEndpoints(PointType out[2]) const
        {
            VectorType vec = getMajorAxisVector();
            float len = a();
            out[0] = m_center + vec * len;
            out[1] = m_center - vec * len;
        }

        /**
         * @brief 단축상의 두 경계점을 얻습니다.
         * @param out 결과점을 담을 배열 (크기 2)
         */
        _DEV_HOST_DEVICE_ void getMinorAxisEndpoints(PointType out[2]) const
        {
            VectorType vec = getMinorAxisVector();
            float len = b();
            out[0] = m_center + vec * len;
            out[1] = m_center - vec * len;
        }

        /**
         * @brief 타원의 면적 (A = pi * a * b)
         */
        _DEV_HOST_DEVICE_ float getArea() const
        {
            return 3.1415926535f * m_size[0] * m_size[1] * 0.25f;
        }

        /**
         * @brief 타원의 이심률 (e = sqrt(a^2 - b^2) / a)
         */
        _DEV_HOST_DEVICE_ float getEccentricity() const
        {
            float ra = a();
            float rb = b();
            if (ra < 1e-6f) return 0.0f;
            return std::sqrt(std::abs(ra * ra - rb * rb)) / ra;
        }

        /**
         * @brief 타원 경계상의 한 점을 반환합니다.
         * @param angleInRadian 타원 중심 기준 각도 (Radian)
         */
        _DEV_HOST_DEVICE_ PointType getPointAt(float angleInRadian) const
        {
            float cosA = std::cos(rg::toRadian(m_angle));
            float sinA = std::sin(rg::toRadian(m_angle));
            float rx = m_size[0] * 0.5f;
            float ry = m_size[1] * 0.5f;

            float x_local = rx * std::cos(angleInRadian);
            float y_local = ry * std::sin(angleInRadian);

            return PointType{ m_center[0] + x_local * cosA - y_local * sinA,
                m_center[1] + x_local * sinA + y_local * cosA };
        }

        /**
         * @brief 점이 타원 내부에 있는지 확인 (Box의 contains와는 다름)
         */
        _DEV_HOST_DEVICE_ bool containsEllipse(const PointType& pt) const
        {
            float radAngle = rg::toRadian(m_angle);
            float cosA = std::cos(radAngle);
            float sinA = std::sin(radAngle);

            float dx = pt[0] - m_center[0];
            float dy = pt[1] - m_center[1];

            // 회전 변환 (Box 로컬 좌표계)
            float tx = dx * cosA + dy * sinA;
            float ty = -dx * sinA + dy * cosA;

            float rx = m_size[0] * 0.5f;
            float ry = m_size[1] * 0.5f;

            if (rx < 1e-6f || ry < 1e-6f) return false;
            return (tx * tx) / (rx * rx) + (ty * ty) / (ry * ry) <= 1.0f;
        }
        /**
         * @brief 점이 타원 내부에 있는지 확인합니다.
         */
        _DEV_HOST_DEVICE_ bool contains(const PointType& pt) const
        {
            return containsEllipse(pt);
        }
    };



    /**
     * @ingroup CoreFunction
     * @brief Clackdoyle(2011) 논문에 따른 이론적 장축 각도를 반환합니다. (Degree)
     * 장축은 항상 원점 O(Principal Point)를 향해야 합니다.
     */
    _DEV_HOST_DEVICE_ float getClackdoyleTheoreticalAngle(const Point<float, 2>& center, const Point<float, 2>& principalPt)
    {
        Vector<float, 2> dir = principalPt - center;
        return rg::toDegree(std::atan2(dir[1], dir[0]));
    }

    /**
     * @ingroup CoreFunction
     * @brief 현재 타원의 방향이 X-ray 기하학적으로 유효한지 검증합니다. (논문 제약 조건)
     */
    _DEV_HOST_DEVICE_ bool isEllipseDirectionValid(const Ellipse2D& ellipse, const Point<float, 2>& principalPt, float toleranceDegree = 10.0f)
    {
        float theoretical = getClackdoyleTheoreticalAngle(ellipse.m_center, principalPt);
        float diff = std::abs(ellipse.m_angle - theoretical);
        while (diff > 90.0f) diff = std::abs(diff - 180.0f);
        return diff <= toleranceDegree;
    }

    /**
     * @ingroup CoreFunction
     * @brief Clackdoyle(2011) 논문 기반 기하학적 보정 (C -> M)
     * @param ellipse       검출된 타원 객체
     * @param f             초점 거리 (Focal Length, mm)
     * @param principalPt   디텍터 원점 O (Principal Point)
     * @return Point<float, 2> 보정된 실제 중심 좌표 M
     */
    _DEV_HOST_DEVICE_ Point<float, 2> getClackdoyleCompensatedCenter(const Ellipse2D& ellipse, float f, const Point<float, 2>& principalPt)
    {
        float area = ellipse.getArea();
        float ecc = ellipse.getEccentricity();

        // epsilon_C = (e * A) / (pi * f)
        float epsilon_C = (ecc * area) / (3.1415926535f * f);

        Vector<float, 2> dir = principalPt - ellipse.m_center;
        float distToOrigin = dir.norm();

        if (distToOrigin < 1e-6f) return ellipse.m_center;

        dir /= distToOrigin;
        return ellipse.m_center + (dir * epsilon_C);
    }
}