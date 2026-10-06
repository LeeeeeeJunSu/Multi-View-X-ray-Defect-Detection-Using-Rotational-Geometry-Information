#pragma once
#include "RigelRadEx/RgModelBasedScatterEstimator.h"
#include "RigelRad/RgPreview.h"



namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API PreviewModelBasedScatterCorrection
		{
		public:
			using Self = PreviewModelBasedScatterCorrection;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewModelBasedScatterCorrection);
			using ConfigPtr = typename ModelBasedScatterEstimatorConfig<T>::Pointer;

		public:
			virtual ~PreviewModelBasedScatterCorrection();

		public:
			void setGeometry(rg::rad::ProjectionGeometry<3>* val);
			void setRawImageStack(typename rg::Image<T, 3>::Pointer val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);
			
		public:
			void setShortScan(bool val);
			void setOffsetScan(bool val);
			void setLocalScan(bool val);
			void setFDKWeighting(bool val);
			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor() const;

		public:
			void setScatterEstimatorConfig(ConfigPtr config);
			void setAngularStep(int step);
			int getAngularStep() const;
			void setDownsampleFactor(int factor);
			int getDownsampleFactor() const;

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			typename rg::rad::Preview<float, 3>::Pointer  execute(float maxFactor, rg::Win32Event& stopEvent);

		private:
			PreviewModelBasedScatterCorrection();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}