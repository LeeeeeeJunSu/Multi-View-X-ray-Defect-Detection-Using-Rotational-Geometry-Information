#pragma once
#include "RigelCore/RgMatrix.hpp"
#include "RgRotation.hpp"



namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A projection geometry.
		/// 		In Conebeam X-ray imaging, the arrival of an object to a specific position in the detector can be expressed using a projection matrix. 
		/// 		ProjectionGeometry is the parent class of all Geometry classes that can be expressed as a projection matrix.
		/// 		
		template <uint Dim>
		class ProjectionGeometry : public Object
		{
		public:
			using Self = ProjectionGeometry<Dim>;				///< Self
			using Pointer = std::shared_ptr<Self>;				///< Pointer
			using MatrixType = rg::Matrix<float, Dim, Dim + 1>;	///< Projection Matrix type

		public:
			std::vector<MatrixType> m_matrices;
		
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a matrix
			///
			/// @param	m	A MatrixType to process.

			inline void addMatrix(const MatrixType& m)	{m_matrices.push_back(m);	}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets a matrix
			///
			/// @param	i	Zero-based index of the.
			///
			/// @return	The matrix.

			inline MatrixType getMatrix(uint i) const { return m_matrices[i]; }


			/// @brief	Clears this object to its blank/initial state
			inline void clear(){m_matrices.clear();}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of projections
			///
			/// @return	The total number of projections.

			inline size_t numOfProjections() const { return m_matrices.size(); }


		protected:
			/// @brief	Default constructor
			ProjectionGeometry() {}

			/// @brief	Destructor
			virtual ~ProjectionGeometry() {}
		};
	}
}
