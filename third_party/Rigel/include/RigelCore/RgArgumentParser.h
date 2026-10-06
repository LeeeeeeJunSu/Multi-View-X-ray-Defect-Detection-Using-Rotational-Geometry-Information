#pragma once

namespace rg
{
	rgPointerDeclaration(RgArgumentParser);

	class RIGELCORE_API RgArgumentParser
	{
	public:
		using Self = RgArgumentParser;
		rgNewVariadicMacro(Self);
		rgClassNameMacro(RgArgumentParser);

	public:
		RgArgumentParser(void);
		explicit RgArgumentParser(int argc, char** argv);
		explicit RgArgumentParser(int argc, wchar_t** argv);
		virtual ~RgArgumentParser(void);
		void parseArgs(int argc, char** argv);
		void parseArgs(int argc, wchar_t** argv);

	public:
		rg::String getModulePath() const;

		bool isKeyExist(const rg::String& key) const;
		size_t getNumValue(const rg::String& key) const;
		rg::String getString(const rg::String& key, const int& idx = 0) const;
		int getInteger(const rg::String& key, const int& idx = 0) const;
		float getFloat(const rg::String& key, const int& idx = 0) const;
		bool getBoolean(const rg::String& key, const int& idx = 0) const;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}
