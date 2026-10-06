///-----------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixX.h

#pragma once
#include "RgVectorX.h"
#include "RgMatrix.hpp"
#include <initializer_list>
#include <type_traits>

namespace rg
{
	template <typename T>
	struct InternalMatrix;

	///----------------------------------------------------------------------------------------------
	/// @ingroup CoreClass
	/// @brief	A Matrix class with variable row and column dimension.
	template <typename T>
	class MatrixX
	{
		static_assert(std::is_same<T, float>::value || std::is_same<T, double>::value,
			"rg::MatrixX only supports float and double.");

	public:
		using ValueType = T;
		using IndexType = __int64;

	public:
		MatrixX();
		MatrixX(IndexType rows, IndexType cols);
		MatrixX(IndexType rows, IndexType cols, const T* data);
		MatrixX(IndexType rows, IndexType cols, const std::vector<T>& data);
		MatrixX(const MatrixX& rhs);
		MatrixX(MatrixX&& rhs);
		~MatrixX();

	public:
		MatrixX& operator=(const MatrixX& rhs);
		MatrixX& operator=(MatrixX&& rhs);

		void operator+=(const MatrixX& rhs);
		void operator+=(T val);
		void operator-=(const MatrixX& rhs);
		void operator-=(T val);
		void operator*=(const MatrixX& rhs);
		void operator*=(T val);
		void operator/=(T val);

		operator std::vector<T>() const;

		template <typename T2, uint Rows, uint Cols>
		const MatrixX& operator=(const Matrix<T2, Rows, Cols>& val)
		{
			if (rows() != Rows || cols() != Cols)
				resize(Rows, Cols);
			for (uint r = 0; r < Rows; r++)
				for (uint c = 0; c < Cols; c++)
					(*this)(r, c) = static_cast<T>(val[r][c]);
			return std::move(*this);
		}

	public:
		IndexType cols() const;
		IndexType rows() const;
		bool isZero() const;
		bool isIdentity() const;
		bool isIdentity(T tol) const;
		bool isOrthogonal(T tol) const;

	public:
		const T& operator()(IndexType r, IndexType c) const;
		T& operator()(IndexType r, IndexType c);

		VectorX<T> getCol(IndexType i) const;
		VectorX<T> getRow(IndexType i) const;
		void setCol(IndexType i, const VectorX<T>& val);
		void setRow(IndexType i, const VectorX<T>& val);

		void resize(IndexType r, IndexType c, T* data = nullptr);
		void identity();
		T determinant() const;
		MatrixX inverse() const;
		MatrixX transpose() const;

	public:
		InternalMatrix<T>* m_impl;

	private:
		friend class cereal::access;

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		template <typename Archive>
		void load(Archive& archive, const uint version);
	};

	using MatrixXf = MatrixX<float>;
	using MatrixXd = MatrixX<double>;

	template <typename T>
	RIGELCORE_API MatrixX<T> operator+(const MatrixX<T>& lhs, const MatrixX<T>& rhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator+(const MatrixX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator+(T val, const MatrixX<T>& lhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator-(const MatrixX<T>& lhs, const MatrixX<T>& rhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator-(const MatrixX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator-(T val, const MatrixX<T>& lhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator*(const MatrixX<T>& lhs, const MatrixX<T>& rhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator*(const MatrixX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator*(T val, const MatrixX<T>& lhs);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator/(const MatrixX<T>& lhs, T val);

	template <typename T>
	RIGELCORE_API MatrixX<T> operator/(T val, const MatrixX<T>& lhs);

	template <typename T>
	RIGELCORE_API VectorX<T> operator*(const MatrixX<T>& mat, const VectorX<T>& vec);

	template <typename T>
	RIGELCORE_API bool operator==(const MatrixX<T>& lhs, const MatrixX<T>& rhs);

	template <typename T>
	RIGELCORE_API bool operator!=(const MatrixX<T>& lhs, const MatrixX<T>& rhs);

	template <typename T>
	RIGELCORE_API bool almost_equals(const MatrixX<T>& m1, const MatrixX<T>& m2, T tolerance = static_cast<T>(1e-5));

	template <typename T>
	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const MatrixX<T>& val);

	template <typename T>
	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const MatrixX<T>& val);
}

RIGELCORE_API rg::MatrixXf rgMatrixIdentity(rg::MatrixXf::IndexType rows, rg::MatrixXf::IndexType cols);
RIGELCORE_API rg::MatrixXf rgMatrixZero(rg::MatrixXf::IndexType rows, rg::MatrixXf::IndexType cols);

template <uint Row, uint Col>
inline rg::MatrixXf rgMatrixX(const rg::Matrix<float, Row, Col>& m)
{
	return std::move(rg::MatrixXf(m.NumRows, m.NumCols, (float*)m.data_));
}

RIGELCORE_API void rgMatrixQR(const rg::MatrixXf& mat, rg::MatrixXf& Q, rg::MatrixXf& R);
RIGELCORE_API void rgMatrixSVD(const rg::MatrixXf& mat, rg::VectorXf& singularValues, rg::MatrixXf& U, rg::MatrixXf& V, bool thinUV = false);
RIGELCORE_API rg::VectorXf rgMatrixSolve(const rg::MatrixXf& A, const rg::VectorXf& b);
RIGELCORE_API rg::VectorXf rgMatrixSolveNullspace(const rg::MatrixXf& A);

/// @brief	Solves A*X = B for a symmetric positive definite (SPD) matrix @p A in double precision.
/// @details
///		Uses a Cholesky (LLT) factorization, falling back to LDLT when LLT reports a numerical
///		issue. The factorization is computed once and reused for every column of @p B, which is
///		why the multiple right-hand-side (matrix) form is the primary API: solvers such as the
///		CPD M-step need the same system solved for each spatial dimension.
///		Unlike rgMatrixSolve (float, SVD based) this reports failure instead of silently
///		returning a least-squares answer, so callers can react (e.g. increase regularization).
/// @param	A	Square symmetric positive definite matrix (N x N).
/// @param	B	Right-hand sides (N x K), one per column.
/// @param	X	Receives the solution (N x K). Left untouched on failure.
/// @return	true on success; false when the dimensions are inconsistent, @p A is not square,
///			@p A is not positive definite (indefinite or singular), or the solution is not finite.
RIGELCORE_API bool rgMatrixSolveSPD(const rg::MatrixXd& A, const rg::MatrixXd& B, rg::MatrixXd& X);

/// @brief	Single right-hand-side convenience overload of rgMatrixSolveSPD.
RIGELCORE_API bool rgMatrixSolveSPD(const rg::MatrixXd& A, const rg::VectorXd& b, rg::VectorXd& x);
void rgMatrixEigenSolver(const rg::MatrixXf& A, rg::VectorXf& outEigenVals, rg::MatrixXf& outEigenVecs);
RIGELCORE_API rg::MatrixXf rgMatrixInverse(const rg::MatrixXf& A);
