#pragma once
#include "RigelRad/RgFanbeamGeometry.h"
#include "RigelRad/RgPreview.h"


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API SIRLambdaPreview
		{
		public:
			SIRLambdaPreview(int numOfPreview = 20);
			~SIRLambdaPreview();

		public:
			bool	getOffsetScan() const;
			void	setOffsetScan(bool val);

			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);

			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);

			bool	getRoiReconstruction() const;
			void	setRoiReconstruction(bool val);

			RegularizationType getRegularizationType() const;
			void setRegularizationType(RegularizationType val);

			void 	setLambdaRange(float minVal, float maxVal);
			float	getLambdaMin() const;
			float	getLambdaMax() const;

			/// Huber 정규화의 에지 임계 δ (RegularizationType::Huber 에서만 사용, 기본 0.001)
			void	setDelta(float val);
			float	getDelta() const;

			/// 데이터 항 분모 B[1]=Aᵀ1 평균 (읽기 전용, execute() 중 iter0/subset0 캡처). λ∈[0,1] → 실제 penalty 세기 환산 기준.
			double	getDataTermDenominatorMean() const;


			void resumeFromPreviousResult(bool val);

			bool getBeamHardeningCorrection() const;
			void setBeamHardeningCorrection(bool val);

			void  setBeamHardeningCorrectionParameter(float threshold, float factor);
			float getBeamHardeningCorrectionThreshold() const;
			float getBeamHardeningCorrectionFactor() const;

		public:
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::ImageInfo<2>* sliceInfo, rg::Win32Event& stopEvent);
			typename Preview<T, 2>::Pointer execute(rg::Image<T, 2>* sinogram, FanbeamGeometry* geometry, rg::Image<T, 2>* slice, rg::Win32Event& stopEvent);

		public:
			RgSignal<void(float)>& progressEvent();

		private:
			const int NumOfPreview;
			RgSignal<void(float)> ProgressEvent;
			int		m_numOfIteration;
			int		m_numberOfSubset;
			RegularizationType m_regularizationType;
			float	m_regularizationFactorMin;
			float	m_regularizationFactorMax;
			float	m_delta;
			double	m_denMean;
			bool	m_beamHardeningCorrection;
			float	m_beamHardeningCorrFactor;
			float	m_beamHardeningCorrThreshold;
			float	m_beamHardeningCorrFixture;
			bool	m_offsetScan;
			bool	m_roiReconstruction;
			bool	m_resumeFromPreviousResult;
		};


		

	}
}
