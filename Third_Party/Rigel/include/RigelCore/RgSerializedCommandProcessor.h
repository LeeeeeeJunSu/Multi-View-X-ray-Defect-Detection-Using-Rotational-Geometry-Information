#pragma once
#include "RgCommand.h"





namespace rg
{
	rgPointerDeclaration(SerializedCommand);
	class RIGELCORE_API SerializedCommand : public Command
	{
	public:
		using Self = SerializedCommand;
		rgClassNameMacro(SerializedCommand);

	public:
		virtual ~SerializedCommand();
		bool canUndo() const override { return false; }

	private:
		void setException(std::exception_ptr& e);
		void checkAndThrowException() const;
		friend class SerializedCommandProcessor;

	protected:
		SerializedCommand();
		std::exception_ptr m_ex;
	};





	rgPointerDeclaration(SerializedCommandProcessor);

	class RIGELCORE_API SerializedCommandProcessor
	{
	public:
		using Self = SerializedCommandProcessor;
		rgNewMacro(Self);
		rgClassNameMacro(SerializedCommandProcessor);

	public:
		virtual ~SerializedCommandProcessor();

	public:
		void initialize();
		void cleanUp();
		bool initialized() const;

	public:
		bool execute(SerializedCommandPtr cmd);


	private:
		SerializedCommandProcessor();

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
