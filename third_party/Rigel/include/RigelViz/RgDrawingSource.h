#pragma once
#include <mutex>




namespace rg
{
	rgPointerDeclaration(DrawingSource);

	enum class DrawingSourceKind
	{
		Image,
		Graphic,
		Layer
	};


	class DrawingSource : public Object
	{
	public:
		DrawingSource() {}

		virtual ~DrawingSource() {}

	public:
		virtual void copyBaseOf(const DrawingSource* other) = 0;

		virtual DrawingSourcePtr copyBase() const = 0;

		virtual DrawingSourceKind getDrawingSourceKind() const = 0;

		virtual bool valid() const = 0;

	public:
		void lock() { m_lock.lock(); }

		void unlock() { m_lock.unlock(); }

	protected:
		mutable std::mutex m_lock;
	};
}
