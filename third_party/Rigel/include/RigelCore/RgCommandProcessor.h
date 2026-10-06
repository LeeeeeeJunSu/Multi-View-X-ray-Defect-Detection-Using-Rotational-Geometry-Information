#pragma once
#include "RigelCore/RgCommand.h"



namespace rg
{
	rgPointerDeclaration(CommandProcessor);


	enum class TriggerType {Event, Polling};

	class RIGELCORE_API CommandProcessor : public Object
	{
	public:
		using Self = CommandProcessor;
		using Pointer = CommandProcessorPtr;
		rgClassNameMacro(CommandProcessor);
		rgNewMacro(Self);

	public:
		virtual ~CommandProcessor();

	public:
		bool execute(CommandPtr cmd);
		bool execute(const CommandPtr cmd) const;


	protected:
		CommandProcessor();

	private:
		struct impl;
		std::unique_ptr<impl> m_baseImpl;
	};
}
