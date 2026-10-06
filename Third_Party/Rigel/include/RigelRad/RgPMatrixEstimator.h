#pragma once



namespace rg 
{
	namespace rad
	{
		class RIGELRAD_API PMatrixEstimator
		{
		public:
			static RgMatrix3x4f execute(const std::vector<RgPoint3f>& features3D, const std::vector<RgPoint2f>& features2D);
		};
	}
}



RIGELRAD_API RgMatrix3x4f rgPMatrixEstimator(const std::vector<RgPoint3f>& features3D, const std::vector<RgPoint2f>& features2D);