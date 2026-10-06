#pragma once

#include "RigelPipeline/RgPipelineDataObject.h"

#include <cstdint>
#include <memory>

rgPointerDeclaration(XrayScatterKernelResultDatabaseDataObject);

class RIGELSIM_API XrayScatterKernelResultDatabaseDataObject
	: public rg::PipelineDataObject
{
public:
	using Self = XrayScatterKernelResultDatabaseDataObject;
	using Pointer = XrayScatterKernelResultDatabaseDataObjectPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XrayScatterKernelResultDatabaseDataObject);

	~XrayScatterKernelResultDatabaseDataObject() override;

	void setDatabaseRoot(const rg::String& value);
	const rg::String& getDatabaseRoot() const;
	void setManifestRevision(std::uint64_t value);
	std::uint64_t getManifestRevision() const;
	void setBatchId(const rg::String& value);
	const rg::String& getBatchId() const;
	void setCompletedConditionCount(size_t value);
	size_t getCompletedConditionCount() const;
	void setLifetimeLease(std::shared_ptr<void> lease);

protected:
	XrayScatterKernelResultDatabaseDataObject();

private:
	rg::String m_databaseRoot;
	std::uint64_t m_manifestRevision = 0;
	rg::String m_batchId;
	size_t m_completedConditionCount = 0;
	std::shared_ptr<void> m_lifetimeLease;
};
