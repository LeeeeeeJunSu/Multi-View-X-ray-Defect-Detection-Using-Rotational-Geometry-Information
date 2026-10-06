#pragma once
#include "RgAlgorithmObject.h"
#include "RgCollection.hpp"

namespace rg
{
	template <typename T>
	class AlgorithmListObject : public rg::AlgorithmObject, public rg::Collection<typename T::Pointer>
	{
	public:
		using Self = AlgorithmListObject;
		using Pointer = std::shared_ptr<Self>;
		rgClassNameMacro(AlgorithmListObject);

	protected:
		AlgorithmListObject(const wchar_t* name = L"") : rg::AlgorithmObject(name) {}
		virtual ~AlgorithmListObject() { this->clear(); }

	public:
		const T* getItem(size_t index) const { return __super::getItem(index).get(); }
		T* getItem(size_t index) { return __super::getItem(index).get(); }

		void initialize()
		{
			initializeImpl();
			if (this->empty())
				return;

			T* item0 = getItem(0);
			if (nullptr == item0)
				rgExceptionMacro(rg::RuntimeError, L"Item at index 0 is null.");
			const std::type_info& type0 = typeid(*item0);

			for (uint i = 0; i < this->size(); i++) {
				T* item = getItem(i);
				if (nullptr == item)
					rgExceptionMacro(rg::InvalidArgument, L"Item at index " << i << L" is null.");
				if (typeid(*item) != type0)
					rgExceptionMacro(rg::InvalidArgument, L"Item at index " << i << L" is not the same type as the first item.");

				try {
					addComponent(item);
				}
				catch (const std::exception& /*ex*/) {
					if (m_ignore_children_error)
						onComponentInitError(i, item, std::current_exception());
					else
						std::rethrow_exception(std::current_exception());
				}
				catch (...) {
					rgExceptionMacro(rg::RuntimeError, L"Unknown Error");
				}
			}
			m_initialized = true;
			m_executed = false;
		}

		void execute()
		{
			if (isExecuted())
				return;

			if (false == isInitialized())
				initialize();

			for (uint i = 0; i < m_components.size(); i++) {
				auto alg = m_components.at(i);
				checkStopAndAbort();
				emitProgressEvent(i, m_components.size());

				if (false == alg->isInitialized())
					continue;

				try {
					alg->execute();
				}
				catch (const std::exception& /*ex*/) {
					if (m_ignore_children_error)
						onComponentExecError(i, alg, std::current_exception());
					else
						std::rethrow_exception(std::current_exception());
				}
				catch (...) {
					rgExceptionMacro(rg::RuntimeError, L"Unknown Error");
				}
			}
			m_executed = true;
		}

	protected:
		void setIgnoreChildrenError(bool val) { m_ignore_children_error = val; }
		virtual void initializeImpl() override {}
		virtual void executeImpl() override {}
		virtual void onComponentInitError(uint idx, const rg::AlgorithmObject* alg, std::exception_ptr eptr) {}
		virtual void onComponentExecError(uint idx, const rg::AlgorithmObject* alg, std::exception_ptr eptr) {}

	private:
		bool m_ignore_children_error = true;
	};
}
