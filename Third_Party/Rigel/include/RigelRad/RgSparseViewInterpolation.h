#pragma once
#include "RgProjectionGeometry.hpp"



namespace rg
{
	namespace rad
	{
		enum class SparseViewInterpolationMethods
		{
			LinearInterpolation,
			OptimizedDisplacement,
		};

		template <uint Dim>
		class RIGELRAD_API SparseViewInterpolationParam : public Object
		{
		public:
			using Self = SparseViewInterpolationParam<Dim>;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(SparseViewInterpolationParam);

		public:
			virtual ~SparseViewInterpolationParam();
			
		public:
			rg::rad::SparseViewInterpolationMethods getInpterpolationMethods() const;
			void setInpterpolationMethods(rg::rad::SparseViewInterpolationMethods val);

			typename ProjectionGeometry<Dim>::Pointer getGeometry() const;
			void setGeometry(typename ProjectionGeometry<Dim>::Pointer val);

			bool initialized() const;

		private:
			SparseViewInterpolationParam();
			
		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		template <typename T>
		class RIGELRAD_API SparseViewInterpolation
		{
		public:
			static void execute(rg::Image<T, 2>* proj1, rg::Image<T, 2>* proj2, SparseViewInterpolationParam<3>* param, std::vector<typename rg::Image<T, 2>::Pointer>& out, Stream* s);
		};
	}
}
