#ifndef __RG_COMPLEX_TYPE__
#define __RG_COMPLEX_TYPE__


struct __half;

namespace half_float
{
	class half;
}

namespace rg
{
	template <typename T>
	struct complex_compute_type
	{
		static constexpr bool is_supported = false;
		using type = T;
	};

	template <>
	struct complex_compute_type<float>
	{
		static constexpr bool is_supported = true;
		using type = float;
	};

	template <>
	struct complex_compute_type<double>
	{
		static constexpr bool is_supported = true;
		using type = double;
	};

	template <>
	struct complex_compute_type<half_float::half>
	{
		static constexpr bool is_supported = true;
		using type = float;
	};

	template <>
	struct complex_compute_type<__half>
	{
		static constexpr bool is_supported = true;
		using type = float;
	};

	template <typename T>
	using complex_compute_t = typename complex_compute_type<T>::type;

	namespace detail
	{
		_DEV_HOST_DEVICE_ float complex_hypot(float real, float imag)
		{
			return ::hypotf(real, imag);
		}

		_DEV_HOST_DEVICE_ double complex_hypot(double real, double imag)
		{
			return ::hypot(real, imag);
		}
	}

	/// @ingroup CoreClass
	/// @brief	Class to represent complex number.
	template <typename T>
	struct complex
	{
		static_assert(complex_compute_type<T>::is_supported,
			"rg::complex<T> supports only float, double, RgHalf, and CUDA __half.");

		using Self = complex<T>;

		T  real;	///< The real
		T  imag;	///< The imag


