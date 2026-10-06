#pragma once




namespace internals
{
	template <typename T>
	struct InformProgressImage
	{
		InformProgressImage(RgSignal<void(RgImage2f*)>& evt) : ProgressEvent(evt) {}
		~InformProgressImage() {}
		void inform(rg::Image<T, 2>* img) {}
		RgSignal<void(RgImage2f*)>& ProgressEvent;
	};

	template <>
	struct InformProgressImage<float>
	{
		InformProgressImage(RgSignal<void(RgImage2f*)>& evt) : ProgressEvent(evt) {}
		~InformProgressImage() {}
		void inform(rg::Image<float, 2>* img) {
			if (nullptr == img)
				return;
			if (RgMemGpu != img->getMemType()) {
				ProgressEvent(std::move(img));
				return;
			}
			if (nullptr == m_hostProgressImg || m_hostProgressImg->getSize() != img->getSize())
				m_hostProgressImg = RgImage2f::New(RgMemHost, img->getImageInfo());
			m_hostProgressImg->copyOf(img);
			ProgressEvent(m_hostProgressImg.get());
		}
		RgSignal<void(RgImage2f*)>& ProgressEvent;
		RgImage2fPtr m_hostProgressImg;
	};

	template <>
	struct InformProgressImage<RgHalf>
	{
		InformProgressImage(RgSignal<void(RgImage2f*)>& evt) : ProgressEvent(evt) {}
		~InformProgressImage() {}
		void inform(rg::Image<RgHalf, 2>* img)
		{
			if (nullptr == img)
				return;
			if (nullptr == m_hostProgressImg || m_hostProgressImg->getSize() != img->getSize())
			{
				m_gpuProgressImg = RgImage2f::New(RgMemGpu, img->getImageInfo());
				m_hostProgressImg = RgImage2f::New(RgMemHost, img->getImageInfo());
			}

			if (img->getMemType() == RgMemHost)
			{
				m_hostProgressImg->castFrom(img);
			}
			else
			{
				m_gpuProgressImg->castFrom(img);
				m_hostProgressImg->copyOf(m_gpuProgressImg.get());
			}
			
			ProgressEvent(m_hostProgressImg.get());
		}
		RgSignal<void(RgImage2f*)>& ProgressEvent;
		RgImage2fPtr m_gpuProgressImg;
		RgImage2fPtr m_hostProgressImg;
	};
}

