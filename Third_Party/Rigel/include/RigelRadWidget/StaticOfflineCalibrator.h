#pragma once
#include "RigelRadEx/RgStaticOfflineSegmentationParameter.h"
#include "RigelRadEx/RgStaticOfflineGeometryParameter.h"
#include "RigelRadEx/RgStaticOfflineResultDisplayParameter.h"
#include "RigelRad/RgOfflineGeoCalibration.h"

namespace rg
{
	namespace rad
	{
		class RIGELRADWIDGET_API StaticOfflineCalibrator
		{
		public:
			using Self = StaticOfflineCalibrator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(StaticOfflineCalibrator);

		public:
			virtual~StaticOfflineCalibrator();

		public:
			void initialize(HWND display, HWND pixelmap);
			void setProjectionStack(rg::BufferedImage3Ptr projections);
			
			void setShowOption(StaticOfflineResultDisplayParameter opt);
			void setSegmentationParameter(StaticOfflineSegmentationParameter param);
			void setGeometryParameter(StaticOfflineGeometryParameter param);

			void setProjectionDisplayIndex(int pos);

			void resize();
			void render();

			rg::rad::OfflineGeoCalibrationResultsPtr getResult();

			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();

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
			bool isRunning();
			bool isPreviewRunning();

		public:
			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();
			RgSignal<void()>& finishedEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();


			RgSignal<void(const int&)>& projectionChangedEvent();

		protected:
			StaticOfflineCalibrator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}