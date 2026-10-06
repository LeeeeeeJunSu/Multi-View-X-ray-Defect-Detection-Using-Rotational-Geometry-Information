#pragma once
#include "RigelRad/RgPreview.h"





namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRADEX_API PreviewBeamHardeningArtifact : public Object
		{
		public:
			using Self = PreviewBeamHardeningArtifact;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewBeamHardeningArtifact);
			rgNewMacro(Self);

		public:
			virtual ~PreviewBeamHardeningArtifact();

		public:
			void setGeometry(rg::rad::ProjectionGeometry<Dim>* val);
			void setProjectionStack(rg::Image<T, Dim>* val);
			void setPreviewRoiInfo(rg::ImageInfo<Dim>* val);
			void setArtifactFreeThreshold(float val);

			void setShortScan(bool val);
			void setOffsetScan(bool val);
			void setLocalScan(bool val);
			void setFDKWeighting(bool val);
			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor() const;
		public:
			RgSignal<void(float)> ProgressEvent;

		public:
			typename rg::rad::Preview<T, Dim>::Pointer  execute(float minFactor, float maxFactor, rg::Win32Event& stopEvent);

			typename rg::rad::PreviewTable<T, Dim>::Pointer  execute(float l1_min_factor, float l1_max_factor,
				float l4_min_factor, float l4_max_factor,
				rg::Win32Event& stopEvent);

			typename rg::rad::PreviewTable<T, Dim>::Pointer  polynomialBased(
				float min_1st_order_coeff, float max_1st_order_coeff,
				float min_2nd_order_coeff, float max_2nd_order_coeff,
				rg::Win32Event& stopEvent);

		private:
			PreviewBeamHardeningArtifact();

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}