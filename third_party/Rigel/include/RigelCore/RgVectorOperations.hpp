///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgVectorOperations.hpp

#pragma once
#include "RgVector.hpp"



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get absolute vector of the given vector
	///
	/// @tparam	T  	Generic type parameter.
	/// @tparam	Dim	Dimension of the image.
	/// @param	val	The value.
	///
	/// @return	A Vector&lt;T,Dim&gt;

	template <typename T, unsigned int Dim>
	_DEV_HOST_DEVICE_ Vector<T, Dim> abs(const Vector<T, Dim>& val)
	{
		Vector<T, Dim> nv;

		RG_UNROLL
		for (int i = 0; i < Dim; i++)
			nv[i] = val[i] >= 0 ? val[i] : -val[i];
		return nv;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Multiplication operator
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam	Size	Size of the vector.
	/// @param	scalar	The scalar.
	/// @param	v	  	A Vector&lt;T,Size&gt; to process.
	///
	/// @return	The result of the operation.

	template<typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> 	operator*(const T & scalar, const Vector<T, Size> & v)
	{
		return v.operator*(scalar);
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Dot product operator
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam Size	Size of the vector.
	/// @param	v1	The first Vector&lt;T,Size&gt;
	/// @param	v2	The second Vector&lt;T,Size&gt;
	///
	/// @return	A float.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ T dot(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		static_assert(std::is_floating_point<T>::value, "dot product requires floating-point types (float or double).");
		T sum = T(0);
		RG_UNROLL
		for (unsigned int i = 0; i < Size; ++i)
			sum += v1[i] * v2[i];
		return sum;
	}
	

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Cross product operator
	///
	/// @tparam	T	Generic type parameter.
	/// @param	v1	The first Vector&lt;T,3&gt;
	/// @param	v2	The second Vector&lt;T,3&gt;
	///
	/// @return	A Vector&lt;T,3&gt;

	template <typename T>
	_DEV_HOST_DEVICE_ Vector<T, 3> cross(const Vector<T, 3>& v1, const Vector<T, 3>& v2)
	{
		Vector<T, 3> r;
		r[0] = v1[1] * v2[2] - v1[2] * v2[1];
		r[1] = v1[2] * v2[0] - v1[0] * v2[2];
		r[2] = v1[0] * v2[1] - v1[1] * v2[0];
		return r;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Calculate the 2 norm of the given vector.
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam Size	Size of the vector.
	/// @param	v		A Vector&lt;T,Size&gt; to process.
	///
	/// @return	A 2-norm of the vector.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ T norm(const Vector<T, Size>& v)
	{
		static_assert(std::is_floating_point<T>::value,
			"norm requires floating-point types (float or double).");

		T sum = T(0);
		RG_UNROLL
		for (unsigned int i = 0; i < Size; ++i)
			sum += v[i] * v[i];
		return ::sqrt(sum);
	}



	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Normalize the given vector to a vector of size 1.
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam Size	Size of the vector.
	/// @param	v		A Vector&lt;T,Size&gt; to process.
	///
	/// @return	A Normalized vector;

	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> normalize(const Vector<T, Size>& v)
	{
		static_assert(std::is_floating_point<T>::value,
			"norm requires floating-point types (float or double).");

		Vector<T, Size> res;
		T n = v.norm();
		if (n == 0)
			return res;
		RG_UNROLL
		for (unsigned int i = 0; i < Size; i++)
			res.m[i] = v.m[i] / n;
		return res;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Get angle between two vectors.
	///
	/// @tparam	T   	Generic type parameter.
	/// @tparam Size	Size of the vector.
	/// @param	v1		The first vector;
	/// @param	v2		The second vector;
	///
	/// @return	A angle between two vectors.
	/// 

	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ T angle(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		// [수정] 반환형을 float에서 T로 변경하여 double 정밀도 손실 방지
		T cosAngle = dot(v1, v2) / std::sqrt(v1.squaredNorm() * v2.squaredNorm());

		// [수정] 비교값 및 리터럴을 T 타입으로 캐스팅하여 정밀도 일치
		if (cosAngle >= T(1.0))	return T(0.0);
		if (cosAngle <= T(-1.0)) return T(3.14159265358979323846);

		// [수정] acosf(float 전용) 대신 오버로딩을 지원하는 std::acos 사용
		return ::acos(cosAngle);
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Linearly interpolates between two vectors.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> lerp(const Vector<T, Size>& v1, const Vector<T, Size>& v2, T t)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
			{
				// (1 - t) * v1 + t * v2 방식보다 부동소수점 정밀도 손실이 적고 연산이 빠름
				res[i] = v1[i] + t * (v2[i] - v1[i]);
			}
		return res;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Element-wise multiplication (Hadamard product) of two vectors.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> cwiseProduct(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
				res[i] = v1[i] * v2[i];
		return res;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Element-wise division of two vectors.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> cwiseQuotient(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
				res[i] = v1[i] / v2[i]; // 0으로 나누는 예외 처리는 호출자 측에서 보장하는 것이 성능상 유리합니다.
		return res;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Returns a vector containing the minimum values of each component.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> cwiseMin(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
				res[i] = ::fmin(v1[i], v2[i]); // CUDA가 float/double에 대해 오버로딩된 하드웨어 명령어로 처리
		return res;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Returns a vector containing the maximum values of each component.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> cwiseMax(const Vector<T, Size>& v1, const Vector<T, Size>& v2)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
				res[i] = ::fmax(v1[i], v2[i]);
		return res;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Clamps the given vector between minVal and maxVal.
	template <typename T, unsigned int Size>
	_DEV_HOST_DEVICE_ Vector<T, Size> clamp(const Vector<T, Size>& v, const Vector<T, Size>& minVal, const Vector<T, Size>& maxVal)
	{
		static_assert(std::is_floating_point<T>::value, "requires floating-point types.");
		Vector<T, Size> res;

		RG_UNROLL
			for (unsigned int i = 0; i < Size; ++i)
				res[i] = ::fmin(::fmax(v[i], minVal[i]), maxVal[i]);
		return res;
	}


}