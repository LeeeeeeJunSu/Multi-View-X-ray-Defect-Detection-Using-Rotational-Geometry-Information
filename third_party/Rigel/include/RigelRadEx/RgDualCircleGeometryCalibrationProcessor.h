#pragma once
#include "RgOfflineCalibrationProcessor.h"
#include "RgDualCircleGeometryCalibrationResult.h"
#include "RgDualCircleOfflineParameter.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCircleGeometryCalibrationProcessor);
		class RIGELRADEX_API DualCircleGeometryCalibrationProcessor : public OfflineCalibrationProcessor<DualCircleGeometryCalibrationResultList>
		{
		public:
			using Self = DualCircleGeometryCalibrationProcessor;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleGeometryCalibrationProcessor);
			rgNewMacro(Self);

		protected:
			DualCircleGeometryCalibrationProcessor();

		public:
			virtual ~DualCircleGeometryCalibrationProcessor();

		public:
			void setParameter(const rg::rad::DualCircleOfflineParameter& param);
			ResultPtr execute(Win32Event& stopHandle) override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
