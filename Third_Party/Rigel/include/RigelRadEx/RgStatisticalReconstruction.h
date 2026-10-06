#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelRad/RgProjectionGeometry.hpp"


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(FanbeamGeometry);
		rgPointerDeclaration(ThreeDGeometry);


		template <typename T, uint Dim>
		class RIGELRADEX_API StatisticalReconstruction
		{
		public:
			StatisticalReconstruction();
			~StatisticalReconstruction();

		public:
			int		getNumberOfIteration() const;
			void	setNumberOfIteration(int val);

			int		getNumberOfSubset() const;
			void	setNumberOfSubset(int val);

			float	getLambda() const;
			void 	setLambda(float val);

			/// Huber 정규화의 에지 임계 δ (RegularizationType::Huber 에서만 사용, 재구성 값 단위, 기본 0.001)
			float	getDelta() const;
			void	setDelta(float val);

			/// 데이터 항 분모 B[1] 의 평균 (읽기 전용 진단용). execute() 중 iter0/subset0 에서 자동 계산.
			double	getDataTermDenominatorMean() const;

			bool	getRoiReconstruction() const;
			void	setRoiReconstruction(bool val);

			RegularizationType getRegularizationType() const;
			void setRegularizationType(RegularizationType val);

			ProjectionAlgorithmConstants getProjectionAlgorithm() const;
			void setProjectionAlgorithm(ProjectionAlgorithmConstants val);

			/// matched(전치) backprojection 사용 여부 (기본 false = 기존 보간형 BP).
			/// true 이고 FP 가 DistanceDriven 이면 BP 에 FP 의 정확한 adjoint 인
			/// DistanceDrivenTranspose 를 사용한다. 다른 FP 알고리즘에서는 무시된다.
			bool	getMatchedBackprojectionEnabled() const;
			void	setMatchedBackprojectionEnabled(bool val);

			void resumeFromPreviousResult(bool val);

		public:
			void execute(rg::Image<T, Dim>* projection, 
				ProjectionGeometry<Dim>* geometry, 
				rg::Image<T, Dim>* volume);

		public:
			RgSignal<void(float)> ProgressEvent;

		private:
			ProjectionAlgorithmConstants m_projectoinAlgorithm;
			int		m_numOfIteration;
			int		m_numberOfSubset;
			RegularizationType m_regularizationType;
			float	m_lambda;
			float	m_delta;
			double	m_denMean;
			bool	m_offsetScan;
			bool	m_resumeFromPreviousResult;
			bool	m_roiReconstruction;
			bool	m_matchedBackprojection;
		};
	}
}

