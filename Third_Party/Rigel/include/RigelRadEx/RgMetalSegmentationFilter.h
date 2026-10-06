#pragma once
#include "RgFilterObject.h"
#include "RgVolumeList.h"




namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API MetalSegmentationFilter : public FilterObject
		{
		public:
			using Self = MetalSegmentationFilter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(MetalSegmentationFilter);
			rgNewMacro(Self);

		public:
			using Image3DType = typename rg::Image<T, 3>;
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeListType = typename rg::rad::VolumeList<T>;
			using VolumeListPtr = typename rg::rad::VolumeList<T>::Pointer;


			using BinaryImageType = typename rg::Image<uchar, 3>;
			using BinaryImagePtr = typename rg::Image<uchar, 3>::Pointer;
			using BinaryVolumeListType = typename rg::rad::VolumeList<uchar>;
			using BinaryVolumeListPtr = typename rg::rad::VolumeList<uchar>::Pointer;

		public:
			virtual ~MetalSegmentationFilter();

		public:
			float getHighThreshold() const;
			void setHighThreshold(float val);

			float getLowThreshold() const;
			void setLowThreshold(float val);

			void setSigma(float val);
			float getSigma() const;

			void setMetalGrowingRadius(int val);
			int getMetalGrowingRadius() const;

			void setParticleRemovalRadius(int val);
			int getParticleRemovalRadius() const;

			VolumeListPtr getInputImage() const;
			void setInputImage(VolumeListPtr val);
			void setInputImage(Image3DPtr val);


			void setOutputImage(VolumeListPtr val);
			void setOutputImage(Image3DPtr val);



			void setOutputImage(BinaryVolumeListPtr val);

			void setOutputImage(BinaryImagePtr val);






		public:
			void execute(Win32Event& stopEvent) override;


		protected:
			MetalSegmentationFilter();
			MetalSegmentationFilter(const MetalSegmentationFilter& rhs) = delete;
			MetalSegmentationFilter& operator=(const MetalSegmentationFilter& rhs) = delete;

		protected:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



	}
}
