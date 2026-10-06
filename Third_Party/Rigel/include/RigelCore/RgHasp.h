#pragma once


namespace rg
{

	class RIGELCORE_API Hasp
	{
	public:
		Hasp();
		~Hasp();

	public:
		bool login(uint feature);
		void logout();
		bool is_connected() const;
		void refresh();
		const String& getErrorDescription() const;
		
	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}