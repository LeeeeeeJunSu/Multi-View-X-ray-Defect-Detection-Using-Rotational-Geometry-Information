#pragma once
#include "RgOfflineCalibrationProcessor.h"
#include "RgDynamicOfflineGeoCalibration.h"
#include "RgDynamicOfflineParameter.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DynamicOfflineCalibrationProcessor);
		class RIGELRADEX_API DynamicOfflineCalibrationProcessor : public OfflineCalibrationProcessor<DynamicOfflineGeoCalibrationResult>
		{
		public:
			using Self = DynamicOfflineCalibrationProcessor;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DynamicOfflineCalibrationProcessor);
			rgNewMacro(Self);

		protected:
			DynamicOfflineCalibrationProcessor();

		public:
			virtual ~DynamicOfflineCalibrationProcessor();

		public:
			void setSegmentationParameter(const rg::rad::DynamicOfflineParameter& param);
			void setPhantomData(rg::rad::OfflineGeoCalibrationPhantomPtr phantom);
			void setTransform(rg::VectorXf transform);

		public:
			ResultPtr execute(Win32Event& stopHandle) override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
