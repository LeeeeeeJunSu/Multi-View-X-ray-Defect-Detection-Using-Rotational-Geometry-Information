#pragma once
#include "RgObjectScatterCorrectionParameter.h"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ObjectScatterCorrection);

		class RIGELRADEX_API ObjectScatterCorrectionScratchBuffer : public Object
		{
		public:
			using Self = ObjectScatterCorrectionScratchBuffer;
			using Pointer = std::shared_ptr<Self>;
			static Pointer New(RgImage2us* transmission, uint downsamplingFactor) { return Pointer(new Self(transmission, downsamplingFactor)); }
			static Pointer New(RgImage2f* transmission, uint downsamplingFactor) { return Pointer(new Self(transmission, downsamplingFactor)); }
			static Pointer New(RgImage2h* transmission, uint downsamplingFactor) { return Pointer(new Self(transmission, downsamplingFactor)); }

		public:
			virtual ~ObjectScatterCorrectionScratchBuffer();

		private:
			ObjectScatterCorrectionScratchBuffer(RgImage2us* transmission, uint downsamplingFactor);
			ObjectScatterCorrectionScratchBuffer(RgImage2f* transmission, uint downsamplingFactor);
			ObjectScatterCorrectionScratchBuffer(RgImage2h* transmission, uint downsamplingFactor);

		public:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		class RIGELRADEX_API ObjectScatterCorrection : public Object
		{
		public:
			static void execute(RgImage3us* transmissionStack, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage3us* correctedTransmission);
			static void execute(RgImage3f* projectionStack, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage3f* correctedProjection);
			static void execute(RgImage3h* projectionStack, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage3h* correctedProjection);

			static void execute(RgImage2us* transmission, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage2us* correctedTransmission, ObjectScatterCorrectionScratchBuffer* buffer);
			static void execute(RgImage2f* projection, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage2f* correctedProjection, ObjectScatterCorrectionScratchBuffer* buffer);
			static void execute(RgImage2h* projection, ObjectScatterCorrectionParameter* param, uint downsamplingFactor, float scatterKernelScaleFactor, float scatterFreeThreshold, RgImage2h* correctedProjection, ObjectScatterCorrectionScratchBuffer* buffer);
		};
	}
}