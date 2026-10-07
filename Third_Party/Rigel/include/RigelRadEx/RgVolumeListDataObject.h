#pragma once

#include "RgRadExDef.h"
#include "RgVolumeList.h"
#include "RigelPipeline/RgPipelineDataCollection.h"
#include "RigelPipeline/RgPipelineImageDataObject.h"

namespace rg
{
	rgPointerDeclaration(PipelineVolumeListDataObject);

	/**
	 * @brief 재구성 볼륨 목록을 파이프라인에서 전달한다.
	 *
	 * 각 항목은 float 3D 볼륨이며 PipelineDataObjectCollection 계약을 통해 Image3D로
	 * 하나씩 꺼낼 수 있다. FDK/SIR의 다중 ROI 결과를 복사 없이 보관한다.
	 * @ingroup RadEx
	 */
	class RIGELRADEX_API PipelineVolumeListDataObject : public PipelineDataObject,
		public PipelineDataObjectCollection
	{
	public:
		using Self = PipelineVolumeListDataObject;
		using Pointer = PipelineVolumeListDataObjectPtr;
		using VolumeListType = rad::VolumeList<float>;
		using VolumeListPtr = typename VolumeListType::Pointer;
		using VolumePtr = typename VolumeListType::Image3DPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineVolumeListDataObject);

	public:
		~PipelineVolumeListDataObject() override;

		/**
		 * @brief 이 데이터 객체의 dataType 문자열을 반환한다.
		 * @return "VolumeList".
		 */
		static const String& DataType();

		size_t size() const;
		bool empty() const;
		VolumePtr getVolume(size_t index) const;
		VolumeListPtr getVolumeList() const;
		void setVolumeList(VolumeListPtr volumeList);
		void addVolume(VolumePtr volume, uint geometryId = 0);
		void clear();

		size_t getItemCount() const override;
		String getItemDataType() const override;
		String getItemName(size_t index) const override;
		PipelineDataObjectPtr getItem(size_t index,
			const PipelineCollectionItemLoadOptions& options) const override;

	protected:
		PipelineVolumeListDataObject();

	private:
		VolumeListPtr m_volumeList;
	};
}
