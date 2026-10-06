///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrixInverse.h

#pragma once
#include "RgMatrix.hpp"





namespace rg
{
	template <typename T>
	class RIGELCORE_API MatrixInverse
	{
	public:
		static Matrix<T, 1, 1> execute(const Matrix<T, 1, 1>& M);
		static void execute(const Matrix<T, 1, 1>& M, Matrix<T, 1, 1>& res);

		static Matrix<T, 2, 2> execute(const Matrix<T, 2, 2>& M);
		static void execute(const Matrix<T, 2, 2>& M, Matrix<T, 2, 2>& res);

		static Matrix<T, 3, 3> execute(const Matrix<T, 3, 3>& M);
		static void execute(const Matrix<T, 3, 3>& M, Matrix<T, 3, 3>& res);

		static Matrix<T, 4, 4> execute(const Matrix<T, 4, 4>& M);
		static void execute(const Matrix<T, 4, 4>& M, Matrix<T, 4, 4>& res);




		static Matrix<T, 2, 2> execute(const Matrix<T, 2, 2>& M, float determinant);
		static void execute(const Matrix<T, 2, 2>& M, float determinant, Matrix<T, 2, 2>& res);

		static Matrix<T, 3, 3> execute(const Matrix<T, 3, 3>& M, float determinant);
		static void execute(const Matrix<T, 3, 3>& M, float determinant, Matrix<T, 3, 3>& res);

		static Matrix<T, 4, 4> execute(const Matrix<T, 4, 4>& M, float determinant);
		static void execute(const Matrix<T, 4, 4>& M, float determinant, Matrix<T, 4, 4>& res);
	};
}



