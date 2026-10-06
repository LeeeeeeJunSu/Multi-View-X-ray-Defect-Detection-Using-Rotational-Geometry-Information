#pragma once
#include "RigelRadEx/RgDynamicOfflineParameter.h"
#include "RigelRadEx/RgDynamicOfflineGeoCalibration.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);
		rgPointerDeclaration(GeometryPhantomRefinementResult);		

		class RIGELRADWIDGET_API DynamicOfflineCalibrator
		{
		public:
			using Self = DynamicOfflineCalibrator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DynamicOfflineCalibrator);

		public:
			virtual~DynamicOfflineCalibrator();

		public:
			void initialize(HWND display, HWND pixelmap);
			void setTransmissionStack(RgImage3usPtr transmissionStack);
			void setSegmentationParameter(const DynamicOfflineParameter& param);
			void setPhantomData(rg::rad::OfflineGeoCalibrationPhantomPtr phantom);
			void setProjectionDisplayIndex(int pos);
			void render();
			bool isRunning();
			bool isPreviewRunning();
			rg::rad::DynamicOfflineGeoCalibrationResultPtr getResult();
			rg::rad::ThreeDGeometryPtr getOptimizedGeometry() const;

			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();
			void setTransform(rg::VectorXf transform);

		public:
			void graphicInteractionLine();
			void graphicInteractionHorizontalline();
			void graphicInteractionVerticalline();
			void graphicInteractionBox();
			void graphicInteractionCircle();

		public:
			void removeSelectedGraphics();

		public:
			void execute(Win32Event& stopHandle);

		public:
			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();
			RgSignal<void()>& finishedEvent();


			RgSignal<void(const int&)>& projectionChangedEvent();

		protected:
			DynamicOfflineCalibrator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}