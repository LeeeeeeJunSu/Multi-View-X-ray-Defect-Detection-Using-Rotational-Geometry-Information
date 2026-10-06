#pragma once
#include "RigelRadEx/RgDualCirclePhantomEstimator.h"
#include "RigelRadEx/RgDualCircleGeometryCalibrationPhantom.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCirclePhantomDefinition);
		class RIGELRADWIDGET_API DualCirclePhantomDefinition
		{
		public:
			using Self = DualCirclePhantomDefinition;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DualCirclePhantomDefinition);

		public:
			DualCirclePhantomDefinition();
			virtual ~DualCirclePhantomDefinition();
			enum ViewerMode { Volume, Projection };

		public:
			void initialize(HWND display, HWND pixelmap);
			bool initialized() const;
			void setData(rg::ComputationDevicesPtr devices, bool local_scan = false, bool short_scan = false, bool offset_scan = false);
			void setTransmissionStack(RgImage3usPtr stack);
			void setGeometry(rg::rad::ThreeDGeometryPtr geometry);
			void setThreshold(float val);
			void setNumberOfBalls(size_t num_balls);			

		public:
			void render();
			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();

		public:
			void setSliceDisplayIndex(int pos);
			void setViewerMode(ViewerMode mode);
			void showBallPosition(const RgPoint3f& pos);

		public:
			void execute(rg::Win32Event& stop_handle);
			
			rg::rad::DualcirclePhantomEstimationResultPtr getEstimationResult() const;
			rg::rad::DualCircleGeometryCalibrationPhantomPtr getPhantom() const;

			bool isRunning() const;
			bool isPreviewRunning() const;
			bool isReconRunning() const;

		public:
			RgSignal<void(const int&)>& sliceChangedEvent() const;
			RgSignal<void(const float&)>& progressEvent() const;
			RgSignal<void(std::exception_ptr&)>& errorEvent() const;
			RgSignal<void(const rg::String&)>& descriptionEvent() const;
			RgSignal<void(RgImage3fPtr&)>& reconFinishedEvent() const;
			RgSignal<void()>& executionFinishedEvent() const;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
