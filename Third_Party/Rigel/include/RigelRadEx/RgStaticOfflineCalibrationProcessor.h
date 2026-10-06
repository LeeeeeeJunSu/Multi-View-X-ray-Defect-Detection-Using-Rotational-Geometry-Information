#pragma once
#include "RgOfflineCalibrationProcessor.h"
#include "RigelRad/RgOfflineGeoCalibration.h"
#include "RgStaticOfflineSegmentationParameter.h"
#include "RgStaticOfflineGeometryParameter.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineCalibrationProcessor);
		class RIGELRADEX_API StaticOfflineCalibrationProcessor : public OfflineCalibrationProcessor<OfflineGeoCalibrationResults>
		{
		public:
			using Self = StaticOfflineCalibrationProcessor;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(StaticOfflineCalibrationProcessor);
			rgNewMacro(Self);

		protected:
			StaticOfflineCalibrationProcessor();

		public:
			virtual ~StaticOfflineCalibrationProcessor();

		public:
			void setSegmentationParameter(const rg::rad::StaticOfflineSegmentationParameter& param);
			void setGeometryParameter(const rg::rad::StaticOfflineGeometryParameter& param);

		public:
			ResultPtr execute(Win32Event& stopHandle) override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
