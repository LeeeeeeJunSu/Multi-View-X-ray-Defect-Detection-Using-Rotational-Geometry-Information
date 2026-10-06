#pragma once


namespace rg
{
	template <typename T>
	class Singleton
	{
	public:
		__declspec(property(get = instance))	T& Instance;
		static T& instance()
		{
			if (NULL == m_pInstance)
			{
				if (NULL == m_pInstance)
				{
					m_pInstance = new T;
				}
			}
			return *m_pInstance;
		}

		static void release()
		{
			if (m_pInstance)
			{
				if (m_pInstance)
				{
					delete m_pInstance;
					m_pInstance = NULL;
				}
			}
		}
	private:
		static T* m_pInstance;
	};

	template <typename T>	T* Singleton<T>::m_pInstance;
}
