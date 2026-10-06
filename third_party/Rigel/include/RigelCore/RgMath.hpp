///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMath.hpp

#ifndef __RG_MATH_DEFINITION__
#define __RG_MATH_DEFINITION__


#pragma once


namespace rg
{
	namespace math {
		// 1. 코어 상수 변수 템플릿 정의 (C++14 이상)
		// 수치 해석 등의 정밀한 계산을 위해 충분한 길이의 double 리터럴을 사용합니다.
		template <typename T>
		constexpr T pi_v = static_cast<T>(3.1415926535897932384626433832795);

		template <typename T>
		constexpr T twopi_v = static_cast<T>(6.283185307179586476925286766559);

		template <typename T>
		constexpr T pi_over_2_v = static_cast<T>(1.5707963267948966192313216916398);

		template <typename T>
		constexpr T pi_over_4_v = static_cast<T>(0.7853981633974483096156608458198);

		template <typename T>
		constexpr T pi_over_180_v = static_cast<T>(0.0174532925199432957692369076848);

		template <typename T>
		constexpr T one_over_pi_v = static_cast<T>(0.3183098861837906715377675267450);

		template <typename T>
		constexpr T two_over_pi_v = static_cast<T>(0.6366197723675813430755350534900);

		template <typename T>
		constexpr T deg_per_rad_v = static_cast<T>(57.295779513082320876798154814105);

		template <typename T>
		constexpr T epsilon_v = static_cast<T>(1.192092896e-07f);

		template <typename T>
		constexpr T infinity_v = std::numeric_limits<T>::infinity();


		template <typename T>
		_DEV_HOST_DEVICE_ T toRadian(T degree) {return degree * pi_over_180_v<T>;}

		template <typename T>
		_DEV_HOST_DEVICE_ T toDegree(T radian) {return radian * deg_per_rad_v<T>;}

		template <typename T>
		_DEV_HOST_DEVICE_ T wrapTo360(const T val) {
			// std::floor를 사용하여 float/double 타입에 맞는 함수가 자동으로 호출되게 함
			return val - static_cast<T>(360.0) * std::floor(val / static_cast<T>(360.0));
		}

		template <typename T>
		_DEV_HOST_DEVICE_ T wrapTo180(const T val) {
			T d = wrapTo360(val);
			if (d > static_cast<T>(180.0))
				d -= static_cast<T>(360.0);
			return d;
		}

		template <typename T>
		_DEV_HOST_DEVICE_ T wrapTo2Pi(const T a) {
			T twopi = twopi_v<T>;
			return a - twopi * std::floor(a / twopi);
		}

		template <typename T>
		_DEV_HOST_DEVICE_ T wrapToPi(const T a) {
			T d = wrapTo2Pi(a);
			if (d > pi_v<T>)
				d -= twopi_v<T>;
			return d;
		}

		template <typename T>
		_DEV_HOST_DEVICE_ bool equals_angle_in_degree(T a, T b, T eps) {
			return (wrapTo360(a - b) <= eps);
		}

		template <typename T>
		_DEV_HOST_DEVICE_ bool equals_angle_in_radian(T a, T b, T eps) {
			return (wrapTo2Pi(a - b) <= eps);
		}


	}

	// 2. 기존 레거시 코드 호환성 유지 영역
	// CT 재구성 파이프라인 등에서 사용 중인 기존 코드들은 이 값을 그대로 참조하게 됩니다.
	static constexpr float pi = math::pi_v<float>;
	static constexpr float twopi = math::twopi_v<float>;
	static constexpr float pi_over_2 = math::pi_over_2_v<float>;
	static constexpr float pi_over_4 = math::pi_over_4_v<float>;
	static constexpr float pi_over_180 = math::pi_over_180_v<float>;
	static constexpr float one_over_pi = math::one_over_pi_v<float>;
	static constexpr float two_over_pi = math::two_over_pi_v<float>;
	static constexpr float deg_per_rad = math::deg_per_rad_v<float>;

	static constexpr float Epsilon = math::epsilon_v<float>;
	static constexpr float Infinity = math::infinity_v<float>;


