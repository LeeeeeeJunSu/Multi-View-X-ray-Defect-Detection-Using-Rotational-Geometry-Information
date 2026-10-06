///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMatrix.hpp

#ifndef __RIGEL_MATRIX_FIXED__
#define __RIGEL_MATRIX_FIXED__
#include "RgVector.hpp"
#include "RgPoint.hpp"
#include "RgIndex.hpp"
#include "RgMath.hpp"




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A matrix with fixed row and column dimension
	template <typename T, uint num_rows, uint num_cols>
	struct Matrix
	{
		T data_[num_rows][num_cols];	///< The data [num rows][num cols]

		/// @brief	Defines an alias representing the self
		typedef Matrix Self;
		/// @brief	Defines an alias representing type of the col vector
		typedef Vector<T, num_rows> ColVectorType;
		/// @brief	Defines an alias representing type of the row vector
		typedef Vector<T, num_cols> RowVectorType;

		static const uint NumRows = num_rows;   ///< Number of rows
		static const uint NumCols = num_cols;   ///< Number of cols
		static const uint Size = num_rows*num_cols; ///< The size

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the rows
		///
		/// @return	An uint.

		_DEV_HOST_DEVICE_ uint rows() const { return NumRows; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the cols
		///
		/// @return	An uint.

		_DEV_HOST_DEVICE_ uint cols() const { return NumCols; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	An uint.

		_DEV_HOST_DEVICE_ uint size() const { return num_rows*num_cols; }

		/// @brief	Default constructor
		_DEV_HOST_DEVICE_ Matrix() { zero(); }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	pf				 	The pf.
		/// @param	pfIsRowMajorOrder	(Optional) True if pf is row major order.

		_DEV_HOST_DEVICE_ Matrix(const T pf[NumRows*NumCols], bool pfIsRowMajorOrder = true)
		{
			if (true == pfIsRowMajorOrder)
			{
				for (int i = 0; i < num_rows; i++)
					for (int j = 0; j < num_cols; j++)
						data_[i][j] = pf[i*num_cols + j];
			}
			else
			{
				for (int i = 0; i < num_rows; i++)
					for (int j = 0; j < num_cols; j++)
						data_[i][j] = pf[j*num_rows + i];
			}

		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	mat	The matrix.

		_DEV_HOST_DEVICE_ Matrix(const Self& mat)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = mat.data_[i][j];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ Matrix(const T& val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor with different typed matrix
		///
		/// @param	val	The value.
		template <typename U>
		_DEV_HOST_DEVICE_ Matrix(const Matrix<U, num_rows, num_cols>& val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = (T)val.data_[i][j];
		}


		/// @brief	Destructor
		_DEV_HOST_DEVICE_ ~Matrix() {}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the t*
		///
		/// @return	A const.

		_DEV_HOST_DEVICE_ operator const T*() const { return &data_[0][0]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	A shallow copy of this object.

		_DEV_HOST_DEVICE_ Matrix& operator=(const Self& mat)
		{

			if (this == &mat)
				return *this;

			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = mat.data_[i][j];
			return *this;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	A matrix with the opposite sign of this matrix

		_DEV_HOST_DEVICE_ Matrix operator-()
		{
			Self m;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					m.data_[i][j] = -data_[i][j];
			return m;
		}



		/// @brief	Zeroes this object
		_DEV_HOST_DEVICE_ void zero()
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = T();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Fills the given value
		///
		/// @param	val	The value.
		_DEV_HOST_DEVICE_ void fill(T val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = val;
		}


		/// @brief	Identities this object
		_DEV_HOST_DEVICE_ void identity()
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = (i == j) ? 1.0f : 0.0f;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a column
		///
		/// @param	colIdx	Zero-based index of the col.
		///
		/// @return	The column.

		_DEV_HOST_DEVICE_ ColVectorType getColumn(int colIdx) const
		{
			ColVectorType ret;
			for (int r = 0; r < num_rows; r++)
				ret[r] = data_[r][colIdx];
			return ret;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a column
		///
		/// @param	colIdx	Zero-based index of the col.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setColumn(int colIdx, const ColVectorType& val)
		{
			for (int r = 0; r < num_rows; r++)
				data_[r][colIdx] = val[r];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a column
		///
		/// @param	colIdx	Zero-based index of the col.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setColumn(int colIdx, const T val[num_rows])
		{
			for (int r = 0; r < num_rows; r++)
				data_[r][colIdx] = val[r];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a column
		///
		/// @param	colIdx	Zero-based index of the col.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setColumn(int colIdx, const T& val)
		{
			for (int r = 0; r < num_rows; r++)
				data_[r][colIdx] = val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a row
		///
		/// @param	rowIdx	Zero-based index of the row.
		///
		/// @return	The row.

		_DEV_HOST_DEVICE_ RowVectorType getRow(int rowIdx) const
		{
			RowVectorType ret;
			for (int c = 0; c < num_cols; c++)
				ret[c] = data_[rowIdx][c];
			return ret;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a row
		///
		/// @param	rowIdx	Zero-based index of the row.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setRow(int rowIdx, const RowVectorType& val)
		{
			for (int c = 0; c < num_cols; c++)
				data_[rowIdx][c] = val[c];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a row
		///
		/// @param	rowIdx	Zero-based index of the row.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setRow(int rowIdx, const T val[num_cols])
		{
			for (int c = 0; c < num_cols; c++)
				data_[rowIdx][c] = val[c];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a row
		///
		/// @param	rowIdx	Zero-based index of the row.
		/// @param	val   	The value.

		_DEV_HOST_DEVICE_ void setRow(int rowIdx, const T& val)
		{
			for (int c = 0; c < num_cols; c++)
				data_[rowIdx][c] = val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the transpose
		///
		/// @return	A Matrix&lt;T,num_cols,num_rows&gt;

		_DEV_HOST_DEVICE_ Matrix<T, num_cols, num_rows> transpose() const
		{
			Matrix<T, num_cols, num_rows> mat;
			for (int r = 0; r < num_rows; r++)
				for (int c = 0; c < num_cols; c++)
					mat[c][r] = data_[r][c];
			return mat;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	r	An int to process.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ T* operator[](int r) { return data_[r]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	r	An int to process.
		///
		/// @return	The indexed value.

		_DEV_HOST_DEVICE_ const T* operator[](int r) const { return data_[r]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Function call operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ T&	operator () (int iRow, int iCol) { return data_[iRow][iCol]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Function call operator
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ T	operator () (int iRow, int iCol) const { return data_[iRow][iCol]; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (const Self& mat) const
		{
			Self res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					res.data_[i][j] = data_[i][j] + mat.data_[i][j];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator + (T val) const
		{
			Self res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					res.data_[i][j] = data_[i][j] + val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	mat	The matrix.

		_DEV_HOST_DEVICE_ void operator += (const Self& mat)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = data_[i][j] + mat.data_[i][j];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator += (T val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] += val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (const Self& mat) const
		{
			Self res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					res.data_[i][j] = data_[i][j] - mat.data_[i][j];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator - (T val) const
		{
			Self res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					res.data_[i][j] = data_[i][j] - val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	mat	The matrix.

		_DEV_HOST_DEVICE_ void operator -= (const Self& mat)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] = data_[i][j] - mat.data_[i][j];
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator -= (T val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] -= val;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	True if the parameters are considered equivalent.

		_DEV_HOST_DEVICE_ bool operator == (const Self& mat) const
		{
			for (int i = 0; i < num_rows; i++)
			{
				for (int j = 0; j < num_cols; j++)
					if (data_[i][j] != mat.data_[i][j])
						return false;
			}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	True if the parameters are not considered equivalent.

		_DEV_HOST_DEVICE_ bool operator != (const Self& mat) const
		{
			return !(*this == mat);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	val	The value.
		///
		/// @return	The result of the operation.

		_DEV_HOST_DEVICE_ Self operator * (const T& val) const
		{
			Self res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					res.data_[i][j] = data_[i][j] * val;
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication assignment operator
		///
		/// @param	val	The value.

		_DEV_HOST_DEVICE_ void operator *= (const T& val)
		{
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < num_cols; j++)
					data_[i][j] *= val;
		}


		

		///-------------------------------------------------------------------------------------------------
		/// @brief	Multiplication operator
		///
		/// @param	mat	The matrix.
		///
		/// @return	The result of the operation.
		template <int NUMCOLS2>
		_DEV_HOST_DEVICE_ Matrix<T, num_rows, NUMCOLS2> operator * (const Matrix<T, num_cols, NUMCOLS2>& mat) const
		{
			Matrix<T, num_rows, NUMCOLS2> res;
			for (int i = 0; i < num_rows; i++)
				for (int j = 0; j < NUMCOLS2; j++)
					for (int k = 0; k < num_cols; k++)
						res.data_[i][j] += data_[i][k] * mat.data_[k][j];
			return res;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Empties this object
		///
		/// @return	True if it succeeds, false if it fails.

		_DEV_HOST_DEVICE_ bool empty() const { return num_rows == 0 && num_cols == 0; }

		//:  Return true if all elements equal to identity.

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is identity
		///
		/// @return	True if identity, false if not.

		_DEV_HOST_DEVICE_ bool isIdentity() const
		{
			T const zero(0);
			T const one(1);
			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
				{
					T xm = this->data_[i][j];
					if (!((i == j) ? (xm == one) : (xm == zero)))
						return false;
				}
			return true;
		}


		//:  Return true if all elements equal to identity, within given tolerance

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'tol' is identity
		///
		/// @param	tol	The tolerance.
		///
		/// @return	True if identity, false if not.

		_DEV_HOST_DEVICE_ bool isIdentity(float tol) const
		{
			T one(1);
			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
				{
					T xm = this->data_[i][j];
					float absdev = (i == j) ? abs(xm - one) : abs(xm);
					if (absdev > tol)
						return false;
				}
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'tol' is orthogonal
		///
		/// @param	tol	The tolerance.
		///
		/// @return	True if orthogonal, false if not.

		_DEV_HOST_DEVICE_ bool isOrthogonal(float tol) const
		{
			if (num_cols > num_rows) return false;
			Matrix<T, num_cols, num_cols> q = transpose() * (*this);
			if (q[0][0] < 1e-5f)
				return false;
			q *= (1.0f / q[0][0]);
			return q.isIdentity(tol);
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is zero
		///
		/// @return	Return true if all elements equal to zero.

		_DEV_HOST_DEVICE_ bool isZero() const
		{
			const T zero = T();
			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
					if (!(this->data_[i][j] == zero))
						return false;
			return true;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'tol' is zero
		///
		/// @param	tol	The tolerance.
		///
		/// @return	Return true if all elements equal to zero, within given tolerance

		_DEV_HOST_DEVICE_ bool isZero(float tol) const
		{
			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
					if (abs(this->data_[i][j]) > tol)
						return false;

			return true;
		}



		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if 'rhs' is equal
		///
		/// @param	rhs	The right hand side.
		/// @param	tol	The tolerance.
		///
		/// @return	Return true if all elements of both matrices are equal, within given tolerance

		_DEV_HOST_DEVICE_ bool isEqual(const Self& rhs, float tol) const
		{
			if (this == &rhs)                                      // same object => equal.
				return true;

			if (this->rows() != rhs.rows() || this->cols() != rhs.cols())
				return false;                                        // different sizes => not equal.

			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
					if (rg::abs(this->data_[i][j] - rhs.data_[i][j]) > tol)
						return false;                                    // difference greater than tol

			return true;
		}


		///-------------------------------------------------------------------------------------------------
		/// @brief	Serialize this object to the given stream
		///
		/// @param        	archive	The archive.
		template <typename Archive>
		_DEV_HOST_ void serialize(Archive& archive)
		{
			for (uint i = 0; i < num_rows; ++i)
				for (uint j = 0; j < num_cols; ++j)
					archive(data_[i][j]);
		}
	};






	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Multiplication operator
	///
	/// @param	mat	The first value to multiply.
	/// @param	lhs	The second value to multiply.

	template <typename T, uint num_rows, uint num_cols, 
		template <typename T, uint num_cols> class Vec>
	_DEV_HOST_DEVICE_ Vec<T, num_rows>
		operator*(const Matrix<T, num_rows, num_cols> &mat, const Vec<T, num_cols>& lhs)
	{
		Vec<T, num_rows> ret;
		for (int r = 0; r < num_rows; r++) {
			T val = T();
			for (int c = 0; c < num_cols; c++)
				val += (mat.data_[r][c] * lhs[c]);
			ret[r] = val;
		}
		return ret;
	}

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Multiplication operator
	///
	/// @param	mat	The first value to multiply.
	/// @param	lhs	The second value to multiply.

	template <typename T, uint Dim, 
		template <typename T, uint Dim>	class Vec>
	_DEV_HOST_DEVICE_ Vec<T, Dim> 
		operator*(const Matrix<T, Dim, Dim + 1> &mat, const Vec<T, Dim>& lhs)
	{
		Vec<T,Dim> ret;
		for (int r = 0; r < Dim; r++)
		{
			for (int c = 0; c < Dim; c++)
				ret[r] += (mat.data_[r][c] * lhs[c]);
			ret[r] += mat.data_[r][Dim];
		}
		return ret;
	}


	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Multiplication operator
	///
	/// @param	mat	The first value to multiply.
	/// @param	lhs	The second value to multiply.


	template <typename T, uint Dim, 
		template <typename T, uint Dim>	class Vec>
	_DEV_HOST_DEVICE_ Vec<T, Dim>
		operator*(const Matrix<T, Dim + 1, Dim + 1> &mat, const Vec<T, Dim>& lhs)
	{
		Vec<T, Dim> ret;
		for (int r = 0; r < Dim; r++)
		{
			for (int c = 0; c < Dim; c++)
				ret[r] += (mat.data_[r][c] * lhs[c]);
			ret[r] += mat.data_[r][Dim];
		}
		return ret;
	}




	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equalsof single precision matrix
	///
	/// @param	m1		 	The first Matrix&lt;float,Row,Col&gt;
	/// @param	m2		 	The second Matrix&lt;float,Row,Col&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.
	template <uint Row, uint Col>
	_DEV_HOST_DEVICE_ bool almost_equals(const Matrix<float, Row, Col>& m1, const Matrix<float, Row, Col>& m2, float tolerance = 1e-5f)
	{
		for (uint r = 0; r < Row; r++)
		{
			for (uint c = 0; c < Col; c++)
				if (fabs(m1[r][c] - m2[r][c]) > tolerance)
					return false;
		}
		return true;
	}



#ifndef __SUPPORT_GPU__
	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Almost equals of half precision matrix
	///
	/// @param	m1		 	The first Matrix&lt;half,Row,Col&gt;
	/// @param	m2		 	The second Matrix&lt;half,Row,Col&gt;
	/// @param	tolerance	(Optional) The tolerance.
	///
	/// @return	True if it succeeds, false if it fails.
	template <uint Row, uint Col>
	inline bool almost_equals(const Matrix<RgHalf, Row, Col>& m1, const Matrix<RgHalf, Row, Col>& m2, float tolerance = 1e-3f)
	{
		for (uint r = 0; r < Row; r++)
		{
			for (uint c = 0; c < Col; c++)
				if (fabs(m1[r][c] - m2[r][c]) > tolerance)
					return false;
		}
		return true;
	}
#endif

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Cast matrix
	///
	/// @param 		   	src	Source for the.
	/// @param        	dst	Destination for the.
	template <typename T1, typename T2, uint num_rows, uint num_cols>
	_DEV_HOST_DEVICE_ void castMatrix(const Matrix<T1, num_rows, num_cols> &src, Matrix<T2, num_rows, num_cols> &dst)
	{
		for (int r = 0; r < num_rows; r++)
			for (int c = 0; c < num_cols; c++)
				dst[r][c] = (T2)src.data_[r][c];
	}



	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ void assign(const rg::Matrix<T, Dim, Dim>& src, rg::Matrix<T, Dim - 1, Dim>& dst)
	{
		for (uint r = 0; r < Dim - 1; r++)
			for (uint c = 0; c < Dim; c++)
				dst.data_[r][c] = src.data_[r][c];
	}

	template <typename T, uint Dim>
	_DEV_HOST_DEVICE_ void assign(const rg::Matrix<T, Dim - 1, Dim>& src, rg::Matrix<T, Dim, Dim>& dst)
	{
		for (uint r = 0; r < Dim - 1; r++) {
			for (uint c = 0; c < Dim; c++)
				dst.data_[r][c] = src.data_[r][c];
		}
		for (uint c = 0; c < Dim; c++)
			dst[Dim - 1][c] = (c == Dim -1) ? T(1) : T();
	}



#ifndef __SUPPORT_GPU__

	///-------------------------------------------------------------------------------------------------
	/// @ingroup CoreFunction
	/// @brief	Convert this object into a string representation
	///
	/// @param	mat	The matrix.
	///
	/// @return	A String that represents this object.
	template <typename T, uint num_rows, uint num_cols>
	String toString(const Matrix< T, num_rows, num_cols> & mat)
	{
		std::wstringstream os;
		for (int r = 0; r < num_rows; r++)
		{
			os << L"[ ";
			for (int c = 0; c < num_cols; c++)
				os << mat[r][c] << L", ";
			os << L"] ";
		}
		return os.str();
	}


	template <typename T, uint num_rows, uint num_cols>
	std::ostream & operator<<(std::ostream & os, const Matrix< T, num_rows, num_cols> & mat){   
		os << toString(mat);
		return os;
	}


	template <typename T, uint num_rows, uint num_cols>
	std::wostream & operator<<(std::wostream & os, const Matrix< T, num_rows, num_cols> & mat){ 
		os << toString(mat);
		return os;
	}
#endif
}



/// @ingroup CoreTypedef
/// @brief The matrix 1x1i
using RgMatrix1x1i = rg::Matrix<int, 1, 1>;

/// @ingroup CoreTypedef
/// @brief The matrix 2x2i
using RgMatrix2x2i = rg::Matrix<int, 2, 2>;

/// @ingroup CoreTypedef
/// @brief The matrix 3x3i
using RgMatrix3x3i = rg::Matrix<int, 3, 3>; 

/// @ingroup CoreTypedef
/// @brief The matrix 4x4i
using RgMatrix4x4i = rg::Matrix<int, 4, 4>; 

/// @ingroup CoreTypedef
/// @brief The matrix 1x2i
using RgMatrix1x2i = rg::Matrix<int, 1, 2>; 

/// @ingroup CoreTypedef
/// @brief The matrix 2x3i
using RgMatrix2x3i = rg::Matrix<int, 2, 3>; 

/// @ingroup CoreTypedef
/// @brief The matrix 3x4i
using RgMatrix3x4i = rg::Matrix<int, 3, 4>; 

/// @ingroup CoreTypedef
/// @brief The matrix 1x1f
using RgMatrix1x1f = rg::Matrix<float, 1, 1>;

/// @ingroup CoreTypedef
/// @brief The matrix 2x2f
using RgMatrix2x2f = rg::Matrix<float, 2, 2>;

/// @ingroup CoreTypedef
/// @brief The matrix 3x3f
using RgMatrix3x3f = rg::Matrix<float, 3, 3>;

/// @ingroup CoreTypedef
/// @brief The matrix 4x4f
using RgMatrix4x4f = rg::Matrix<float, 4, 4>;

/// @ingroup CoreTypedef
/// @brief  The matrix 1x2f
using RgMatrix1x2f = rg::Matrix<float, 1, 2>;

/// @ingroup CoreTypedef
/// @brief The matrix 2x3f
using RgMatrix2x3f = rg::Matrix<float, 2, 3>;

/// @ingroup CoreTypedef
/// @brief The matrix 3x4f
using RgMatrix3x4f = rg::Matrix<float, 3, 4>;

/// @ingroup CoreTypedef
/// @brief The matrix 4x3f
using RgMatrix4x3f = rg::Matrix<float, 4, 3>;











using RgMatrix1x1d = rg::Matrix<double, 1, 1>;
using RgMatrix2x2d = rg::Matrix<double, 2, 2>;
using RgMatrix3x3d = rg::Matrix<double, 3, 3>;
using RgMatrix4x4d = rg::Matrix<double, 4, 4>;
using RgMatrix1x2d = rg::Matrix<double, 1, 2>;
using RgMatrix2x3d = rg::Matrix<double, 2, 3>;
using RgMatrix3x4d = rg::Matrix<double, 3, 4>;
using RgMatrix4x3d = rg::Matrix<double, 4, 3>;



#ifndef __SUPPORT_GPU__
/// @ingroup CoreTypedef
/// @brief The matrix 1x1h
using RgMatrix1x1h = rg::Matrix<RgHalf, 1, 1>;

/// @ingroup CoreTypedef
/// @brief The matrix 2x2h
using RgMatrix2x2h = rg::Matrix<RgHalf, 2, 2>;

/// @ingroup CoreTypedef
/// @brief The matrix 3x3h
using RgMatrix3x3h = rg::Matrix<RgHalf, 3, 3>;

/// @ingroup CoreTypedef
/// @brief The matrix 4x4h
using RgMatrix4x4h = rg::Matrix<RgHalf, 4, 4>;

/// @ingroup CoreTypedef
/// @brief  The matrix 1x2h
using RgMatrix1x2h = rg::Matrix<RgHalf, 1, 2>;

/// @ingroup CoreTypedef
/// @brief The matrix 2x3h
using RgMatrix2x3h = rg::Matrix<RgHalf, 2, 3>;

/// @ingroup CoreTypedef
/// @brief The matrix 3x4h
using RgMatrix3x4h = rg::Matrix<RgHalf, 3, 4>;

#endif

#endif

