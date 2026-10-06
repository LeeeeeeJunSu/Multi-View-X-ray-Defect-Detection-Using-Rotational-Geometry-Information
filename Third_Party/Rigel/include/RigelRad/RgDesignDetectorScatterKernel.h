#pragma once


namespace rg
{
	namespace rad
	{
		class RIGELRAD_API DesignDetectorScatterKernel
		{
		public:
			static RgImage2fPtr execute(BufferedImage<2>* info, float sigma, float scatterRatio);
		};
	}
}

