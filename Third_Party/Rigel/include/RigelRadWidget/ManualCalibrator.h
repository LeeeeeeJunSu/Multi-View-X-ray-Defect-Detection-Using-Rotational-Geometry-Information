#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelRadEx/RgRadExDef.h"
#include "RIgelRadEx/RgPreviewManualGeometryCalibrationResult.h"
namespace rg
{
	rgPointerDeclaration(Command);

	namespace viz
	{
		rgPointerDeclaration(InteractorStyle);
		class GraphicCollection;
	}
	namespace rad
	{
		class RIGELRADWIDGET_API ManualCalibrationParameter
		{
		public:
			ManualCalibrationParameter();
			virtual ~ManualCalibrationParameter() {}

		public:
			rg::rad::GeoCalFactor factor;
			float begin;
			float end;
			float step;


			bool shortScan;
			bool localScan;
			bool offsetScan;
			bool fdkWeighting;
			float dispacedCenter;
			bool absolute;
			int thickness;

			rg::ImageInfo<3>::Pointer roiInfo;
			rg::rad::ThreeDGeometryPtr geometry;
			rg::ComputationDevicesPtr devices;
			RgImage3fPtr projections;
			RgImage3usPtr transmissions;
		};

		class RIGELRADWIDGET_API ManualCalibrator
		{
		public:
			using Self = ManualCalibrator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(ManualCalibrator);

		public:
			virtual~ManualCalibrator();

		public:
			void initialize(HWND display1, HWND display2, HWND display3, HWND pixelmap);
			void setParameter(ManualCalibrationParameter param);

			void focusMeasure();
			void displayImage(int idx);
			void render();

			std::vector<float> getFocuslist();
			std::vector<float> getValuelist();

			uint numResults();
			float getCurrentOffset();
			float getCurrentFocus();
			bool isRunning();
			bool isPreviewRunning();

			void fitImage(uint view);
			void centerImage(uint view);
			void antialiasing(bool anti);
			bool antialiasing();

			void clearFocusMeasure();

			rg::ImageInfo<3>::Pointer getMeasureROIInfo();
			PreviewManualGeometryCalibrationResult<float>::Pointer getResult();

			void interacting(uint view, rg::viz::InteractorStylePtr interactor);
			void clearGraphic(rg::String groupName);
			void deleteSelectedGraphics(rg::String groupName);

			RgImage2fPtr getImage(uint view);
			RgImage2fPtr getroiImage();

			void setText(int idx, rg::String txt);
			void clearResults();
		public:
			void execute(Win32Event& stopHandle);

		public:
			RgSignal<void()>& finishedEvent();
			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();
			RgSignal<void()>& measureCompletedEvent();
			RgFastSignal<void(const uint& view, rg::viz::GraphicCollection*&)>& DraggingEvent();
			RgFastSignal<void(const uint& view, rg::viz::GraphicCollection*&)>& DraggingStoppedEvent();

		protected:
			ManualCalibrator();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
