#ifndef __RIGEL_INDENT__
#define __RIGEL_INDENT__
#pragma once



namespace rg
{

	class RIGELCORE_API Indent
	{
	public:
		typedef Indent Self;

	public:
		Indent(int indent = 0);
		virtual ~Indent();

	public:
		rgClassNameMacro(Indent);

		Indent getNextIndent();

	public:
		friend RIGELCORE_API std::wostream& operator<<(std::wostream& os, const Indent& i);
		friend RIGELCORE_API std::ostream& operator<<(std::ostream& os, const Indent& i);

	private:
		int m_indent;
	};

	RIGELCORE_API std::wostream& operator<<(std::wostream& os, const Indent& ind);
	RIGELCORE_API std::ostream& operator<<(std::ostream& os, const Indent& ind);

}
#endif