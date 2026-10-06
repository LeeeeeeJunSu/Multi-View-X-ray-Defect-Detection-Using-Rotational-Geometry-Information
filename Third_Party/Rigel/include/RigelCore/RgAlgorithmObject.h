#pragma once
#include "RigelCore/RgObject.h"
#include "RigelCore/RgThreadSync.h"
#include "RigelCore/RgSignal.hpp"

namespace rg
{
	rgPointerDeclaration(AlgorithmObject);
	class RIGELCORE_API AlgorithmObject : public rg::Object
	{
	public:
		using Self = AlgorithmObject;
		using Pointer = std::shared_ptr<Self>;		
		rgClassNameMacro(AlgorithmObject);

		using ProgressEventType = RgSignal<void(const size_t& cur, const size_t& total)>;

	public:
		AlgorithmObject();
		AlgorithmObject(const wchar_t* name);
		virtual ~AlgorithmObject();

	public:
		void initialize();
		void execute();
		void reset(bool resetChildren = true);
		bool isInitialized() const;
		bool isExecuted() const;

		void setStopHandle(rg::Win32Event* p);
		ProgressEventType& getProgressEvent();

	public:
		size_t getNumComponents() const;
		const AlgorithmObject* getComponent(size_t idx) const;
		size_t getNumAssociations() const;
		const AlgorithmObject* getAssociation(size_t idx) const;

	public:
		enum class RelationType { Association, Component };
		using DependentInfo = std::pair<const rg::AlgorithmObject*, RelationType>;

		size_t getNumDependents() const;
		DependentInfo getDependent(size_t idx) const;
		size_t getNumDependents(RelationType type) const;
		void printDependencyTree(std::wostream& os) const;

	protected:
		virtual void initializeImpl() = 0;
		virtual void executeImpl() = 0;
		virtual void resetImpl() {}
		void addComponent(AlgorithmObject* alg);
		void addAssociation(AlgorithmObject* alg);
		void inheritResources(AlgorithmObject* target) const;

	private:
		void addDependent(AlgorithmObject* dependent, RelationType type);
		void removeDependent(const AlgorithmObject* dependent, RelationType type);
		void unlinkAllRelations();

	protected:
		bool isStopRequested() const;
		void checkStopAndAbort() const;
		void emitProgressEvent(const size_t& cur, const size_t& total);

	protected:
		// flags
		bool m_initialized = false;
		bool m_executed = false;
		// resources
		rg::Win32Event* m_stop_handle = nullptr;
		// events
		ProgressEventType m_progress_evt;
		// children
		std::vector<rg::AlgorithmObject*> m_associations;
		std::vector<rg::AlgorithmObject*> m_components;
		// algorithms that currently depend on this object's result
		std::vector<DependentInfo> m_dependents;
	};
}
