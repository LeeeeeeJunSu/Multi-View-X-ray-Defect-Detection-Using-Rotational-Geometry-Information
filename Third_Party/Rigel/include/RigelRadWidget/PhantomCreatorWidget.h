#pragma once

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(IPhantomCreator);
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);
		rgPointerDeclaration(PhantomCreatorWidget);

		class RIGELRADWIDGET_API PhantomCreatorWidget
		{
		public:
			using Self = PhantomCreatorWidget;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DynamicOfflineCalibrator);

		public:
			virtual~PhantomCreatorWidget();

		public:
			void initialize(HWND display);
			void setImageInfo(rg::ImageInfo<2>::Pointer info, int numOfProj);
			void updatePhantomCreator(IPhantomCreatorPtr creator);
			void setGeometry(rg::rad::ThreeDGeometryPtr geometry);
			void setProjectionDisplayIndex(int pos);
			void render();


			rg::rad::OfflineGeoCalibrationPhantomPtr getPhantom();

		public:
			RgSignal<void(const int&)>& projectionChangedEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();

		protected:
			PhantomCreatorWidget();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

