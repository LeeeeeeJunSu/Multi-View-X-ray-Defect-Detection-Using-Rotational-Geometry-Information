#pragma once
#include "RigelRad/RgPreview.h"




namespace rg
{
	namespace rad
	{

		template <typename T, uint Dim>
		class RIGELRADEX_API  PreviewNonlinearBackprojection : public Object
		{
		public:
			using Self = PreviewNonlinearBackprojection;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewNonlinearBackprojection);
			rgNewMacro(Self);

		public:
			virtual ~PreviewNonlinearBackprojection();

		public:
			void setGeometry(rg::rad::ProjectionGeometry<Dim>* val);
			void setProjectionStack(rg::Image<T, Dim>* val);
			void setPreviewRoiInfo(rg::ImageInfo<Dim>* val);

		public:
			void setShortScan(bool val);
			void setOffsetScan(bool val);

			void setLocalScan(bool val);
			void setFDKWeighting(bool val);

			void setDissimilarityRange(float val);
			float getDissimilarityRange() const;

		public:
			RgSignal<void(const float&)> ProgressEvent;

		public:
			typename Preview<T, Dim>::Pointer  execute(float minFactor, float maxFactor, Win32Event& stopEvent);

		private:
			PreviewNonlinearBackprojection();
			PreviewNonlinearBackprojection(const PreviewNonlinearBackprojection& rhs) = delete;
			PreviewNonlinearBackprojection& operator=(const PreviewNonlinearBackprojection& rhs) = delete;

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

