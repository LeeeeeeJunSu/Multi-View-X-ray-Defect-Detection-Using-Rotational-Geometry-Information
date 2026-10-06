#pragma once




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);
		rgPointerDeclaration(XraySpectrum);
		rgPointerDeclaration(Material);

		template <typename T>
		class RIGELRAD_API PolychromaticForwardProjection
		{
		public:
			static double execute(
				std::vector<uchar> matIdxList,
				std::vector<float> thicknessList,
				XraySpectrumPtr spectrum,
				std::vector<MaterialPtr>& materialList,
				rg::rad::XraySpectrumPtr output_spectrum);

			static void execute(Image<uchar, 3>* index, XraySpectrumPtr spectrum, std::vector<MaterialPtr>& materialList, ThreeDGeometry* geometry, Image<T, 2>* outputProjection);
		};
	}
}

// inline: 헤더에 정의된 비템플릿 자유 함수이므로 여러 TU 에 포함될 때 ODR(LNK2005) 위반을 막는다.
inline double rgPolychromaticForwardProjection(
	std::vector<uchar> matIdxList,
	std::vector<float> thicknessList,
	rg::rad::XraySpectrumPtr spectrum,
	std::vector<rg::rad::MaterialPtr>& materialList,
	rg::rad::XraySpectrumPtr output_spectrum = nullptr)
{
	return rg::rad::PolychromaticForwardProjection<float>::execute(matIdxList, thicknessList, spectrum, materialList, output_spectrum);
}

template <typename T>
inline void rgPolychromaticForwardProjection(rg::Image<uchar, 3>* index, rg::rad::XraySpectrumPtr spectrum, std::vector<rg::rad::MaterialPtr>& materialList, rg::rad::ThreeDGeometry* geometry, rg::Image<T, 2>* outputProjection)
{
	rg::rad::PolychromaticForwardProjection<T>::execute(index, spectrum, materialList, geometry, outputProjection);
}