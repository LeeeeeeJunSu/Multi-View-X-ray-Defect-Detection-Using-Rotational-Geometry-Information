#pragma once
#include "RgFilterObject.h"
#include "RgVolumeList.h"




namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ImageSoftThresholdFilter : public FilterObject
		{
		public:
			using Self = ImageSoftThresholdFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ImageSoftThresholdFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeListType = typename rg::rad::VolumeList<T>;
			using VolumeListPtr = typename rg::rad::VolumeList<T>::Pointer;


		public:
			virtual ~ImageSoftThresholdFilter();

		public:
			float getHighThreshold() const;
			void setHighThreshold(float val);

			float getLowThreshold() const;
			void setLowThreshold(float val);

			void setSigma(float val);
			float getSigma() const;

			void setMetalGrowingRadius(int val);
			int getMetalGrowingRadius() const;

			VolumeListPtr getInputImage() const;
			void setInputImage(VolumeListPtr val);
			void setInputImage(Image3DPtr val);

			VolumeListPtr getOutputImage() const;
			void setOutputImage(VolumeListPtr val);
			void setOutputImage(Image3DPtr val);

		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			ImageSoftThresholdFilter();
			ImageSoftThresholdFilter(const ImageSoftThresholdFilter& rhs) = delete;
			ImageSoftThresholdFilter& operator=(const ImageSoftThresholdFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
