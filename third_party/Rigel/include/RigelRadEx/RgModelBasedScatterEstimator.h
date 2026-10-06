#pragma once
#include "RgScatterModel.h"



namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ModelBasedScatterEstimatorConfig
		{
		public:
			using Self = ModelBasedScatterEstimatorConfig;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			Pointer copy() const;

			ScatterModelPtr modelParam;
			uint numIters = 3;
			uint downscaleFactor = 1;
			// scatter proportionality coefficient. xi=0 이면 대칭 커널과 동일.
			// theta 가 mm 단위이므로 xi 단위는 1/mm.
			float xi = 0.0f;
			// 두께맵(theta) 가우시안 평활 시그마, 물리 단위 mm (권장 15mm).
			// 0 이면 평활 없음. xi=0 이면 무시된다.
			float thicknessSmoothSigma = 0.0f;
			typename rg::Image<T, 2>::Pointer air;
			typename rg::Image<T, 2>::Pointer dark;
		};



		template <typename T>
		class RIGELRADEX_API ModelBasedScatterEstimator
		{
		public:
			using Self = ModelBasedScatterEstimator;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ModelBasedScatterEstimator);
			rgNewMacro(Self);
			using RawImageType = rg::Image<T, 2>;
			using RawImagePtr = typename RawImageType::Pointer;
			using ConfigPtr = typename ModelBasedScatterEstimatorConfig<T>::Pointer;

		public:
			ModelBasedScatterEstimator();
			virtual ~ModelBasedScatterEstimator();

		public:
			RgImage2fPtr getThicknessMap() const;

		public:
			void initialize(ConfigPtr config);
			void execute(RawImagePtr rawImg, RawImagePtr outputScatter);

		private:
			void internal_execute(
				RawImageType* rawImg,
				RawImageType* primary,
				RawImageType* scatter);

		protected:
			struct impl;
			std::unique_ptr<impl> pimpl;
		};
	}
}
