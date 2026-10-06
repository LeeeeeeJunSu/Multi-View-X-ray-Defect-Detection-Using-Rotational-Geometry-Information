#pragma once
#include "RigelRadEx/RgDualCircleOfflineParameter.h"
#include "RigelRadEx/RgDualCircleGeometryCalibrationResult.h"
#include "RigelRadEx/RgDynamicOfflineParameter.h"
#include "RigelRadEx/RgDynamicOfflineGeoCalibration.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCircleOfflineCalibrator);
		class RIGELRADWIDGET_API DualCircleOfflineCalibrator
		{
		public:
			using Self = DualCircleOfflineCalibrator;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(DualCircleOfflineCalibrator);

		protected:
			DualCircleOfflineCalibrator();

		public:
			virtual ~DualCircleOfflineCalibrator();

		public:
			void initialize(HWND display, HWND pixelmap);
			void setProjectionStack(RgImage3usPtr proj_stack);
			void setParameter(const rg::rad::DualCircleOfflineParameter& param, bool raise_preview_evt = true);
			void setProjectionDisplayIndex(int pos);

			void setOptimizeCalibratedGeometry(bool val);
			void setPhantomTransform(rg::VectorXf transform);
			void setDynamicParameter(const rg::rad::DynamicOfflineParameter& param);

			void resize();
			void render();
			bool isRunning();
			bool isPreviewRunning();

			void fitImage();
			void centerImage();
			void antialiasing(bool anti);
			bool antialiasing();

		public:
			void execute(Win32Event& stopHandle);
			rg::rad::DualCircleGeometryCalibrationResultListPtr getResult();
			rg::rad::DynamicOfflineGeoCalibrationResultPtr getDynamicResult();
			rg::rad::ThreeDGeometryPtr getCalibratedGeometry() const;
			rg::rad::ThreeDGeometryPtr getOptimizedGeometry() const;

		public:
			void graphicInteractionLine();
			void graphicInteractionHorizontalline();
			void graphicInteractionVerticalline();
			void graphicInteractionBox();
			void graphicInteractionCircle();
			void removeSelectedGraphics();

			RgSignal<void(const float&)>& progressEvent();
			RgSignal<void(std::exception_ptr&)>& errorEvent();
			RgSignal<void(const rg::String&)>& descriptionEvent();
			RgSignal<void()>& finishedEvent();
			RgSignal<void(const int&)>& projectionChangedEvent();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
