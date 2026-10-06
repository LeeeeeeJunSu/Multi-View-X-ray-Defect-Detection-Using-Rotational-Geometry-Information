///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgThread.hpp

#pragma once
#include "RgThreadSync.h"
#include <process.h>




namespace rg
{
	/// @ingroup CoreClass
	/// @brief	A Rigel Thread utility class
	/// 		
	template <typename OwnerClass>
	class Thread : public Object
	{
	public:
		using ThreadFunction = void (OwnerClass::*)();

	public:
		/// @brief	Default constructor
		Thread()
		{
			m_thread = INVALID_HANDLE_VALUE;
			m_threadID = -1;
			m_threadFunction = nullptr;
			m_ownerObject = nullptr;
			m_executed = false;
		}

		/// @brief	Destructor
		virtual ~Thread() {}

	public:

		///-------------------------------------------------------------------------------------------------
		/// @brief	Runs
		///
		/// @param        	object	The object.
		/// @param 		   	func  	The function.
		///
		/// @return	True if it succeeds, false if it fails.

		bool run(OwnerClass* object, ThreadFunction func)
		{
			if (running())
				return false;

			m_ownerObject = object;
			m_threadFunction = func;
			m_executed = false;
			m_stopEvent.reset();
			m_thread = (HANDLE)_beginthreadex(0, 0, thread_function, this, 0, &m_threadID);
			while (false == m_executed)
				Sleep(10);
			m_executed = false;
			return true;
		}

		/// @brief	Stops this object
		/// 		Sets the termination event to the Signaled state,
		/// 		but does not force the thread to terminate.
		/// 		Check the termination event in the thread function to voluntarily terminate.
		/// 		
		void stop()
		{
			m_stopEvent.set();
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Runnings this object
		///
		/// @return	True if it succeeds, false if it fails.

		bool running() const {
			DWORD dwRet;
			return (TRUE == GetExitCodeThread(m_thread, &dwRet) && STILL_ACTIVE == dwRet);
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Waits the specified amount of milliseconds for the thread to terminate.
		/// 		
		///
		/// @param	milliseconds	The milliseconds.
		///
		/// @return	True if the thread terminates within the specified time, otherwise false.

		bool wait(DWORD milliseconds) const
		{
			return (WAIT_OBJECT_0 == WaitForSingleObject(m_thread, milliseconds));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Sets the termination event to the Signaled state and 
		/// 		Waits the specified amount of milliseconds for the thread to terminate.
		///
		/// @param	milliseconds	The milliseconds.
		///
		/// @return	True if the thread terminates within the specified time, otherwise false.
		bool stopAndWait(DWORD milliseconds)
		{
			m_stopEvent.set();
			return (WAIT_OBJECT_0 == WaitForSingleObject(m_thread, milliseconds));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Checks whether the thread termination event is in Signaled state.
		///
		/// @param	milliseconds	(Optional) The milliseconds.
		///
		/// @return	True if it succeeds, false if it fails.

		bool stopSignaled(DWORD milliseconds = 0) const {
			return (true == m_stopEvent.wait(milliseconds));
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets stop event
		///
		/// @return	The stop event.

		Win32Event& getStopEvent() { return m_stopEvent; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets the handle
		///
		/// @return	The handle.

		HANDLE getHandle() const { return m_thread; }

		///-------------------------------------------------------------------------------------------------
		/// @brief	Gets thread identifier
		///
		/// @return	The thread identifier.

		uint getThreadID() const { return m_threadID; }

	private:
		static unsigned CALLBACK thread_function(void *param)
		{return ((Thread<OwnerClass>*) param)->internal_thread_function();}

		unsigned internal_thread_function(){
			m_executed = true;
			(m_ownerObject->*m_threadFunction)();
			return 0;
		}
	private:
		HANDLE			m_thread;
		uint			m_threadID;
		ThreadFunction	m_threadFunction;
		OwnerClass*		m_ownerObject;
		Win32Event		m_stopEvent;
		bool			m_executed;
	};
}
