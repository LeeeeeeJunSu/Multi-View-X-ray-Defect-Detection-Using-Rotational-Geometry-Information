#pragma once

#include "RigelPipeline/RgPipelineDataObject.h"

#include <cstddef>
#include <cstdint>
#include <memory>

rgPointerDeclaration(XraySpectrumDatabaseDataObject);

/**
 * @brief 완료된 spectrum database 실행을 다음 Pipeline 단계에 전달하는 경량 객체.
 */
class RIGELSIM_API XraySpectrumDatabaseDataObject : public rg::PipelineDataObject
{
public:
	using Self = XraySpectrumDatabaseDataObject;
	using Pointer = XraySpectrumDatabaseDataObjectPtr;
	rgNewMacro(Self);
	rgClassNameMacro(XraySpectrumDatabaseDataObject);

	~XraySpectrumDatabaseDataObject() override;

	void setDatabaseRoot(const rg::String& value);
	const rg::String& getDatabaseRoot() const;

	void setManifestRevision(std::uint64_t value);
	std::uint64_t getManifestRevision() const;

	void setBatchId(const rg::String& value);
	const rg::String& getBatchId() const;

	void setCompletedConditionCount(size_t value);
	size_t getCompletedConditionCount() const;

	/**
	 * @brief 임시 session database의 수명을 출력 객체와 공유한다.
	 *
	 * 사용자 지정 database에는 lease를 설정하지 않는다.
	 */
	void setLifetimeLease(std::shared_ptr<void> lease);

protected:
	XraySpectrumDatabaseDataObject();

private:
	rg::String m_databaseRoot;
	std::uint64_t m_manifestRevision = 0;
	rg::String m_batchId;
	size_t m_completedConditionCount = 0;
	std::shared_ptr<void> m_lifetimeLease;
};
