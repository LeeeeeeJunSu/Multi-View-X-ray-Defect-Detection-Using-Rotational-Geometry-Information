#pragma once

/**
 * @file RgPipelineImageItemMetadata.h
 * @brief Pipeline image provider 항목 metadata 타입을 선언한다.
 */

#include "RgPipelineImageDataObject.h"
#include "RigelCore/RgSerialization.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineImage2DItemMetadata);

	/**
	 * @brief Image2D Provider 항목의 이름, 원본 경로, intensity 정보를 보관한다.
	 * @ingroup Pipeline
	 */
	class RIGELPIPELINE_API PipelineImage2DItemMetadata : public Object
	{
	public:
		using Self = PipelineImage2DItemMetadata;
		using Pointer = PipelineImage2DItemMetadataPtr;
		using ConstPointer = PipelineImage2DItemMetadataConstPtr;
		using SuperClass = Object;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineImage2DItemMetadata);

	public:
		~PipelineImage2DItemMetadata() override;

		const String& getItemName() const;
		void setItemName(const String& itemName);

		const String& getOriginPath() const;
		void setOriginPath(const String& originPath);

		const PipelineImageIntensityMetadata& getIntensityMetadata() const;
		void setIntensityMetadata(const PipelineImageIntensityMetadata& metadata);
		void clearIntensityMetadata();

		/** @return FFC linearity exposure coordinate가 있으면 true. */
		bool hasLinearityExposurePercent() const;
		/** @return FFC linearity exposure coordinate(%). 값이 없으면 0.0. */
		double getLinearityExposurePercent() const;
		/** @param exposurePercent FFC linearity exposure coordinate(%). */
		void setLinearityExposurePercent(double exposurePercent);
		/** @brief FFC linearity exposure coordinate를 제거한다. */
		void clearLinearityExposurePercent();

		/**
		 * @brief 이 프레임과 함께 표시할 그래픽 목록을 돌려준다.
		 *
		 * 그래픽은 표시 전용 런타임 데이터라 직렬화에 포함하지 않는다(저장 후 다시 읽으면 비어 있다).
		 * copy()는 shared_ptr만 얕게 복사하므로 그래픽 객체는 원본과 공유된다 —
		 * 호출자가 나중에 그래픽 객체를 변형하면 이미 복사된 프레임에도 그대로 반영된다.
		 */
		const std::vector<PipelineDataObjectPtr>& getGraphics() const;
		void addGraphic(PipelineDataObjectPtr graphic);
		void clearGraphics();

		Pointer copy() const;

	protected:
		friend class cereal::access;

		template <typename OutputArchive>
		void save(OutputArchive& archive, const uint version) const;

		template <typename InputArchive>
		void load(InputArchive& archive, const uint version);

		PipelineImage2DItemMetadata();

	private:
		String m_itemName;
		String m_originPath;
		PipelineImageIntensityMetadata m_intensityMetadata;
		bool m_hasLinearityExposurePercent = false;
		double m_linearityExposurePercent = 0.0;
		std::vector<PipelineDataObjectPtr> m_graphics;
	};
}

rgRegisterSerializableClass(rg::PipelineImage2DItemMetadata, rg::Object, 1);
