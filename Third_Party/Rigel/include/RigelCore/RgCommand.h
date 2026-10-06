#pragma once



namespace rg
{
	rgPointerDeclaration(Command);
	
	class RIGELCORE_API Command
	{
	public:
		using Self = Command;
		rgClassNameMacro(Command);
		
	public:
		virtual ~Command();
		
	public:
		void execute();
		void undo();
		virtual bool canUndo() const { return false; }

	public:
		void setException(std::exception_ptr& e);
		void checkAndThrowException() const;

	private:
		virtual void checkPrecondition() {}
		virtual void executeImpl() = 0;
		virtual void undoImpl() {}

	protected:
		Command();
		std::exception_ptr m_exception;
	};
}

