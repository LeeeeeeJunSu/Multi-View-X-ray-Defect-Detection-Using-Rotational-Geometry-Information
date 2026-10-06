#pragma once

#include "RigelRadEx/RgCalibrationPhantomBallDetector.h"

namespace rg
{
	rgPointerDeclaration(ComputationDevices);

	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);

		enum class PhantomDefinitionMode
		{
			Volume, Projection
		};
		class RIGELRADWIDGET_API DynamicOfflinePhantomDefinition
		{
		public:
			using Self = DynamicOfflinePhantomDefinition;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DynamicOfflineCalibrator);

		public:
			virtual ~DynamicOfflinePhantomDefinition();

		public:
			void initialize(HWND display, HWND pixelmap);
			void setData(rg::ComputationDevicesPtr devs, bool localScan = false, bool shortScan = false, bool offsetScan = false);
			void setTransmissionStack(RgImage3usPtr transmissionStack);
			void setGeometry(rg::rad::ThreeDGeometryPtr geometry);
			void setThreshold(float val);
			void setPhantom(rg::rad::OfflineGeoCalibrationPhantomPtr phantom);
			void setBallDetectorParameter(rg::rad::CalibrationPhantomBallDetectorParameter param);
		public:
			void setDefinitionMode(PhantomDefinitionMode defMode);
			void setProjectionDisplayIndex(int pos);
			void showPhantomPos(float x, float y, float z);

			rg::VectorXf findPhantomPosition(rg::rad::CalibrationPhantomBallDetectorParameter param) const;

			void render();

			void execute(Win32Event& stopHandle);
			rg::rad::OfflineGeoCalibrationPhantomPtr getResult();
			float getBallSize(int idx);
			bool isRunning();
			bool isPreviewRunning();
			bool isReconRunning();

			void setTransform(rg::VectorXf transform);
		public:
			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();

		public:
			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();
			RgSignal<void()>& finishedEvent();

			RgSignal<void(RgImage3fPtr&)>& reconFinishedEvent();

			RgSignal<void(const int&)>& projectionChangedEvent();

		protected:
			DynamicOfflinePhantomDefinition();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;

		};

	}
}