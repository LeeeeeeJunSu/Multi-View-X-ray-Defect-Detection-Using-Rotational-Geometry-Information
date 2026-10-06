#pragma once


namespace rg
{
	namespace rad
	{
		
		class RIGELRADWIDGET_API SliceSelector
		{
		public:
			using Self = SliceSelector;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(SliceSelector);

		public:
			virtual ~SliceSelector();

		public:
			void initialize(HWND display, HWND pixelmap, HWND sliceDisplay, HWND slicePixelMap);


			// unsigned short ,short, float
			void setVolume(rg::BufferedImage3Ptr volume);

			void render();
			void setPosition(float pos);
			float getPosition();

			rg::ImageInfo<3>::Pointer getImageInfo(RgSize2u size);

		protected:
			SliceSelector();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;

		};
	}
}


