#pragma once
#include "RgBeamStopBasedScatterEstimator.h"
#include "RgModelBasedScatterEstimator.h"




namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ScatterResolutionAdapter : public Object
		{
		public:
			using Self = ScatterResolutionAdapter;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ScatterResolutionAdapter);
			using ModelBasedCorrectionConfigPtr = typename ModelBasedScatterEstimatorConfig<T>::Pointer;
			using BeamStopBasedEstimatorConfigPtr = typename BeamStopBasedScatterEstimatorConfig::Pointer;
			using RawImagePtr = typename rg::Image<T, 2>::Pointer;
			using RawImageStackPtr = typename rg::Image<T, 3>::Pointer;

		public:
			void setRawImageList(const std::vector<RawImagePtr>& val);
			void setBeamStopImageList(const std::vector<RawImagePtr>& val);
			void setAngularStep(int step);
			int getAngularStep() const;
			void setDownsampleFactor(int factor);
			int getDownsampleFactor() const;
			int numSamples() const;

		public:
			void estimateScatterFields(ModelBasedCorrectionConfigPtr config);
			std::vector< BeamStopBasedScatterEstimatorResultPtr> estimateScatterFields(BeamStopBasedEstimatorConfigPtr config);
			RawImagePtr getDownscaledScatterField(int sampleIndex) const;
			void execute(int projIndex, RawImagePtr estimatedScatter);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			virtual ~ScatterResolutionAdapter();

		private:
			ScatterResolutionAdapter();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}