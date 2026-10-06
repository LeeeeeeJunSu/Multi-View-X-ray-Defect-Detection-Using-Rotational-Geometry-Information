#pragma once



namespace rg
{
	namespace rad
	{
		class RIGELRAD_API UniformScatterCorrection
		{
		public:
			static void execute(Image<ushort, 2>* transmissionImage, float AirLevel, float ScatterToPrimaryRatio, Image<ushort, 2>* output, Stream* s = nullptr);
		};
	}
}




inline void rgUniformScatterCorrection(rg::Image<ushort, 2>* transmissionImage, float AirLevel, float ScatterToPrimaryRatio, rg::Image<ushort, 2>* output, rg::Stream* s = nullptr)
{rg::rad::UniformScatterCorrection::execute(transmissionImage, AirLevel, ScatterToPrimaryRatio, output, s);}