	_DEV_HOST_DEVICE_ float toRadian(float degree) { return math::toRadian<float>(degree); }
	_DEV_HOST_DEVICE_ float toDegree(float radian) { return math::toDegree<float>(radian); }
	_DEV_HOST_DEVICE_ float wrapTo360(float val) { return math::wrapTo360<float>(val); }
	_DEV_HOST_DEVICE_ float wrapTo180(float val) { return math::wrapTo180<float>(val); }
	_DEV_HOST_DEVICE_ float wrapTo2Pi(float a) { return math::wrapTo2Pi<float>(a); }
	_DEV_HOST_DEVICE_ float wrapToPi(float a) { return math::wrapToPi<float>(a); }
	_DEV_HOST_DEVICE_ bool equals_angle_in_degree(float a, float b, float eps = 1.0f) {	return math::equals_angle_in_degree<float>(a, b, eps);	}
	_DEV_HOST_DEVICE_ bool equals_angle_in_radian(float a, float b, float eps = 0.01745329251994329577f) {		return math::equals_angle_in_radian<float>(a, b, eps);	}

	// ---------------------------------------------------------
// 신규 수치 해석 로직을 위한 정밀도 확장 (double 버전)
// ---------------------------------------------------------
	_DEV_HOST_DEVICE_ double toRadian(double degree) { return math::toRadian<double>(degree); }
	_DEV_HOST_DEVICE_ double toDegree(double radian) { return math::toDegree<double>(radian); }
	_DEV_HOST_DEVICE_ double wrapTo360(double val) { return math::wrapTo360<double>(val); }
	_DEV_HOST_DEVICE_ double wrapTo180(double val) { return math::wrapTo180<double>(val); }
	_DEV_HOST_DEVICE_ double wrapTo2Pi(double a) { return math::wrapTo2Pi<double>(a); }
	_DEV_HOST_DEVICE_ double wrapToPi(double a) { return math::wrapToPi<double>(a); }

	_DEV_HOST_DEVICE_ bool equals_angle_in_degree(double a, double b, double eps = 1.0) {
		return math::equals_angle_in_degree<double>(a, b, eps);
	}
	_DEV_HOST_DEVICE_ bool equals_angle_in_radian(double a, double b, double eps = math::pi_over_180_v<double>) {
		return math::equals_angle_in_radian<double>(a, b, eps);
	}


	// abs
	_DEV_HOST_DEVICE_ bool               abs(bool x);
	_DEV_HOST_DEVICE_ unsigned char      abs(unsigned char x);
	_DEV_HOST_DEVICE_ unsigned char      abs(signed char x);
	_DEV_HOST_DEVICE_ unsigned char      abs(char x);
	_DEV_HOST_DEVICE_ unsigned short     abs(short x);
	_DEV_HOST_DEVICE_ unsigned short     abs(unsigned short x);
	_DEV_HOST_DEVICE_ unsigned int       abs(int x);
	_DEV_HOST_DEVICE_ unsigned int       abs(unsigned int x);
	_DEV_HOST_DEVICE_ unsigned long      abs(long x);
	_DEV_HOST_DEVICE_ unsigned long      abs(unsigned long x);
	//long long - target type will have width of at least 64 bits. (since C++11)
	_DEV_HOST_DEVICE_ unsigned long long abs(long long x);
	_DEV_HOST_DEVICE_ unsigned long long abs(unsigned long long x);
	_DEV_HOST_DEVICE_ float              abs(float x);
	_DEV_HOST_DEVICE_ double             abs(double x);
	_DEV_HOST_DEVICE_ long double        abs(long double x);


	template <typename T>
	_DEV_HOST_DEVICE_  int sgn(const T& x)		{ return (x != T()) ? ((x > 0) ? 1 : -1) : 0; }

	template <typename T>
	_DEV_HOST_DEVICE_ T sqr(const T& val);

	template <typename T>
	_DEV_HOST_DEVICE_ T cube(const T& val);

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_sin(T angle);

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_cos(T angle);

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_tan(T angle);

	template <typename T>
	_DEV_HOST_DEVICE_ T clamp(const T& value, const T& low_end, const T& high_end);


	template <typename T>
	_DEV_HOST_DEVICE_  bool is_equal(const T& val1, const T& val2, const T& epsilon);

	template <typename T>
	_DEV_HOST_DEVICE_  bool is_equal(const T& val1, const T& val2);

	template <typename T>
	_DEV_HOST_DEVICE_ bool not_equal(const T& val1, const T& val2, const T& epsilon);