		/// @brief	Default constructor
		_DEV_HOST_DEVICE_	complex() { real = imag = T(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	r	A T to process.
		/// @param	i	Zero-based index of the.

		_DEV_HOST_DEVICE_	complex(T r, T i) : real(r), imag(i) {  }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	rhs	The right hand side.

		_DEV_HOST_DEVICE_	complex(const Self& rhs) : real(rhs.real), imag(rhs.imag) {  }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Explicitly constructs from a complex object with a different component type.
		///
		/// @param	rhs	The complex value to convert.

		template <typename U>
		_DEV_HOST_DEVICE_ explicit complex(const complex<U>& rhs)
			: real(static_cast<T>(rhs.real)), imag(static_cast<T>(rhs.imag)) {  }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_	complex& operator=(const Self& rhs)
		{
			real = rhs.real;
			imag = rhs.imag;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructs from real and imaginary components of independently convertible types.
		///
		/// @param	r	real part of complex number
		/// @param	i	imaginary part of complex number
		template <typename R, typename I>
		_DEV_HOST_DEVICE_	complex(R r, I i)
			: real(static_cast<T>(r)), imag(static_cast<T>(i)) {  }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	_right	The right.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_	complex& operator=(const T& _right)
		{
			real = _right;
			imag = 0;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Division assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	complex& operator/=(T rhs)
		{
			real /= rhs;
			imag /= rhs;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator+=(const T& rhs)
		{
			real += rhs;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator+=(const Self& rhs)
		{
			real += rhs.real;
			imag += rhs.imag;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator-=(const T& rhs)
		{
			real -= rhs;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator-=(const Self& rhs)
		{
			real -= rhs.real;
			imag -= rhs.imag;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator*=(const T& rhs)
		{
			real *= rhs;
			imag *= rhs;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self& operator*=(const Self& rhs)
		{
			T tmp = real * rhs.real - imag* rhs.imag;
			imag = real * rhs.imag + imag*rhs.real;
			real = tmp;
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator+(const T& rhs) const		{	return Self(real + rhs, imag);		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator+(const Self& rhs) const		{ return Self(real + rhs.real, imag + rhs.imag); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator-(const T& rhs) const		{	return Self(real - rhs, imag);		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator-(const Self& rhs) const		{	return Self(real - rhs.real, imag - rhs.imag);		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator*(const T& val) const		{	return Self(real * val, imag * val);	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_	Self operator*(const Self& rhs) const		{	return Self(	real * rhs.real - imag * rhs.imag,	real * rhs.imag + imag * rhs.real);	}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Division operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator/(const Self& rhs) const
		{
			using ComputeT = complex_compute_t<T>;

			const ComputeT lhsReal = static_cast<ComputeT>(real);
			const ComputeT lhsImag = static_cast<ComputeT>(imag);
			const ComputeT rhsReal = static_cast<ComputeT>(rhs.real);
			const ComputeT rhsImag = static_cast<ComputeT>(rhs.imag);

			const ComputeT denom =
				rhsReal * rhsReal +
				rhsImag * rhsImag;

#if defined(_MSC_VER) && !defined(__CUDA_ARCH__)
			if (denom == ComputeT())
			{
				const ComputeT nan = std::numeric_limits<ComputeT>::quiet_NaN();
				return Self(static_cast<T>(nan), static_cast<T>(nan));
			}
#endif

			return Self(
				static_cast<T>((lhsReal * rhsReal + lhsImag * rhsImag) / denom),
				static_cast<T>((lhsImag * rhsReal - lhsReal * rhsImag) / denom));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_	bool operator==(const Self& rhs) const		{	return real == rhs.real && imag == rhs.imag;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	rhs	The right hand side.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_	bool operator!=(const Self& rhs) const		{	return real != rhs.real || imag != rhs.imag;	}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the magnitude
		///
		/// @return	A T.

		_DEV_HOST_DEVICE_ T magnitude() const
		{
			using ComputeT = complex_compute_t<T>;
			const ComputeT realValue = static_cast<ComputeT>(real);
			const ComputeT imagValue = static_cast<ComputeT>(imag);
			return static_cast<T>(detail::complex_hypot(realValue, imagValue));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the conjugate
		///
		/// @return	A complex.

		_DEV_HOST_DEVICE_	Self conjugate() const	{	return Self(real, -imag);		}
	};

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equals
	///
	/// @param	v1		 	The first complex.
	/// @param	v2		 	The second complex.
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.

	_DEV_HOST_DEVICE_ bool almost_equals(const complex<float>& v1, const complex<float>& v2, float tolerance = 1e-5f)
	{
		return tolerance >= 0.0f &&
			fabs(v1.real - v2.real) <= tolerance &&
			fabs(v1.imag - v2.imag) <= tolerance;
	}


#ifndef __SUPPORT_GPU__

	namespace detail
	{
		template <typename CharT, typename Traits, typename T>
		std::basic_ostream<CharT, Traits>& write_complex(
			std::basic_ostream<CharT, Traits>& os,
			const complex<T>& value)
		{
			using ComputeT = complex_compute_t<T>;
			const ComputeT realValue = static_cast<ComputeT>(value.real);
			const ComputeT imagValue = static_cast<ComputeT>(value.imag);
			const bool negativeImag = std::signbit(imagValue);

			os << realValue
				<< static_cast<CharT>(negativeImag ? '-' : '+')
				<< (negativeImag ? -imagValue : imagValue)
				<< static_cast<CharT>('i');
			return os;
		}
	}

	///-------------------------------------------------------------------------------------------------
	///   @ingroup CoreFunction
	/// @brief	Convert this object into a string representation
	///
	/// @param	v	A RgComplex to process.
	///
	/// @return	A String that represents this object.

	template <typename T>
	rg::String toString(const rg::complex<T> & c)
	{
		std::wstringstream os;
		detail::write_complex(os, c);
		return os.str();
	}

	template <typename T>
	std::ostream & operator<<(std::ostream & os, const rg::complex<T>& c)
	{
		return detail::write_complex(os, c);
	}

	template <typename T>
	std::wostream & operator<<(std::wostream & os, const rg::complex<T>& c)
	{
		return detail::write_complex(os, c);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Serialize this object to the given stream
	///
	/// @tparam	T		Type of the complex element
	/// @tparam	Archive	Type of the archive.
	/// 				
	/// @param        	archive	The archive.
	/// @param        	val	   	The value.

	template <typename T, typename Archive>
	inline void serialize(Archive& archive, complex<T>& val)
	{
		archive(rgMakeNvp2("real", val.real), rgMakeNvp2("imag", val.imag));
	}
#endif
}


using RgComplex = rg::complex<float>;

#endif
