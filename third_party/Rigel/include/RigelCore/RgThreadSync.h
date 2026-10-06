///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgThreadSync.h

#pragma once


namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A null mutex.
	class NullMutex
	{
	public:
		/// @brief	Default constructor
		NullMutex() {}
		/// @brief	Destructor
		~NullMutex() {}
		/// @brief	Locks this object
		void lock() {}
		/// @brief	Unlocks this object
		void unlock() {}
	};

	/// @ingroup CoreClass
	/// @brief	A CriticalSection api.
	class RIGELCORE_API CriticalSection
	{
	public:
		/// @brief	Default constructor
		CriticalSection();
		/// @brief	Destructor
		~CriticalSection();
		/// @brief	Locks this object
		void lock();
		/// @brief	Unlocks this object
		void unlock();
	private:
		CRITICAL_SECTION m_critsec;
	};

	/// @ingroup CoreClass
	/// @brief	The multi threading policies only get compiled in if they are enabled.
	class RIGELCORE_API GlobalCriticalSection
	{
	public:
		/// @brief	Default constructor
		GlobalCriticalSection();
		/// @brief	Destructor
		~GlobalCriticalSection();

		/// @brief	Locks this object
		void lock();
		/// @brief	Unlocks this object
		void unlock();

	private:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the critsec
		///
		/// @return	Null if it fails, else the critsec.

		CRITICAL_SECTION* get_critsec();
	};


	/// @ingroup CoreClass
	/// @class Win32Event
	/// @brief A class for handling Win32 event objects.
	///
	/// This class provides a wrapper for creating and managing Win32 events.
	/// It allows setting, resetting, and waiting on events, as well as managing
	/// event handles.
	class RIGELCORE_API Win32Event
	{
	public:
		/// @brief Default constructor.
		/// 
		/// Initializes a new unnamed event.
		Win32Event();

		///-------------------------------------------------------------------------------------------------
		/// @brief Constructor.
		/// 
		/// Initializes a named event with the given name.
		///
		/// @param name The name of the event.
		Win32Event(const String& name);

		///-------------------------------------------------------------------------------------------------
		/// @brief Constructor.
		///
		/// Initializes the event using an existing HANDLE. 
		/// Note: The responsibility for closing or managing the lifetime of the HANDLE remains with the caller.
		/// The class does not take ownership of the HANDLE.
		///
		/// @param h The existing event HANDLE.
		Win32Event(HANDLE h);

	public:
		/// @brief Sets the event to the signaled state.
		/// 
		/// Notifies all waiting threads or processes that the event is signaled.
		void set() const;

		/// @brief Resets the event to the non-signaled state.
		/// 
		/// After resetting, threads or processes will block until the event is set again.
		void reset() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief Waits for the event to be signaled or a timeout to occur.
		///
		/// Blocks the calling thread until the event is signaled or the specified timeout expires.
		///
		/// @param milliseconds The timeout period in milliseconds.
		///                      Use INFINITE to wait indefinitely.
		///
		/// @return True if the event is signaled before the timeout expires, false otherwise.
		bool wait(DWORD milliseconds) const;

	public:
		///-------------------------------------------------------------------------------------------------
		/// @brief Implicit cast operator to HANDLE.
		///
		/// Allows the object to be used as a HANDLE in Win32 API calls.
		///
		/// @return The HANDLE associated with this event.
		operator HANDLE() { return m_handle; }

		///-------------------------------------------------------------------------------------------------
		/// @brief Implicit cast operator to HANDLE (const version).
		///
		/// Allows the object to be used as a HANDLE in Win32 API calls.
		///
		/// @return The HANDLE associated with this event.
		operator HANDLE() const { return m_handle; }

	public:
		HANDLE m_handle{ INVALID_HANDLE_VALUE }; ///< The underlying Win32 HANDLE for the event.
		std::shared_ptr<HANDLE> ptr_;          ///< A shared pointer to manage the event handle.
	};


	/// @ingroup CoreClass
	/// @brief	A Win32MultiEvent api.
	class RIGELCORE_API Win32MultiEvent
	{
	public:
		using Self = Win32MultiEvent;

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(Win32MultiEvent);

	public:
		/// @brief	Default constructor
		Win32MultiEvent() = default;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	list	The list.
		Win32MultiEvent(std::initializer_list<Win32Event> list);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	NumOfEvents	Number of events. Create and keep events internally.
		Win32MultiEvent(const uint NumOfEvents);


		/// @brief	Destructor
		~Win32MultiEvent() = default;
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the size
		///
		/// @return	A size_t.
		size_t size() const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Adds evt
		///
		/// @param        	evt	The Event to add.
		void add(Win32Event& evt);


		/// @brief	Resets all
		void resetAll();

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Wait one
		///
		/// @param 		   	milliseconds   	The milliseconds.
		/// @param        	signaledEventId	Identifier for the signaled event.
		///
		/// @return	True if it succeeds, false if it fails.

		bool waitOne(DWORD milliseconds, uint& signaledEventId) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Wait all
		///
		/// @param	milliseconds	The milliseconds.
		///
		/// @return	True if it succeeds, false if it fails.

		bool waitAll(DWORD milliseconds) const;
		
	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		Win32Event& operator[](uint idx);

		///-------------------------------------------------------------------------------------------------
		/// @brief	Array indexer operator
		///
		/// @param	idx	Zero-based index of the.
		///
		/// @return	The indexed value.

		const Win32Event& operator[](uint idx) const;

	public:
		std::vector<HANDLE> m_handles;
		std::vector<Win32Event> m_events;
	};






	/// @ingroup CoreClass
	/// @brief	A Semaphore api.
	class RIGELCORE_API Semaphore
	{
	public:
		using Self = Semaphore;

		///-------------------------------------------------------------------------------------------------
		/// @brief	class name macro
		rgClassNameMacro(Semaphore);

	public:
		/// @brief	Default constructor
		Semaphore();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Constructor
		///
		/// @param	initialCount	Number of initials.
		/// @param	maximumCount	Number of maximums.
		/// @param	name			(Optional) The name.

		Semaphore(int initialCount, int maximumCount, const String& name = L"");

		/// @brief	Destructor
		~Semaphore() = default;

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Creates a new semaphore object
		///
		/// @param	initialCount	Number of initial semaphore count.
		/// @param	maximumCount	Number of maximum semaphore count.
		/// @param	name			(Optional) The name.
		///
		/// @return	True if it succeeds, false if it fails.

		bool create(int initialCount, int maximumCount, const String& name = L"");

		///-------------------------------------------------------------------------------------------------
		/// @brief	Opens a existing semaphore object
		///
		/// @param	name		 	The name.
		/// @param	inheritHandle	(Optional) True to inherit handle.
		///
		/// @return	True if it succeeds, false if it fails.

		bool open(const String& name, bool inheritHandle = false);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Waits the given milliseconds
		///
		/// @param	milliseconds	The milliseconds.
		///
		/// @return	True if it succeeds, false if it fails.

		bool wait(DWORD milliseconds) const;

		///-------------------------------------------------------------------------------------------------
		/// @brief	Releases this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool release();

		///-------------------------------------------------------------------------------------------------
		/// @brief	Releases this object
		///
		/// @param	releaseCount	Number of releases.
		///
		/// @return	True if it succeeds, false if it fails.

		bool release(int releaseCount);

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a HANDLE
		///
		/// @return	The result of the operation.

		operator HANDLE() { return m_handle; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Cast that converts the given  to a HANDLE
		///
		/// @return	The result of the operation.

		operator HANDLE() const { return m_handle; }

	public:
		HANDLE m_handle;
		std::shared_ptr<HANDLE> ptr_;
	};

}