	template <typename T>
	_DEV_HOST_DEVICE_ bool not_equal(const T& val1, const T& val2);

	template <typename T>
	_DEV_HOST_DEVICE_ bool less_than_or_equal(const T& val1, const T& val2, const T& epsilon);

	template <typename T>
	_DEV_HOST_DEVICE_ bool less_than_or_equal(const T& val1, const T& val2);

	template <typename T>
	_DEV_HOST_DEVICE_ bool greater_than_or_equal(const T& val1, const T& val2, const T& epsilon);

	template <typename T>
	_DEV_HOST_DEVICE_ bool greater_than_or_equal(const T& val1, const T& val2);

	template <typename T>
	_DEV_HOST_DEVICE_ T infinity()	{	return std::numeric_limits<T>::infinity();	}
}







namespace rg
{
	_DEV_HOST_DEVICE_ int nextPow2(int n) {
		if (n <= 1) return n;
		double d = n - 1;
		return ((((int*)&d)[1] >> 20) - 1022);
	}

	// abs
	_DEV_HOST_DEVICE_ bool               abs(bool x) { return x; }
	_DEV_HOST_DEVICE_ unsigned char      abs(unsigned char x) { return x; }
	_DEV_HOST_DEVICE_ unsigned char      abs(signed char x) { return x < 0 ? static_cast<unsigned char>(-x) : x; }
	_DEV_HOST_DEVICE_ unsigned char      abs(char x) { return static_cast<unsigned char>(x); }
	_DEV_HOST_DEVICE_ unsigned short     abs(short x) { return x < 0 ? static_cast<unsigned short>(-x) : x; }
	_DEV_HOST_DEVICE_ unsigned short     abs(unsigned short x) { return x; }
	_DEV_HOST_DEVICE_ unsigned int       abs(int x) { return x < 0 ? -x : x; }
	_DEV_HOST_DEVICE_ unsigned int       abs(unsigned int x) { return x; }
	_DEV_HOST_DEVICE_ unsigned long      abs(long x) { return x < 0L ? -x : x; }
	_DEV_HOST_DEVICE_ unsigned long      abs(unsigned long x) { return x; }
	//long long - target type will have width of at least 64 bits. (since C++11)
	_DEV_HOST_DEVICE_ unsigned long long abs(long long x) { return x < 0LL ? -x : x; }
	_DEV_HOST_DEVICE_ unsigned long long abs(unsigned long long x) { return x; }
	_DEV_HOST_DEVICE_ float              abs(float x) { return x < 0.0f ? -x : x; }
	_DEV_HOST_DEVICE_ double             abs(double x) { return x < 0.0 ? -x : x; }
	_DEV_HOST_DEVICE_ long double        abs(long double x) { return x < 0.0 ? -x : x; }

	template <typename T>
	_DEV_HOST_DEVICE_ T sqr(const T& val)	{		return val * val;	}

	template <typename T>
	_DEV_HOST_DEVICE_ T cube(const T& val){		return val * val * val;	}

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_sin(T angle)
	{
		T final_sign = T(1.0);

		if ((angle <= T(180.0)) && (angle >     90.0)) { angle = T(180.0) - angle;    final_sign = T(1.0); }
		else if ((angle <= T(270.0)) && (angle > T(180.0))) { angle = angle - T(180.0); final_sign = T(-1.0); }
		else if ((angle <= T(360.0)) && (angle > T(270.0))) { angle = T(360.0) - angle;    final_sign = T(-1.0); }

		angle *= T(rg::pi / 180.0);
		T asqr = angle * angle;
		T result = T(-2.39e-08);
		result *= asqr;
		result += T(2.7526e-06);
		result *= asqr;
		result -= T(1.98409e-04);
		result *= asqr;
		result += T(8.3333315e-03);
		result *= asqr;
		result -= T(1.666666664e-01);
		result *= asqr;
		result += T(1.0);
		result *= angle;

		return result * final_sign;
	}

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_cos(T angle)
	{
		T final_sign = T(1.0);

		if ((angle <= T(180.0)) && (angle >     90.0)) { angle = T(180.0) - angle;    final_sign = T(-1.0); }
		else if ((angle <= T(270.0)) && (angle > T(180.0))) { angle = angle - T(180.0); final_sign = T(-1.0); }
		else if ((angle <= T(360.0)) && (angle > T(270.0))) { angle = T(360.0) - angle;    final_sign = T(1.0); }

		angle *= T(rg::pi / 180.0);
		T asqr = angle * angle;
		T result = T(-2.605e-07);
		result *= asqr;
		result += T(2.47609e-05);
		result *= asqr;
		result -= T(1.3888397e-03);
		result *= asqr;
		result += T(4.16666418e-02);
		result *= asqr;
		result -= T(4.999999963e-01);
		result *= asqr;
		result += T(1.0);

		return result * final_sign;
	}

