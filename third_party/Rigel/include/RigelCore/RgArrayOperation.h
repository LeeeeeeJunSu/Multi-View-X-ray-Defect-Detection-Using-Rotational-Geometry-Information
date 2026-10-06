#pragma once


namespace rg
{
	template <typename T>
	class RIGELCORE_API ArrayOperation
	{
	public:
		static bool equals(RgMemType memType, int devID, T* obj1, T* obj2, size_t sz);
		static void fill(RgMemType memType, int devID, T* dst, size_t sz, T val);		
	};



}
