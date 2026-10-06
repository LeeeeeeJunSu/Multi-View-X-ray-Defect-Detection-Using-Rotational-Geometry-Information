///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgVectorX.h

#pragma once
#include "RgVector.hpp"
#include <initializer_list>
#include <type_traits>

namespace rg
{
	template <typename T>
	struct InternalVector;

	/// @ingroup CoreClass
	/// @brief	A Vector with variable size
	template <typename T>
	class VectorX
	{
		static_assert(std::is_same<T, float>::value || std::is_same<T, double>::value,
			"rg::VectorX only supports float and double.");

	public:
		using ValueType = T;
		using SizeType = __int64;   ///< Type of the size

	public:
		VectorX();
		VectorX(SizeType size);
		VectorX(SizeType size, const T* data);
		VectorX(const std::vector<T>& data);
		VectorX(std::initializer_list<T> data);
		VectorX(const VectorX& rhs);
		VectorX(VectorX&& rhs);

		template <typename T2, uint Dim>
		VectorX(const Vector<T2, Dim>& rhs)
			: VectorX(static_cast<SizeType>(Dim))
		{
			T* ptr = data();
			for (uint i = 0; i < Dim; i++)
				ptr[i] = static_cast<T>(rhs[i]);
		}

		~VectorX();

	public:
		SizeType getDimension() const;
		SizeType size() const;
		void resize(SizeType sz, bool fillZero = false);
		void fill(T val);
		void zero();
		T norm() const;
		void normalize();

	public:
		T sum() const;
		T prod() const;
		T mean() const;
		T minCoefficient() const;
		T maxCoefficient() const;

	public:
		const VectorX& operator=(const VectorX& rhs);
		const VectorX& operator=(VectorX&& rhs);
		const VectorX& operator=(T val);
		const VectorX& operator=(const std::vector<T>& val);
		const VectorX& operator=(std::initializer_list<T> val);

		template <typename T2, uint Dim>
		const VectorX& operator=(const Vector<T2, Dim>& val)
		{
			if (size() != Dim)
				resize(Dim);
			T* ptr = data();
			for (uint i = 0; i < Dim; i++)
				ptr[i] = static_cast<T>(val[i]);
			return std::move(*this);
		}

		T operator[](SizeType idx) const;
		T& operator[](SizeType idx);

		operator T* ();
		operator const T* () const;
		operator std::vector<T>() const;

		T* data();
		const T* data() const;

		VectorX operator - () const;

		void operator += (const VectorX& val);
		void operator -= (const VectorX& val);
		void operator += (T val);
		void operator -= (T val);
		void operator *= (T val);
		void operator /= (T val);

		InternalVector<T>* m_impl;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);
	};

	using VectorXf = VectorX<float>;
	using VectorXd = VectorX<double>;

	template <typename T>
	RIGELCORE_API bool operator == (const VectorX<T>& lhs, const VectorX<T>& rhs);

	template <typename T>
	RIGELCORE_API bool operator != (const VectorX<T>& lhs, const VectorX<T>& rhs);

	template <typename T, typename T2, uint Dim>
	inline bool operator == (const VectorX<T>& lhs, const Vector<T2, Dim>& rhs)
	{
		if (lhs.size() != Dim)
			return false;
		const T* ptr = lhs.data();
		for (uint i = 0; i < Dim; i++)
			if (ptr[i] != static_cast<T>(rhs[i])) return false;
		return true;
	}

	template <typename T, typename T2, uint Dim>
	inline bool operator != (const VectorX<T>& lhs, const Vector<T2, Dim>& rhs)
	{
		return !(lhs == rhs);
	}

	template <typename T, typename T2, uint Dim>
	inline bool operator == (const Vector<T2, Dim>& lhs, const VectorX<T>& rhs)
	{
		if (rhs.size() != Dim)
			return false;
		const T* ptr = rhs.data();
		for (uint i = 0; i < Dim; i++)
			if (ptr[i] != static_cast<T>(lhs[i])) return false;
		return true;
	}

	template <typename T, typename T2, uint Dim>
	inline bool operator != (const Vector<T2, Dim>& lhs, const VectorX<T>& rhs)
	{
		return !(lhs == rhs);
	}

	template <typename T>
	RIGELCORE_API VectorX<T> operator + (const VectorX<T>& lhs, const VectorX<T>& rhs);

	template <typename T>
	RIGELCORE_API VectorX<T> operator - (const VectorX<T>& lhs, const VectorX<T>& rhs);

	template <typename T>
	RIGELCORE_API VectorX<T> operator + (const VectorX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API VectorX<T> operator - (const VectorX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API VectorX<T> operator * (const VectorX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API VectorX<T> operator / (const VectorX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API std::ostream & operator<<(std::ostream & os, const VectorX<T> & val);

	template <typename T>
	RIGELCORE_API std::wostream & operator<<(std::wostream & os, const VectorX<T> & val);

	template <typename T>
	RIGELCORE_API T dot(const VectorX<T>& lhs, const VectorX<T>& rhs);
}

///-------------------------------------------------------------------------------------------------
/// @ingroup CoreFunction
/// @brief	Vector x coordinate
///
/// @tparam	T  	Generic type parameter.
/// @tparam	Dim	Dimension of image.
/// @param	v	A rg::Vector&lt;T,Dim&gt; to process.
///
/// @return	A rg::VectorX.
template <typename T, uint Dim>
inline rg::VectorX<T> rgVectorX(const rg::Vector<T, Dim>& v)
{
	return std::move(rg::VectorX<T>(Dim, v.m));
}
