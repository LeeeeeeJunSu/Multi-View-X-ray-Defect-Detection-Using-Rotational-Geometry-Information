#pragma once

#include "RgPipelineDataCollection.h"
#include "RgPipelineImageProvider.h"
#include "RigelCore/RgSignal.hpp"
#include <atomic>
#include <limits>

namespace rg
{
	rgPointerDeclaration(PipelineImage2DProviderDataObject);

	/**
	 * @brief Image2D Provider 계약을 Pipeline terminal 데이터로 전달한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineImage2DProviderDataObject : public PipelineDataObject,
		public PipelineDataObjectCollection
	{
	public:
		using Self = PipelineImage2DProviderDataObject;
		using Pointer = PipelineImage2DProviderDataObjectPtr;

		rgNewVariadicMacro(Self);
		rgClassNameMacro(PipelineImage2DProviderDataObject);

	public:
		static constexpr size_t InvalidActiveItemIndex =
			(std::numeric_limits<size_t>::max)();

		~PipelineImage2DProviderDataObject() override;

		PipelineImage2DProviderPtr getProvider() const;
		size_t size() const;
		PipelineImage2DItemDescriptorPtr descriptor(size_t index) const;
		PipelineImage2DDataObjectPtr materialize(
			size_t index, RgMemType memType, int deviceId = 0) const;
		PipelineImage2DProviderPtr copyProvider() const;
		ImageInfo<3>::Pointer getSequenceImageInfo() const;
		const PipelineImageSequenceDomainInfo& getSequenceDomainInfo() const;
		void setActiveItemIndex(size_t index);
		void clearActiveItemIndex();
		bool hasActiveItemIndex() const;
		size_t getActiveItemIndex() const;
		PipelineShapeDescriptor describeShape() const override;
		size_t getItemCount() const override;
		String getItemDataType() const override;
		String getItemName(size_t index) const override;
		PipelineDataObjectPtr getItem(size_t index,
			const PipelineCollectionItemLoadOptions& options) const override;

	public:
		/**
		 * @brief 활성 항목 인덱스가 실제로 바뀌면 새 인덱스를 발행한다.
		 * @details 인덱스가 유효 범위를 벗어나면 InvalidActiveItemIndex가 전달된다.
		 * 표시 계층이 프레임을 넘길 때 호출되므로 구독은 UI 스레드에서만 하고,
		 * 핸들러에서 무거운 작업을 하지 않는다(락이 없는 signal이다).
		 */
		RgFastSignal<void(size_t)> ActiveItemIndexChangedEvent;

	protected:
		explicit PipelineImage2DProviderDataObject(PipelineImage2DProviderPtr provider);

	private:
		PipelineImage2DProviderPtr m_provider;
		std::atomic<size_t> m_activeItemIndex{ InvalidActiveItemIndex };
	};
}
