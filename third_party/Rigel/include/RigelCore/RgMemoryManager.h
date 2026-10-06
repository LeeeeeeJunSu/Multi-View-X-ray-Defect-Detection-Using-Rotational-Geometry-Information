///-------------------------------------------------------------------------------------------------
/// @file	RigelCore\RgMemoryManager.h

#pragma once



namespace rg
{
	class Stream;


	struct RIGELCORE_API MemoryManager
	{
		// Factory
		static MemoryManager* getManager(RgMemType val);

		// virtual 
		virtual RgMemType	getMemType() const = 0;
		virtual void* alloc(size_t size, int devID) = 0;
		virtual void* alloc1D(size_t & pitch, size_t size, int devID) = 0;
		virtual void* alloc2D(size_t & pitch, size_t width, size_t height, int devID) = 0;
		virtual void* alloc3D(size_t & pitch, size_t width, size_t height, size_t depth, int devID) = 0;

		virtual void  free(void*& val, int devID) = 0;
		virtual void  zero(void* val, size_t size, int devID) = 0;

		void  copy(const void *src, RgMemType srcType, int srcDevID, void* dst, RgMemType dstType, int dstDevID, size_t size, rg::Stream* stream = nullptr) const;
		void  copy2D(const void *src, size_t srcPitch, RgMemType srcType, int srcDevID, void *dst, size_t dstPitch, RgMemType dstType, int dstDevID, size_t width, size_t height, rg::Stream* stream = nullptr) const;
		void  copy3D(const void *src, size_t srcPitch, size_t srcx, size_t srcy, RgMemType srcType, int srcDevID, void *dst, size_t dstPitch, size_t dstx, size_t dsty, RgMemType dstType, int dstDevID, size_t width, size_t height, size_t depth, rg::Stream* stream = nullptr) const;

		virtual void upload(void* targetDevMem, const void* srclinearMem, size_t sizeToCopy, int devID, Stream* s = nullptr) = 0;
		virtual void download(const void* srcTargetDevMem, void* dstLinearMem, size_t sizeToCopy, int devID, Stream* s = nullptr) = 0;

		virtual void upload2D(void* myMemory, const void* srclinearMem, size_t width, size_t height, size_t pitch, int devID, Stream* s = nullptr) = 0;
		virtual void download2D(const void* myMemory, void* dstLinearMem, size_t width, size_t height, size_t pitch, int devID, Stream* s = nullptr) = 0;

		virtual void upload3D(void* myMemory, size_t mywidth, size_t myheight, const void* srclinearMem, size_t width, size_t height, size_t depth, int devID, Stream* s = nullptr) = 0;
		virtual void download3D(const void* myMemory, size_t mywidth, size_t myheight, void* dstLinearMem, size_t width, size_t height, size_t depth, int devID, Stream* s = nullptr) = 0;
	};



}
