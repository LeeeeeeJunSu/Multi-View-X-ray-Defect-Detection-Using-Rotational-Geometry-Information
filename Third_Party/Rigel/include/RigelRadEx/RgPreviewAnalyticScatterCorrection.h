#pragma once
#include "RigelRad/RgPreview.h"




namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API PreviewAnalyticScatterCorrection : public Object
		{
		public:
			using Self = PreviewAnalyticScatterCorrection;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewAnalyticScatterCorrection);
		public:
			virtual ~PreviewAnalyticScatterCorrection();
		private:
			PreviewAnalyticScatterCorrection();

		public:
			void setGeometry(ProjectionGeometry<3>* val);
			void setRawImageStack(rg::Image<T, 3>* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);

			void setShortScan(bool val);
			void setOffsetScan(bool val);
			void setLocalScan(bool val);
			void setFDKWeighting(bool val);
			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor() const;
			void setReferenceImages(typename rg::Image<T, 2>::Pointer  airImage, typename rg::Image<T, 2>::Pointer darkImage);
			void setReferenceImages(float airValue, float darkValue);
			void setMaximumScatter(float val);

		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			typename Preview<float, 3>::Pointer  execute(rg::Win32Event& stopEvent);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
