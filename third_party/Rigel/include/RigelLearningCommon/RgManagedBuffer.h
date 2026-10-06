#pragma once

namespace rg
{
	rgPointerDeclaration(ManagedBuffer);
	class RIGELLEARNINGCOMMON_API ManagedBuffer : public rg::Object
	{
	public:
		using Self = ManagedBuffer;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(ManagedBuffer);
		rgNewVariadicMacro(Self);

	public:
		ManagedBuffer(size_t bytes, RgMemType memtype, uint devid = 0);
		ManagedBuffer(const void* data, size_t bytes, RgMemType memtype, uint devid = 0);
		virtual ~ManagedBuffer();

	public:
		const void* getData() const;
		void* getData();
		bool hasOwnership() const;	
		bool allocated() const;
		void upload(const void* src, rg::Stream* s = nullptr);
		void upload(const void* src, size_t bytes, size_t offset, rg::Stream* s = nullptr);
		void download(void* ptr, rg::Stream* s = nullptr) const;

		size_t getBytes() const { return m_bytes; }
		RgMemType getMemType() const { return m_mem_type; }
		uint getDeviceID() const { return m_devid; }

	protected:
		const void* m_data = nullptr;
		size_t m_bytes = 0;
		RgMemType m_mem_type = RgMemHost;
		uint m_devid = 0;
		bool m_ownership = false;
		MemoryManager* const m_mem_mng;
	};
}
