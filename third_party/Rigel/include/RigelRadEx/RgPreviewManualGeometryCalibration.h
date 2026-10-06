#pragma once
#include "RgPreviewManualGeometryCalibrationResult.h"


namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API PreviewManualGeometryCalibration : public Object
		{
		public:
			using Self = PreviewManualGeometryCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewManualGeometryCalibration);
			rgNewMacro(Self);

		public:
			void setComputationDevices(ComputationDevicesPtr val);
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setProjectionStack(rg::Image<T, 3>* val);
			void setTransmissionStack(rg::Image<ushort, 3>* val);
			void setPreviewRoiInfo(rg::ImageInfo<3>* val);

			void setShortScan(bool val);
			void setOffsetScan(bool val);
			void setLocalScan(bool val);
			void setFDKWeighting(bool val);
			void setDisplacedCenter(float val);
			void setAbsolute(bool val);
			void setThickness(int thick);
			void setTruncationCorrectionFactor(float val);
			float getTruncationCorrectionFactor()const;

		public:
			RgSignal<void(const rg::String& , const float&)> ProgressEvent;

		public:
			typename PreviewManualGeometryCalibrationResult<T>::Pointer  execute(GeoCalFactor factor, float minVal, float maxVal, float step, rg::Win32Event& stopEvent);

		public:
			virtual ~PreviewManualGeometryCalibration();

		private:
			PreviewManualGeometryCalibration();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}