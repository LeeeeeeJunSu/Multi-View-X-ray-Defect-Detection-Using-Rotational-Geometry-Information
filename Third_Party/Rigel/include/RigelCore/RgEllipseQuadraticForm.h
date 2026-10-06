#pragma once
#include "RigelCore/RgRotatedBox.hpp"
#include "RigelCore/RgLineSegment.hpp"
#include "RigelCore/RgLineEquation.hpp"

namespace rg
{
	template <typename T>
	class EllipseQuadraticFormT
	{
	public:
		using Self = EllipseQuadraticFormT<T>;
		using ValueType = T;
		using PointType = rg::Point<T, 2>;
		using LineSegmentType = rg::LineSegment<T, 2>;
		using LineEquationType = rg::LineEquation<T, 2>;

	public:
		EllipseQuadraticFormT();
		EllipseQuadraticFormT(const Self& rhs);
		EllipseQuadraticFormT(T a, T b, T c, T u0, T v0);
		EllipseQuadraticFormT(const rg::RotatedBox& ellipse);
		EllipseQuadraticFormT(const std::vector<PointType>& points, const rg::RotatedBox& ellipse);
		~EllipseQuadraticFormT() = default;

		Self& operator=(const Self& rhs);

	public:
		rg::RotatedBox toEllipse() const;
		void getAxisLines(LineSegmentType& majorLine, LineSegmentType& minorLine) const;
		void getAxisLineEquations(LineEquationType& majorLine, LineEquationType& minorLine) const;

	public:
		T m_a = 0;
		T m_b = 0;
		T m_c = 0;
		T m_u0 = 0;
		T m_v0 = 0;
	};

	using EllipseQuadraticForm = EllipseQuadraticFormT<float>;
	using EllipseQuadraticFormd = EllipseQuadraticFormT<double>;
}

inline rg::EllipseQuadraticForm rgEllipseQuadraticForm(float a, float b, float c, float u0, float v0)
{
	return rg::EllipseQuadraticForm(a, b, c, u0, v0);
}

inline rg::EllipseQuadraticFormd rgEllipseQuadraticForm(double a, double b, double c, double u0, double v0)
{
	return rg::EllipseQuadraticFormd(a, b, c, u0, v0);
}

inline rg::EllipseQuadraticForm rgEllipseQuadraticForm(const rg::RotatedBox& box)
{
	return rg::EllipseQuadraticForm(box);
}

inline rg::EllipseQuadraticForm rgEllipseQuadraticForm(const std::vector<RgPoint2f>& points, const rg::RotatedBox& box)
{
	return rg::EllipseQuadraticForm(points, box);
}

inline rg::EllipseQuadraticFormd rgEllipseQuadraticForm(const std::vector<RgPoint2d>& points, const rg::RotatedBox& box)
{
	return rg::EllipseQuadraticFormd(points, box);
}