	template <typename T>
	_DEV_HOST_DEVICE_ T approx_tan(T angle)
	{
		T final_sign = T(1.0);

		if ((angle <= T(180.0)) && (angle >     90.0)) { angle = T(180.0) - angle;    final_sign = T(-1.0); }
		else if ((angle <= T(270.0)) && (angle > T(180.0))) { angle = angle - T(180.0); final_sign = T(1.0); }
		else if ((angle <= T(360.0)) && (angle > T(270.0))) { angle = T(360.0) - angle;    final_sign = T(-1.0); }

		angle *= T(pi / 180.0);
		T asqr = angle * angle;
		T result = T(9.5168091e-03);
		result *= asqr;
		result += T(2.900525e-03);
		result *= asqr;
		result += T(2.45650893e-02);
		result *= asqr;
		result += T(5.33740603e-02);
		result *= asqr;
		result += T(1.333923995e-01);
		result *= asqr;
		result += T(3.333314036e-01);
		result *= asqr;
		result += T(1.0);
		result *= angle;

		return result * final_sign;
	}

	template <typename T>
	_DEV_HOST_DEVICE_ T clamp(const T& value, const T& low_end, const T& high_end)
	{
		if (value < low_end) return low_end;
		if (value > high_end) return high_end;
		return value;
	}


	template <typename T>
	_DEV_HOST_DEVICE_  bool is_equal(const T& val1, const T& val2, const T& epsilon)
	{
		T diff = val1 - val2;
#ifndef __SUPPORT_GPU__
		assert(((-epsilon <= diff) && (diff <= epsilon)) == (abs(diff) <= epsilon));
#endif
		return ((-epsilon <= diff) && (diff <= epsilon));
	}


	template <typename T>
	_DEV_HOST_DEVICE_  bool is_equal(const T& val1, const T& val2)
	{
		return is_equal(val1, val2, T(Epsilon));
	}


	template <typename T>
	_DEV_HOST_DEVICE_  bool not_equal(const T& val1, const T& val2, const T& epsilon)
	{
		T diff = val1 - val2;
#ifndef __SUPPORT_GPU__
		assert(((-epsilon > diff) || (diff > epsilon)) == (abs(val1 - val2) > epsilon));
#endif
		return ((-epsilon > diff) || (diff > epsilon));
	}

	template <typename T>
	_DEV_HOST_DEVICE_  bool not_equal(const T& val1, const T& val2)
	{
		return not_equal(val1, val2, T(Epsilon));
	}

	template <typename T>
	_DEV_HOST_DEVICE_ bool less_than_or_equal(const T& val1, const T& val2, const T& epsilon)
	{
		return (val1 < val2) || is_equal(val1, val2, epsilon);
	}

	template <typename T>
	_DEV_HOST_DEVICE_ bool less_than_or_equal(const T& val1, const T& val2)
	{
		return (val1 < val2) || is_equal(val1, val2, T(Epsilon));
	}

	template <typename T>
	_DEV_HOST_DEVICE_ bool greater_than_or_equal(const T& val1, const T& val2, const T& epsilon)
	{
		return (val1 > val2) || is_equal(val1, val2, epsilon);
	}

	template <typename T>
	_DEV_HOST_DEVICE_ bool greater_than_or_equal(const T& val1, const T& val2)
	{
		return (val1 > val2) || is_equal(val1, val2, T(Epsilon));
	}


	_DEV_HOST_DEVICE_ bool almost_equals(float v1, float v2, float tolerance = 1e-5f){return (fabs(v1 - v2) <= tolerance);	}

	_DEV_HOST_DEVICE_ bool almost_equals(double v1, double v2, double tolerance = 1e-7) { return (abs(v1 - v2) <= tolerance); }
}

#endif





