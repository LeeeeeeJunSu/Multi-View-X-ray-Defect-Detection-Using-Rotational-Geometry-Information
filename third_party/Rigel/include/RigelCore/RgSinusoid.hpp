#pragma once
#include "RgMath.hpp"

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A sinusoid structure
	///         y(x) = A * sin(ω * x + φ) + C
	///			A: amplitude
	///         ω: angular frequency (rad/s), T = 2π / |ω|.
	///			φ: phase (radian)
	///			C: vertical offset
	struct Sinusoid
	{
		using Self = Sinusoid;	///< The self

		///-------------------------------------------------------------------------------------------------
		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Sinusoid() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		/// 
		/// @param	amplitude		The amplitude (A).
		/// @param	angular_freq	The angular frequency (ω, rad/s).
		/// @param	phase			The phase (φ, radian).
		/// @param	offset			The vertical offset (C).
		_DEV_HOST_DEVICE_ Sinusoid(double amplitude, double angular_freq, double phase, double offset)
			: A(amplitude), k(angular_freq), phi(phase), C(offset)
		{
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Sinusoid() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the period
		/// 
		/// @return	Period T = 2π / |ω|. Returns Infinity if |ω| <= Epsilon (constant signal).
		_DEV_HOST_DEVICE_ double period() const
		{
			return (std::abs(k) <= rg::Epsilon) ? rg::Infinity : (2.0 * rg::pi / std::abs(k));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Evaluates the signal at a given point x.
		/// 
		/// @param	x	The input value.
		/// 
		/// @return	y(x) = A * sin(k*x + φ) + C.
		_DEV_HOST_DEVICE_ double evaluate(double x) const
		{
			return A * std::sin(k * x + phi) + C;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	First derivative with respect to x.
		/// 
		/// @param	x	The input value.
		/// 
		/// @return	y'(x) = A * k * cos(k*x + φ).
		_DEV_HOST_DEVICE_ double derivative(double x) const
		{
			return A * k * std::cos(k * x + phi);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Second derivative with respect to x.
		/// 
		/// @param	x	The input value.
		/// 
		/// @return	y''(x) = -A * k^2 * sin(k*x + φ).
		_DEV_HOST_DEVICE_ double derivative2nd(double x) const
		{
			return -A * k * k * std::sin(k * x + phi);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Minimum/Maximum possible values of y(x).
		/// 
		/// @return	Minimum: C - |A|, Maximum: C + |A|.
		_DEV_HOST_DEVICE_ double minimum() const { return C - rg::abs(A); }
		_DEV_HOST_DEVICE_ double maximum() const { return C + rg::abs(A); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Shifts the function along the x-axis.
		/// 
		/// @param	dx	The amount to shift. φ ← φ + k * dx.
		_DEV_HOST_DEVICE_ void shift(double dx) { phi += k * dx; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Explicit phase shift by dφ (radian).
		/// 
		/// @param	dphi	Phase shift (radian).
		_DEV_HOST_DEVICE_ void phaseShift(double dphi) { phi += dphi; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Normalize phase into [-π, π).
		_DEV_HOST_DEVICE_ void normalizePhase()
		{
			double t = std::fmod(phi, 2.0 * rg::pi);
			if (t < -rg::pi) t += 2.0 * rg::pi;
			else if (t >= rg::pi) t -= 2.0 * rg::pi;
			phi = t;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Integral over the domain from a to b.
		/// 
		/// @param	a	Start of the interval.
		/// @param	b	End of the interval.
		/// 
		/// @return	∫[a,b] y(x) dx.
		_DEV_HOST_DEVICE_ double integral(double a, double b) const
		{
			if (rg::abs(k) <= rg::Epsilon)
				return C * (b - a);
			return (-A / k) * (std::cos(k * b + phi) - std::cos(k * a + phi)) + C * (b - a);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Average value over the interval [a, b].
		/// 
		/// @param	a	Start of the interval.
		/// @param	b	End of the interval.
		/// 
		/// @return	(1/(b-a)) * ∫[a,b] y(x) dx. If b==a, returns y(a).
		_DEV_HOST_DEVICE_ double average(double a, double b) const
		{
			const double len = (b - a);
			return (len == 0.0) ? evaluate(a) : (integral(a, b) / len);
		}

		///-------------------------------------------------------------------------------------------------
		/// @name	Arithmetic Operators
		/// @{
		/// @brief	Adds a scalar to the vertical offset.
		_DEV_HOST_DEVICE_ Self operator+(double val) const { return Self(A, k, phi, C + val); }
		/// @brief	Subtracts a scalar from the vertical offset.
		_DEV_HOST_DEVICE_ Self operator-(double val) const { return Self(A, k, phi, C - val); }
		/// @brief	Multiplies amplitude and offset by a scalar.
		_DEV_HOST_DEVICE_ Self operator*(double val) const { return Self(A * val, k, phi, C * val); }
		/// @brief	Divides amplitude and offset by a scalar.
		_DEV_HOST_DEVICE_ Self operator/(double val) const { return Self(A / val, k, phi, C / val); }

		/// @brief	Adds a scalar to the vertical offset in-place.
		_DEV_HOST_DEVICE_ void operator+=(double val) { C += val; }
		/// @brief	Subtracts a scalar from the vertical offset in-place.
		_DEV_HOST_DEVICE_ void operator-=(double val) { C -= val; }
		/// @brief	Multiplies amplitude and offset by a scalar in-place.
		_DEV_HOST_DEVICE_ void operator*=(double val) { A *= val; C *= val; }
		/// @brief	Divides amplitude and offset by a scalar in-place.
		_DEV_HOST_DEVICE_ void operator/=(double val) { A /= val; C /= val; }
		/// @}

#ifndef __SUPPORT_GPU__
		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			archive(rgMakeNvp2("A", A));
			archive(rgMakeNvp2("k", k));
			archive(rgMakeNvp2("phi", phi));
			archive(rgMakeNvp2("C", C));
		}
#endif

		// y(x) = A * sin(k * x + phi) + C
		double A = 0.;		///< The amplitude (A)
		double k = 0.;		///< The angular frequency (ω, rad/s)
		double phi = 0.;	///< The phase (φ, radian)
		double C = 0.;		///< The vertical offset (C)
	};


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Equality operator.
	_DEV_HOST_DEVICE_ bool operator==(const Sinusoid& lhs, const Sinusoid& rhs)
	{
		return lhs.A == rhs.A && lhs.k == rhs.k && lhs.phi == rhs.phi && lhs.C == rhs.C;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Inequality operator.
	_DEV_HOST_DEVICE_ bool operator!=(const Sinusoid& lhs, const Sinusoid& rhs)
	{
		return !(lhs == rhs);
	}

#ifndef __SUPPORT_GPU__
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Stream insertion operator.
	inline std::ostream& operator<<(std::ostream& os, const Sinusoid& s)
	{
		os << "y(x) = " << s.A << " * sin(" << s.k << " * x + " << s.phi << ") + " << s.C;
		return os;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Wide stream insertion operator.
	inline std::wostream& operator<<(std::wostream& os, const Sinusoid& s)
	{
		os << L"y(x) = " << s.A << L" * sin(" << s.k << L" * x + " << s.phi << L") + " << s.C;
		return os;
	}
#endif

}
