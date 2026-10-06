#pragma once

namespace rg
{
	rgPointerDeclaration(Command);
	rgPointerDeclaration(CommandManager);

	
	class RIGELCORE_API CommandManager
	{
	public:
		using Self = CommandManager;
		rgNewMacro(Self);
		rgClassNameMacro(CommandManager);

		
	public:
		~CommandManager();

	public:
		void executeCommand(CommandPtr cmd);
		void undo();
		void redo();
		void clear();
		
		void setMaximumCommand(size_t sz);
		size_t numOfMaximumCommand() const;
		size_t numOfHistory() const;

	private:
		CommandManager();

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}

