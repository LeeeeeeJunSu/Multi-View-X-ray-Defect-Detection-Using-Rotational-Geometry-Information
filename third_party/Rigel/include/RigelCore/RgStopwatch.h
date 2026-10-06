///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgStopwatch.h

#pragma once



namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A Stopwatch api.
	class RIGELCORE_API Stopwatch
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	bStart	(Optional) True to start.

		Stopwatch(bool bStart = false);

		/// @brief	Destructor
		~Stopwatch();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the elapsed seconds
		///
		/// @return	The elapsed seconds.

		__declspec(property(get = getElapsedSeconds))	double ElapsedSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets elapsed seconds
		///
		/// @return	The elapsed seconds.

		double	getElapsedSeconds();


		inline double	getElapsedMilliSeconds() {return getElapsedSeconds()*1000.0;}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the average seconds
		///
		/// @return	The average seconds.

		__declspec(property(get = getAverageSeconds))	double AverageSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets average seconds
		///
		/// @return	The average seconds.

		double	getAverageSeconds();

		inline double	getAveragedMilliSeconds() { return getAverageSeconds()*1000.0; }

	public:
		/// @brief	Starts this timer
		void	start();

		/// @brief	Stops this timer. However, the internal timer data is not initialized. 
		/// 		After that, if start() is executed, the timer can continue to proceed.
		/// 		If you want to restart the timer after resetting it, you must call the restart() function.
		void	stop();

		/// @brief	Resets this timer.
		/// 		Initializes internal timer data.
		void	reset();

		/// @brief	Restarts this object
		/// 		After initializing the internal timer object, the timer is started. 
		/// 		It is the same as calling reset() and start() respectively.
		void	restart();	

	private:
		bool	m_running;  
		__int64 m_startTime;	
		double	m_freq;
		double	m_elapsedTime;  
		double	m_totalTime;	
		int		m_clockSessions;
	};
}
