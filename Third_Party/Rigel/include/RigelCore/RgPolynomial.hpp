///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgPolynomial.hpp

#pragma once



namespace rg
{
	template <typename RealType>
	struct PolynomialFunction
	{
		PolynomialFunction() {
			Coefficients.resize(2);
			Coefficients[0] = 0.0f;
			Coefficients[1] = 1.0f;
		}

		PolynomialFunction(uint degree){
			Coefficients.resize(degree + 1);
			std::fill(Coefficients.begin(), Coefficients.end(), 0.0f);
		}

		PolynomialFunction(uint degree, RealType* coefficient) {
			Coefficients.resize(degree + 1);
			for (uint i = 0; i < degree + 1; i++)
				Coefficients[i] = coefficient[i];
		}

		PolynomialFunction(const std::vector<RealType>& coeff) {
			Coefficients.resize(coeff.size());
			std::copy(coeff.begin(), coeff.end(), Coefficients.begin());
		}


		PolynomialFunction(const PolynomialFunction& rhs) {
			Coefficients.resize(rhs.Coefficients.size());
			std::copy(rhs.Coefficients.begin(), rhs.Coefficients.end(), Coefficients.begin());
		}

		inline PolynomialFunction& operator=(const PolynomialFunction& rhs) {
			if (this == &rhs)
				return *this;
			if(degree() != rhs.degree())
				Coefficients.resize(rhs.Coefficients.size());
			std::copy(rhs.Coefficients.begin(), rhs.Coefficients.end(), Coefficients.begin());
			return *this;
		}

		inline RealType& operator[](int idx) {	return Coefficients[idx];	}

		inline const RealType& operator[](int idx) const { return Coefficients[idx]; }

		inline RealType evaluate(RealType x) const  {
			RealType y = Coefficients[0];
			RealType _x = x;
			for (uint i = 1; i < Coefficients.size(); i++){
				y += Coefficients[i] * _x;
				_x *= x;
			}
			return y;
		}
		inline uint order() const { return (uint)Coefficients.size() - 1; }
		inline uint degree() const { return (uint)Coefficients.size() - 1; }

		std::vector<RealType> Coefficients;
	};


	template <typename RealType>
	inline bool operator==(const PolynomialFunction<RealType>& lhs, const PolynomialFunction<RealType>& rhs)
	{
		if (lhs.degree() != rhs.degree())
			return false;
		for (uint i = 0; i < lhs.Coefficients.size(); i++)
			if (lhs.Coefficients[i] != rhs.Coefficients[i])
				return false;
		return true;
	}

	template <typename RealType>
	inline bool operator!=(const PolynomialFunction<RealType>& lhs, const PolynomialFunction<RealType>& rhs)
	{return !(lhs == rhs);}


	template <typename RealType>
	inline std::ostream & operator<<(std::ostream & os, const PolynomialFunction<RealType> & p)
	{
		os << p[p.degree()] << "*x^" << p.degree();
		for (int i = p.degree() - 1; i >= 1; i--)
			os << " + " << p[i] << "*x^" << i;
		os << " + " << p[0];
		return os;
	}

	template <typename RealType>
	inline std::wostream & operator<<(std::wostream & os, const PolynomialFunction<RealType> & p)
	{
		os << p[p.degree()] << "*x^" << p.degree();
		for (int i = p.degree() - 1; i >= 1; i--)
			os << " + " << p[i] << "*x^" << i;
		os << " + " << p[0];
		return os;
	}



#ifndef __SUPPORT_GPU__
	template <typename T>
	RIGELCORE_API PolynomialFunction<T> polyder(const PolynomialFunction<T>& p);
#endif
}



