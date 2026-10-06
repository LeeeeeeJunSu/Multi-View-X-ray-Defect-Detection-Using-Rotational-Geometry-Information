#pragma once
#include "RigelRad/RgPreview.h"



namespace rg
{
	namespace rad
	{
		template <typename T, uint Dim>
		class RIGELRADEX_API PreviewRingArtiafct : public Object
		{
		public:
			using Self = PreviewRingArtiafct;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewRingArtiafct);
			rgNewMacro(Self);

		public:
			virtual ~PreviewRingArtiafct();

		public:
			void setGeometry(rg::rad::ProjectionGeometry<Dim>* val);
			void setTransmissionStack(rg::Image<ushort, Dim>* val);
			void setPreviewRoiInfo(rg::ImageInfo<Dim>* val);

			void setShortScan(bool val);
			void setOffsetScan(bool val);
			void setLocalScan(bool val);
			void setFDKWeighting(bool val);

		public:
			RgSignal<void(float)> ProgressEvent;

			typename rg::rad::Preview<T, Dim>::Pointer  execute(float minFactor, float maxFactor, rg::Win32Event& stopEvent);

		private:
			PreviewRingArtiafct();

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

