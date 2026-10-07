#pragma once

#include "RgRadExDef.h"
#include "RigelPipeline/RgPipelineDataObject.h"
#include "RigelCore/RgImageBase.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineVolumeInfoListDataObject);

	/**
	 * @brief 재구성 대상 볼륨의 ImageInfo 목록을 파이프라인에서 전달한다.
	 *
	 * payload 는 런타임 전용이며 각 항목은 입력 시 복사하여 보관한다. FDK/SIR Tool은
	 * 모든 항목을 순서대로 재구성하여 VolumeList로 출력한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PipelineVolumeInfoListDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineVolumeInfoListDataObject;
		using Pointer = PipelineVolumeInfoListDataObjectPtr;
		using VolumeInfoPtr = ImageInfo<3>::Pointer;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineVolumeInfoListDataObject);

	public:
		~PipelineVolumeInfoListDataObject() override;

		/**
		 * @brief 이 데이터 객체의 dataType 문자열을 반환한다.
		 * @return "VolumeInfoList".
		 */
		static const String& DataType();

		size_t size() const;
		bool empty() const;
		VolumeInfoPtr getVolumeInfo(size_t index) const;
		const std::vector<VolumeInfoPtr>& getVolumeInfos() const;
		void setVolumeInfos(const std::vector<VolumeInfoPtr>& volumeInfos);
		void addVolumeInfo(VolumeInfoPtr volumeInfo);
		void clear();

	protected:
		PipelineVolumeInfoListDataObject();

	private:
		std::vector<VolumeInfoPtr> m_volumeInfos;
	};
}
