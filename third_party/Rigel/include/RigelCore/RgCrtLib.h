#pragma once




namespace rg
{
	const int CheckMemAlloc = 0x01;
	const int CheckAlways	= 0x04;
	const int CheckMemLeak	= 0x20;



	class RIGELCORE_API CrtLib
	{	
	public:
		CrtLib(int flag = 0);
		CrtLib(int flag, int breakPointIdx);
		~CrtLib();
		void setFlag(int flag);
		void setBreakAlloc(int val);

	private:
		int m_flag;
		bool m_suspended;
	};
}
