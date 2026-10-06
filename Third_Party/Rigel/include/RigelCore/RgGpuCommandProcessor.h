#pragma once
#include "RgSingleton.hpp"




namespace rg
{
	class RIGELCORE_API GpuCommand
	{
	public:
		GpuCommand(){}
		virtual ~GpuCommand(){}
		void getThreadId() const;
		void run();
		double getExecutionTime() const;

	private:
		int m_threadId;
		double m_executionTime;
	};


	
	class RIGELCORE_API GpuCommandProcessor : public Singleton<GpuCommandProcessor>
	{
		friend class Singleton<GpuCommandProcessor>;
		
	public:
		~GpuCommandProcessor();
		
	public:
		bool init(uint numOfGpu = 4);
		void cleanUp();
		bool initialized() const;

		void execute(GpuCommand& cmd);
		bool wait(double time) const;

	private:
		GpuCommandProcessor();

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
