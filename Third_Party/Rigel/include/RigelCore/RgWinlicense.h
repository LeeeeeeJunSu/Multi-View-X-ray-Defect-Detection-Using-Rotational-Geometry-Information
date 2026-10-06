#pragma once


namespace rg
{

	class RIGELCORE_API Winlicense
	{
	public:
		Winlicense();
		~Winlicense();

	public:
		bool check(uint feature);
		bool is_activated() const;
		void refresh();
		const String& getErrorDescription() const;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}