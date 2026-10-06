#pragma once




namespace rg
{
	class RIGELCORE_API Stream
	{
	public:
		using Self = Stream;
		using Pointer = std::shared_ptr<Stream>;
		static Pointer New(int devID);

	public:
		Stream(int devID);
		~Stream();

	public:
		static void* ptr(Stream* s);

	public:
		void synchronize();
		void* getObject();
		int associatedDeviceID() const;

	public:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
	using StreamPtr = typename Stream::Pointer;
}
