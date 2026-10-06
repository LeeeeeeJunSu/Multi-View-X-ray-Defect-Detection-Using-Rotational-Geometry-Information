#pragma once



namespace rg
{
	enum class APDBatteryPosition
	{
		Top,
		Bottom,
		Auto,
	};

	template <typename T>
	class RIGELIMAGEPROCESSING_API ImageAPDForBattery
	{
	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes Adaptive Patch Based Denoising For Battery
		///
		/// @param  inputImage   	The input image
		/// @param 	minNoiseLevel	Enter the minimum level to be judged as noise. Generally, a standard deviation value of flat areas within an image is adequate.
		/// 
		/// @param 	maxNoiseLevel	Enter the maximum level to be judged as noise. Generally, a standard deviation value of flat areas within an image is adequate.
		/// 
		/// @param 	minSearchingRadius	The minimum size of "searching window" is the larger area within which the algorithm searches for patches similar to the current patch being denoised. This window typically surrounds the pixel or patch under consideration. The size of the searching window determines the range over which the algorithm looks for similarities. For instance, a window might be significantly larger than the patch size, like 21x21 or 31x31 pixels, encompassing a broad area around the pixel.
		///							@li Larger searching windows allow for more comprehensive searching for similar patches, which can be particularly useful for highly textured or varied images, enhancing the denoising quality.However, it increases computational cost significantly.
		///							@li Smaller searching windows reduce the computational loadand might be sufficient for images with less texture diversity or for applications where computational efficiency is critical.
		/// 
		/// @param 	maxSearchingRadius
		/// 
		/// @param 	attenuationImage	
		/// 
		/// @param  outputImage  	The output image.
		static void execute(Image<T, 2>* inputImage, 
			float minNoiseLevel, 
			float maxNoiseLevel,
			int searchingRadius,
			bool attenuationImage, 
			APDBatteryPosition position,
			Image<T, 2>* outputImage, Stream* s);
	};
}




template <typename T>
void rgImageAPDForBattery(
	rg::Image<T, 2>* inputImage, 
	float minNoiseLevel,
	float maxNoiseLevel,
	int searchingRadius,
	bool attenuationImage, 
	rg::APDBatteryPosition position,
	rg::Image<T, 2>* outputImage, 
	rg::Stream* s = nullptr)
{
	rg::ImageAPDForBattery<T>::execute(inputImage, minNoiseLevel, maxNoiseLevel, searchingRadius, attenuationImage, position, outputImage, s);
}

template <typename T>
typename rg::Image<T, 2>::Pointer rgImageAPDForBattery(
	rg::Image<T, 2>* inputImage,
	float minNoiseLevel,
	float maxNoiseLevel,
	int searchingRadius,
	bool attenuationImage,
	rg::APDBatteryPosition position, 
	rg::Stream* s = nullptr)
{
	typename rg::Image<T, 2>::Pointer outputImage = inputImage->copy(RgCopyNoPixels);
	rgImageAPDForBattery(inputImage, minNoiseLevel, maxNoiseLevel, searchingRadius, attenuationImage, position, outputImage.get(), s);
	return outputImage;
}