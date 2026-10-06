///-------------------------------------------------------------------------------------------------
/// @file	RigelImageProcessing\RgImageMovingAverage.h

#pragma once






namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup IPClass
	/// @brief	 <a href="https://en.wikipedia.org/wiki/Moving_average" target="_blank">A moving average</a> is commonly 
	/// 		used with time series data to smooth out short-term fluctuations and highlight longer-term trends or cycles. 
	/// 		It is mainly used as a method of effectively removing noise when a continuous image sequence is continuously 
	/// 		acquired from a detector or camera.
	/// 		In the figure below, Sample Index can be regarded as the index of images taken over time. For example, below is 
	/// 		a list of values at a specific pixel over time. The averaged pixel value of index 13 is obtained from the average 
	/// 		of the previous 4 values.
	/// 		 A moving average (rolling average or running average) is a calculation to analyze data points
	/// 		by creating a series of averages of different subsets of the full data set.
	/// 		Given a series of numbers and a fixed subset size, the first element of the moving average is 
	/// 		obtained by taking the average of the initial fixed subset of the number series. Then the subset 
	/// 		is modified by "shifting forward"; that is, excluding the first number of the series and including 
	/// 		the next value in the subset.
	/// 		
	/// @image html "ip_moving_average_signal_data.png"
	/// @image latex "ip_moving_average_signal_data.png" width=1.0\textwidth
	/// 	   
	/// @image html "ip_moving_average_signal_pattern.png"
	/// @image latex "ip_moving_average_signal_pattern.png" width=0.8\textwidth
	/// 
	/// @tparam	InputImagePixelType		Type of the input image pixel type.
	/// @tparam	OutputImagePixelType	Type of the output image pixel type.

	template <typename InputImagePixelType, typename OutputImagePixelType = InputImagePixelType>
	class RIGELIMAGEPROCESSING_API ImageMovingAverage
	{
	public:
		using InputImageType = Image<InputImagePixelType, 2>;		///< Input Image type
		using OutputImageType = Image<OutputImagePixelType, 2>;		///< Output Image type

	public:
		/// @brief	Default constructor
		ImageMovingAverage();

		/// @brief	Destructor
		~ImageMovingAverage();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initializes this object
		///
		/// @param 		   	maxAverage	The maximum average. For moving average, at least as many buffers as the set number of averages must be allocated in advance. To do this, set the maximum number of buffers that can be used later to prevent reallocation.
		/// @param         	size	  	The size of image.
		/// @param 		   	memType   	Type of the memory. (Host or GPU)
		/// @param 		   	devID	  	Identifier for the device.

		void initialize(uint maxAverage, RgSize2u& size, RgMemType memType, int devID);

		/// @brief	Clean up
		void cleanUp();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initialized this object
		///
		/// @return	True if it is initialized

		bool initialized() const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets maximum average count
		///
		/// @return	The maximum average count.

		uint getMaximumAverageCount() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size ofimage
		///
		/// @return	The size of image.

		RgSize2u getSize() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets memory type
		///
		/// @return	The memory type.

		RgMemType getMemType() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets device identifier
		///
		/// @return	The device identifier.

		int getDeviceID() const;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Starts a moving average and returns the number of images accumulated for the average. 
		/// 		After a sufficient amount of time has elapsed, the set average is returned, but if the number 
		/// 		of images corresponding to the set average has not yet been obtained, the number of images used 
		/// 		for the average so far is returned.
		///
		/// @return	The number of images accumulated for the average.

		uint accumulatedImageCount() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Returns the number of set averages.
		///
		/// @return	The number of set averages.

		uint getAverage() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets an number of average
		///
		/// @param	val	The number of averages to set

		void setAverage(uint val) const;


		/// @brief	Resets this object
		/// 		Initialize the cumulative count so far to 0 and the acquired images to 0.
		void reset();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Executes moving average
		/// 		Adds a new input image sequence.The output image becomes an image averaged using the set number 
		/// 		of averages including the images added together.
		/// 		Typically, the output image is often in the same format as the input image, 
		/// 		but other image formats are acceptable.
		///
		/// @param         	img		   	The image.
		/// @param         	outputImage	The output image.

		void execute(Image<InputImagePixelType, 2>* img, Image<OutputImagePixelType, 2>* outputImage);

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
