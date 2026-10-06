///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgTime.h

#pragma once



namespace rg
{

	class TimeSpan;

	/// @ingroup CoreClass
	/// @brief	A Time api.
	class RIGELCORE_API Time
	{
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets current time
		///
		/// @return	The current time.

		static const Time getCurrentTime();

	public:
		/// @brief	Values that represent time status
		enum TimeStatus {	
			valid = 0,		///< Valid
			invalid = 1,	///< invalid
			null = 2		///< null
		};

		/// @brief	Default constructor
		Time();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	dateSrc	The date source.

		Time(const Time &dateSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	dateSrc	The date source.

		Time(const LARGE_INTEGER dateSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	systimeSrc	The systime source.

		Time(const SYSTEMTIME &systimeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	filetimeSrc	The filetime source.

		Time(const FILETIME &filetimeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	timeSrc	The time source.

		Time(const time_t timeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	nYear  	The year.
		/// @param	nMonth 	The month.
		/// @param	nDay   	The day.
		/// @param	nHour  	The hour.
		/// @param	nMinute	The minute.
		/// @param	nSecond	The second.
		/// @param	nMilli 	(Optional) The milli.
		/// @param	nMicro 	(Optional) The micro.
		/// @param	nNano  	(Optional) The nano.

		Time(int nYear, int nMonth, int nDay, int nHour, int nMinute, int nSecond, int nMilli = 0, int nMicro = 0, int nNano = 0);

		// operators
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	dateSrc	The date source.
		///
		/// @return	A shallow copy of this object.

		const Time& operator=(const Time& dateSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	dateSrc	The date source.
		///
		/// @return	A shallow copy of this object.

		const Time& operator=(const LARGE_INTEGER dateSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	systimeSrc	The systime source.
		///
		/// @return	A shallow copy of this object.

		const Time& operator=(const SYSTEMTIME& systimeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	filetimeSrc	The filetime source.
		///
		/// @return	A shallow copy of this object.

		const Time& operator=(const FILETIME& filetimeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	timeSrc	The time source.
		///
		/// @return	A shallow copy of this object.

		const Time& operator=(const time_t& timeSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than comparison operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the first parameter is less than the second.

		bool operator<(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the first parameter is greater than to the second.

		bool operator>(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than-or-equal comparison operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the first parameter is less than or equal to the second.

		bool operator<=(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator
		///
		/// @param	date	The date.
		///
		/// @return	True if the first parameter is greater than or equal to the second.

		bool operator>=(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	CHighTime math
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		Time operator+(const TimeSpan &dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		Time operator-(const TimeSpan &dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		const Time& operator+=(const TimeSpan dateSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		const Time& operator-=(const TimeSpan dateSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	CHighTimeSpan math
		///
		/// @param	date	The date.
		///
		/// @return	The result of the operation.

		TimeSpan operator-(const Time& date) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a SYSTEMTIME
		///
		/// @return	The result of the operation.

		operator SYSTEMTIME() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a FILETIME
		///
		/// @return	The result of the operation.

		operator FILETIME() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a LARGE_INTEGER
		///
		/// @return	The result of the operation.

		operator LARGE_INTEGER() const { return m_liTime; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a time_t
		///
		/// @return	The result of the operation.

		operator time_t() const { return m_liTime.QuadPart; }

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the status
		///
		/// @return	The status.

		__declspec(property(get = getStatus, put = setStatus))	TimeStatus	Status;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the status
		///
		/// @return	The status.

		TimeStatus getStatus() const { return m_status; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the status
		///
		/// @param	status	The status.

		void	setStatus(TimeStatus status) { m_status = status; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets as system time
		///
		/// @param        	sysTime	The system time.
		///
		/// @return	True if it succeeds, false if it fails.

		BOOL	getAsSystemTime(SYSTEMTIME& sysTime) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the year
		///
		/// @return	The year.

		__declspec(property(get = getYear))	int Year;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the year
		///
		/// @return	The year.

		int		getYear() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the month
		///
		/// @return	The month.

		__declspec(property(get = getMonth))	int	Month;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the month
		///
		/// @return	The month.

		int		getMonth() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the day
		///
		/// @return	The day.

		__declspec(property(get = getDay))	int Day;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the day
		///
		/// @return	The day.

		int		getDay() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the hour
		///
		/// @return	The hour.

		__declspec(property(get = getHour))		int Hour;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the hour
		///
		/// @return	The hour.

		int		getHour() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minute
		///
		/// @return	The minute.

		__declspec(property(get = getMinute))	int Minute;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minute
		///
		/// @return	The minute.

		int		getMinute() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the second
		///
		/// @return	The second.

		__declspec(property(get = getSecond)) int Second;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the second
		///
		/// @return	The second.

		int		getSecond() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the milli second
		///
		/// @return	The milli second.

		__declspec(property(get = getMilliSecond))	int	MilliSecond;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets milli second
		///
		/// @return	The milli second.

		int		getMilliSecond() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the micro second
		///
		/// @return	The micro second.

		__declspec(property(get = getMicroSecond))	int	MicroSecond;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets micro second
		///
		/// @return	The micro second.

		int		getMicroSecond() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the nano second
		///
		/// @return	The nano second.

		__declspec(property(get = getNanoSecond))	int	NanoSecond;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets nano second
		///
		/// @return	The nano second.

		int		getNanoSecond() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the day of week
		///
		/// @return	The day of week.

		__declspec(property(get = getDayOfWeek))	int	DayOfWeek;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets day of week
		///
		/// @return	The day of week.

		int		getDayOfWeek() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the day of year
		///
		/// @return	The day of year.

		__declspec(property(get = getDayOfYear))	int	DayOfYear;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets day of year
		///
		/// @return	The day of year.

		int		getDayOfYear() const;


		// Operation
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets date time
		///
		/// @param	nYear  	The year.
		/// @param	nMonth 	The month.
		/// @param	nDay   	The day.
		/// @param	nHour  	The hour.
		/// @param	nMinute	The minute.
		/// @param	nSecond	The second.
		/// @param	nMilli 	(Optional) The milli.
		/// @param	nMicro 	(Optional) The micro.
		/// @param	nNano  	(Optional) The nano.
		///
		/// @return	An int.

		int		setDateTime(int nYear, int nMonth, int nDay, int nHour, int nMinute, int nSecond, int nMilli = 0, int nMicro = 0, int nNano = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a date
		///
		/// @param	nYear 	The year.
		/// @param	nMonth	The month.
		/// @param	nDay  	The day.
		///
		/// @return	An int.

		int		setDate(int nYear, int nMonth, int nDay);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets a time
		///
		/// @param	nHour	The hour.
		/// @param	nMin 	The minimum.
		/// @param	nSec 	The security.
		///
		/// @return	An int.

		int		setTime(int nHour, int nMin, int nSec);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets frac time
		///
		/// @param	nMilli	The milli.
		/// @param	nMicro	The micro.
		/// @param	nNano 	The nano.
		///
		/// @return	An int.

		int		setFracTime(int nMilli, int nMicro, int nNano);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Formats
		///
		/// @param	pszBuffer 	The buffer.
		/// @param	iBufferLen	Length of the buffer.
		/// @param	pszFormat 	Describes the format to use.
		///
		/// @return	The formatted value.

		LPCWSTR format(LPWSTR pszBuffer, int iBufferLen, LPCWSTR pszFormat) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert this object into a string representation
		///
		/// @return	A rg::String that represents this object.

		rg::String toString() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Initializes this object from the given from string
		///
		/// @param	val	The value.

		void fromString(const rg::String& val);

	private:
		/// @brief	A time format.
		struct _TimeFormat {
			int  nYear; ///< The year
			UINT nMonth;	///< The month
			UINT nDay;  ///< The day
			UINT nHour; ///< The hour
			UINT nMinute;   ///< The minute
			UINT nSecond;   ///< The second
			UINT nMilli;	///< The milli
			UINT nMicro;	///< The micro
			UINT nNano; ///< The nano
			UINT nDayOfYear;	///< The day of year
			UINT nDayOfWeek;	///< The day of week
		};

		static int anMonthDayInYear[13];	///< an month day in year[ 13]

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert time to long
		///
		/// @param 		   	SrcTime   	The source time.
		/// @param        	liDestTime	The destination time.
		///
		/// @return	True if it succeeds, false if it fails.

		static BOOL convertTimeToLongLong(const _TimeFormat  &SrcTime, LARGE_INTEGER &liDestTime);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Convert long to time
		///
		/// @param 		   	liSrcTime	The source time.
		/// @param        	DestTime 	The destination time.
		///
		/// @return	True if it succeeds, false if it fails.

		static BOOL convertLongLongToTime(const LARGE_INTEGER &liSrcTime, _TimeFormat  &DestTime);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Converts this object to a standard format
		///
		/// @param        	tmTempHigh	The time temporary high.
		/// @param        	tmTemp	  	The time temporary.

		static void convertToStandardFormat(_TimeFormat &tmTempHigh, tm &tmTemp);

		///-------------------------------------------------------------------------------------------------
		/// @brief	String helper functions
		///
		/// @param	pszSource	Source for the.
		/// @param	pszSub   	The sub.
		/// @param	nStart   	The start.
		///
		/// @return	The found string.

		static int findStr(LPCWSTR pszSource, LPCWSTR pszSub, size_t nStart);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Replace string
		///
		/// @param	pszDest  	Destination for the.
		/// @param	nDestSize	Size of the destination.
		/// @param	pszMask  	The mask.
		/// @param	pszSource	Source for the.
		///
		/// @return	An int.

		static int replaceStr(LPWSTR pszDest, size_t nDestSize, LPCWSTR pszMask, LPCWSTR pszSource);
		/// @brief	A time span.
		friend class TimeSpan;

	protected:
		/// @brief	An access.
		friend class cereal::access;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Saves
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void save(Archive& archive, const uint version) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Loads
		///
		/// @tparam	Archive	Type of the archive.
		/// @param        	archive	The archive.
		/// @param 		   	version	The version.

		template <typename Archive>
		void load(Archive& archive, const uint version);

	public:
		TimeStatus   m_status;  ///< The status
		LARGE_INTEGER    m_liTime;  ///< The time
	};


	/// @ingroup CoreClass
	/// @brief	A TimeSpan api.
	class RIGELCORE_API TimeSpan
	{
	public:
		/// @brief	Values that represent span status
		enum RgSpanStatus {valid = 0,invalid = 1,null = 2};

		/// @brief	Default constructor
		TimeSpan();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	dateSrcSpan	The date source span.

		TimeSpan(const LONGLONG dateSrcSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	dateSrcSpan	The date source span.

		TimeSpan(const LARGE_INTEGER dateSrcSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Copy constructor
		///
		/// @param	dateSrcSpan	The date source span.

		TimeSpan(const TimeSpan &dateSrcSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	lDays 	The days.
		/// @param	nHours	The hours.
		/// @param	nMins 	The mins.
		/// @param	nSecs 	The seconds.
		/// @param	nMilli	(Optional) The milli.
		/// @param	nMicro	(Optional) The micro.
		/// @param	nNano 	(Optional) The nano.

		TimeSpan(long lDays, int nHours, int nMins, int nSecs, int nMilli = 0, int nMicro = 0, int nNano = 0);


		// operators
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	dateSpanSrc	The date span source.
		///
		/// @return	A shallow copy of this object.

		const TimeSpan& operator=(LARGE_INTEGER dateSpanSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	dateSpanSrc	The date span source.
		///
		/// @return	A shallow copy of this object.

		const TimeSpan& operator=(LONGLONG dateSpanSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Assignment operator
		///
		/// @param	dateSpanSrc	The date span source.
		///
		/// @return	A shallow copy of this object.

		const TimeSpan& operator=(const TimeSpan& dateSpanSrc);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Equality operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the parameters are considered equivalent.

		bool operator==(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Inequality operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the parameters are not considered equivalent.

		bool operator!=(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than comparison operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the first parameter is less than the second.

		bool operator<(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than comparison operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the first parameter is greater than to the second.

		bool operator>(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Less-than-or-equal comparison operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the first parameter is less than or equal to the second.

		bool operator<=(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Greater-than-or-equal comparison operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	True if the first parameter is greater than or equal to the second.

		bool operator>=(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	CHighTimeSpan math
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		TimeSpan operator+(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		TimeSpan operator-(const TimeSpan& dateSpan) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Addition assignment operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		const TimeSpan& operator+=(const TimeSpan dateSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Subtraction assignment operator
		///
		/// @param	dateSpan	The date span.
		///
		/// @return	The result of the operation.

		const TimeSpan& operator-=(const TimeSpan dateSpan);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Negation operator
		///
		/// @return	The result of the operation.

		TimeSpan operator-() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a LARGE_INTEGER
		///
		/// @return	The result of the operation.

		operator LARGE_INTEGER() const { return m_liSpan; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a LONGLONG
		///
		/// @return	The result of the operation.

		operator LONGLONG() const { return m_liSpan.QuadPart; }
		// Operations
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the status
		///
		/// @return	The status.

		__declspec(property(get = getStatus, put = setStatus))	RgSpanStatus	Status;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of days
		///
		/// @return	The total number of days.

		__declspec(property(get = getTotalDays))				LONGLONG	TotalDays;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of hours
		///
		/// @return	The total number of hours.

		__declspec(property(get = getTotalHours))				LONGLONG	TotalHours;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of minutes
		///
		/// @return	The total number of minutes.

		__declspec(property(get = getTotalMinutes))				LONGLONG	TotalMinutes;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of seconds
		///
		/// @return	The total number of seconds.

		__declspec(property(get = getTotalSeconds))				LONGLONG	TotalSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of milli seconds
		///
		/// @return	The total number of milli seconds.

		__declspec(property(get = getTotalMilliSeconds))		LONGLONG	TotalMilliSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of micro seconds
		///
		/// @return	The total number of micro seconds.

		__declspec(property(get = getTotalMicroSeconds))		LONGLONG	TotalMicroSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the total number of nano seconds
		///
		/// @return	The total number of nano seconds.

		__declspec(property(get = getTotalNanoSeconds))			LONGLONG	TotalNanoSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the days
		///
		/// @return	The days.

		__declspec(property(get = getDays))					int			Days;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the hours
		///
		/// @return	The hours.

		__declspec(property(get = getHours))					int			Hours;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minutes
		///
		/// @return	The minutes.

		__declspec(property(get = getMinutes))				int			Minutes;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the seconds
		///
		/// @return	The seconds.

		__declspec(property(get = getSeconds))				int			Seconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the milli seconds
		///
		/// @return	The milli seconds.

		__declspec(property(get = getMilliSeconds))			int			MilliSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the micro seconds
		///
		/// @return	The micro seconds.

		__declspec(property(get = getMicroSeconds))			int			MicroSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the nano seconds
		///
		/// @return	The nano seconds.

		__declspec(property(get = getNanoSeconds))			int			NanoSeconds;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets a value indicating whether the negative
		///
		/// @return	True if negative, false if not.

		__declspec(property(get = isNegative))				BOOL		Negative;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the status
		///
		/// @param	status	The status.

		void setStatus(RgSpanStatus status) { m_status = status; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the status
		///
		/// @return	The status.

		RgSpanStatus getStatus() const { return m_status; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total days
		///
		/// @return	The total days.

		LONGLONG getTotalDays() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total hours
		///
		/// @return	The total hours.

		LONGLONG getTotalHours() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total minutes
		///
		/// @return	The total minutes.

		LONGLONG getTotalMinutes() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total seconds
		///
		/// @return	The total seconds.

		LONGLONG getTotalSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total milli seconds
		///
		/// @return	The total milli seconds.

		LONGLONG getTotalMilliSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total micro seconds
		///
		/// @return	The total micro seconds.

		LONGLONG getTotalMicroSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets total nano seconds
		///
		/// @return	The total nano seconds.

		LONGLONG getTotalNanoSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the days
		///
		/// @return	The days.

		int getDays() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the hours
		///
		/// @return	The hours.

		int getHours() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the minutes
		///
		/// @return	The minutes.

		int getMinutes() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the seconds
		///
		/// @return	The seconds.

		int getSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets milli seconds
		///
		/// @return	The milli seconds.

		int getMilliSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets micro seconds
		///
		/// @return	The micro seconds.

		int getMicroSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets nano seconds
		///
		/// @return	The nano seconds.

		int getNanoSeconds() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Query if this object is negative
		///
		/// @return	True if negative, false if not.

		BOOL isNegative() const;


	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets high time span
		///
		/// @param	lDays  	The days.
		/// @param	nHours 	The hours.
		/// @param	nMins  	The mins.
		/// @param	nSecs  	The seconds.
		/// @param	nMillis	(Optional) The millis.
		/// @param	nMicros	(Optional) The micros.
		/// @param	nNanos 	(Optional) The nanos.

		void setHighTimeSpan(long lDays, int nHours, int nMins, int nSecs, int nMillis = 0, int nMicros = 0, int nNanos = 0);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Formats
		///
		/// @param	pszBuffer 	The buffer.
		/// @param	iBufferLen	Length of the buffer.
		/// @param	pFormat   	Describes the format to use.
		///
		/// @return	The formatted value.

		LPWSTR format(LPWSTR pszBuffer, int iBufferLen, LPCWSTR pFormat) const;

	public:
		RgSpanStatus m_status;  ///< The status
		LARGE_INTEGER      m_liSpan;	///< The span

	private:
		/// @brief	A time.
		friend class Time;
	};	
}


RIGELCORE_API std::ostream & operator<<(std::ostream & os, const rg::Time& val);	
RIGELCORE_API std::wostream & operator<<(std::wostream & os, const rg::Time& val);  
