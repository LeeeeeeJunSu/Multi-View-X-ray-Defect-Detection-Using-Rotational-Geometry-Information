///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageRandomNumGenerator.h

#pragma once



namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	A random number is generated and stored in an N-dimensional image object. 
	/// 		The distribution of generated random numbers is determined according to various types of probability distributions. 
	/// 		This class generates images of random numbers that follow three probability distributions : 
	/// 		Normal distribution, Uniform distribution, and Poisson distribution.
	///
	/// @tparam	Dim	Dimension of Image

	template <uint Dim>
	class RIGELIMAGEPROCESSING_API ImageRandomNumGenerator
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Generates an image of random numbers following a normal distribution.
		/// @image html "ip_rand_normal.png"
		/// @image latex "ip_rand_normal.png" width=0.7\textwidth
		///
		/// @param 		   	stddev	The standard deviation of normal distribution.
		/// @param 		   	mean  	The mean of normal distribution.
		/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
		/// @param         	output	Output image filled with generated random numbers.

		static void normalDistribution(float stddev, float mean, unsigned long long seed, Image<float, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Generates an image of random numbers following a uniform distribution.
		/// @image html "ip_rand_uniform.png"
		/// @image latex "ip_rand_uniform.png" width=0.7\textwidth
		///
		/// @param 		   	minVal	The minimum value of random number.
		/// @param 		   	maxVal	The maximum value of random number.
		/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
		/// @param         	output	Output image filled with generated random numbers.

		static void uniformDistribution(float minVal, float maxVal, unsigned long long seed, Image<float, Dim>* output);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Generates an image of random numbers following a Poisson distribution.
		/// 		In the Poisson distribution, both the mean and variance are represented by Lambda. Therefore, we can create a distribution by controlling a single parameter, Lambda .
		/// @image html "ip_rand_poisson.png"
		/// @image latex "ip_rand_poisson.png" width=0.7\textwidth
		///
		/// @param 		   	lambda	The lambda.
		/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
		/// @param         	output	Output image filled with generated random numbers.

		static void poissonDistribution(float lambda, unsigned long long seed, Image<float, Dim>* output);
	};
}






///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a normal distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	stddev	The standard deviation of normal distribution.
/// @param 		   	mean  	The mean of normal distribution.
/// @param         	output	Output image filled with generated random numbers.
/// @sa rg::ImageRandomNumGenerator

template <uint Dim>
void rgImageNormalDistribution(float stddev, float mean, rg::Image<float, Dim>* output){
	rg::ImageRandomNumGenerator<Dim>::normalDistribution(stddev, mean, 0, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a normal distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	stddev	The standard deviation of normal distribution.
/// @param 		   	mean  	The mean of normal distribution.
/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	output	Output image filled with generated random numbers.
/// 						
/// @sa rg::ImageRandomNumGenerator

template <uint Dim>
void rgImageNormalDistribution(float stddev, float mean, unsigned long long seed, rg::Image<float, Dim>* output){
	rg::ImageRandomNumGenerator<Dim>::normalDistribution(stddev, mean, seed, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a normal distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	stddev 	The standard deviation of normal distribution.
/// @param 		   	mean   	The mean of normal distribution.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageNormalDistribution(float stddev, float mean, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0){
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::normalDistribution(stddev, mean, 0, img.get());
	return img;
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a normal distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	stddev 	The standard deviation of normal distribution.
/// @param 		   	mean   	The mean of normal distribution.
/// @param 		   	seed   	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageNormalDistribution(float stddev, float mean, unsigned long long seed, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::normalDistribution(stddev, mean, seed, img.get());
	return img;
}







///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates a random number between [min, max] following a uniform distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	minVal	The minimum value of random number.
/// @param 		   	maxVal	The maximum value of random number.
/// @param         	output	Output image filled with generated random numbers.
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
void rgImageUniformDistribution(float minVal, float maxVal, rg::Image<float, Dim>* output) {
	rg::ImageRandomNumGenerator<Dim>::uniformDistribution(minVal, maxVal, 0, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates a random number between [min, max] following a uniform distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	minVal	The minimum value of random number.
/// @param 		   	maxVal	The maximum value of random number.
/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	output	Output image filled with generated random numbers.
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
void rgImageUniformDistribution(float minVal, float maxVal, unsigned long long seed, rg::Image<float, Dim>* output) {
	rg::ImageRandomNumGenerator<Dim>::uniformDistribution(minVal, maxVal, seed, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates a random number between [min, max] following a uniform distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	minVal 	The minimum value of random number.
/// @param 		   	maxVal 	The maximum value of random number.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageUniformDistribution(float minVal, float maxVal, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0) {
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::uniformDistribution(minVal, maxVal, 0, img.get());
	return img;
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates a random number between [min, max] following a uniform distribution.
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	minVal 	The minimum value of random number.
/// @param 		   	maxVal 	The maximum value of random number.
/// @param 		   	seed   	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImageUniformDistribution(float minVal, float maxVal, unsigned long long seed, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::uniformDistribution(minVal, maxVal, seed, img.get());
	return img;
}







///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a Poisson distribution.
/// 		In the Poisson distribution, both the mean and variance are represented by Lambda. Therefore, we can create a distribution by controlling a single parameter, Lambda .
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	lambda	The lambda.
/// @param         	output	Output image filled with generated random numbers.
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
void rgImagePoissonDistribution(float lambda, rg::Image<float, Dim>* output) {
	rg::ImageRandomNumGenerator<Dim>::poissonDistribution(lambda, 0, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a Poisson distribution.
/// 		In the Poisson distribution, both the mean and variance are represented by Lambda. Therefore, we can create a distribution by controlling a single parameter, Lambda .
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	lambda	The lambda.
/// @param 		   	seed  	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	output	Output image filled with generated random numbers.
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
void rgImagePoissonDistribution(float lambda, unsigned long long seed, rg::Image<float, Dim>* output) {
	rg::ImageRandomNumGenerator<Dim>::poissonDistribution(lambda, seed, output);
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a Poisson distribution.
/// 		In the Poisson distribution, both the mean and variance are represented by Lambda. Therefore, we can create a distribution by controlling a single parameter, Lambda .
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	lambda 	The lambda.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImagePoissonDistribution(float lambda, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0) {
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::poissonDistribution(lambda, 0, img.get());
	return img;
}

///-------------------------------------------------------------------------------------------------
///  @ingroup IPFunction
/// @brief	Generates an image of random numbers following a Poisson distribution.
/// 		In the Poisson distribution, both the mean and variance are represented by Lambda. Therefore, we can create a distribution by controlling a single parameter, Lambda .
///
/// @tparam	Dim	Dimension of image.
/// 			
/// @param 		   	lambda 	The lambda.
/// @param 		   	seed   	The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as The seed of random number generator. If you enter the same value in Seed, you get the same Random number sequence. If 0 is entered, the current time is used as the Seed.
/// @param         	size   	The size of image to create.
/// @param 		   	memType	Type of the memory.
/// @param 		   	devID  	Identifier for the device.
///
/// @return	A rg::Image&lt;float,Dim&gt; object pointer of output image..
/// 						
/// @sa rg::ImageRandomNumGenerator


template <uint Dim>
typename rg::Image<float, Dim>::Pointer rgImagePoissonDistribution(float lambda, unsigned long long seed, const rg::Size<uint, Dim>& size, RgMemType memType, int devID = 0)
{
	typename rg::Image<float, Dim>::Pointer img = rg::Image<float, Dim>::New(memType, size, devID);
	rg::ImageRandomNumGenerator<Dim>::poissonDistribution(lambda, seed, img.get());
	return img;
}