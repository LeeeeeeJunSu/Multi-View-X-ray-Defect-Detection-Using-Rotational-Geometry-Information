#pragma once
#include "RgPipelineShapeDescriptor.h"
#include "RigelCore/RgDataObject.h"
#include <vector>

namespace rg
{
	rgPointerDeclaration(PipelineDataObject);
	rgPointerDeclaration(PipelineCurve1DDataObject);

	enum class PipelineDataObjectRole
	{
		Unknown,
		Image,
		Region,
		Graphic,
		Overlay,
		Curve,
		Chart,
		Parameter,
		Collection,
		Table,
		Measurement
	};

	enum class PipelineCurve1DKind
	{
		Unknown,
		Mtf,
		Nps,
		Dqe
	};

	class RIGELPIPELINE_API PipelineDataObjectDescriptor
	{
	public:
		PipelineDataObjectDescriptor();
		PipelineDataObjectDescriptor(const String& id, const String& displayName,
			const String& dataType, PipelineDataObjectRole role, const String& description = String());

		const String& getId() const;
		const String& getDisplayName() const;
		const String& getDescription() const;
		const String& getDataType() const;
		PipelineDataObjectRole getRole() const;

	private:
		String m_id;
		String m_displayName;
		String m_description;
		String m_dataType;
		PipelineDataObjectRole m_role;
	};

	class RIGELPIPELINE_API PipelineDataObject : public DataObject
	{
	public:
		using Self = PipelineDataObject;
		using Pointer = PipelineDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineDataObject);

	public:
		~PipelineDataObject() override;

		const PipelineDataObjectDescriptor& getDescriptor() const;
		void setDescriptor(const PipelineDataObjectDescriptor& descriptor);
		const String& getSpaceName() const;
		void setSpaceName(const String& spaceName);

		/**
		 * @brief payload 버퍼를 파이프라인 밖(애플리케이션)이 소유하는지 설정한다.
		 * @details 런타임 전용 표식이며 직렬화 대상이 아니다. 앱이 준 버퍼를 복사 없이 alias 로
		 * 내보내는 Tool 이 true 로 설정하면, 해당 데이터는 in-place 실행 허가에서 제외된다.
		 * @param externallyOwned 외부 소유이면 true.
		 */
		void setPayloadExternallyOwned(bool externallyOwned);

		/**
		 * @brief payload 버퍼가 외부 소유인지 확인한다.
		 * @return 외부 소유이면 true이다. 기본값은 false이다.
		 */
		bool isPayloadExternallyOwned() const;

		virtual PipelineShapeDescriptor describeShape() const;

	protected:
		PipelineDataObject();

	private:
		PipelineDataObjectDescriptor m_descriptor;
		String m_spaceName;
		bool m_payloadExternallyOwned;
	};

	class RIGELPIPELINE_API PipelineCurve1DDataObject : public PipelineDataObject
	{
	public:
		using Self = PipelineCurve1DDataObject;
		using Pointer = PipelineCurve1DDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(PipelineCurve1DDataObject);

	public:
		~PipelineCurve1DDataObject() override;

		const std::vector<float>& getX() const;
		void setX(const std::vector<float>& x);
		const std::vector<float>& getY() const;
		void setY(const std::vector<float>& y);
		void setSamples(const std::vector<float>& x, const std::vector<float>& y);

		const String& getTitle() const;
		void setTitle(const String& title);
		const String& getXLabel() const;
		void setXLabel(const String& label);
		const String& getYLabel() const;
		void setYLabel(const String& label);
		const String& getXUnit() const;
		void setXUnit(const String& unit);
		const String& getYUnit() const;
		void setYUnit(const String& unit);
		PipelineCurve1DKind getKind() const;
		void setKind(PipelineCurve1DKind kind);
		bool getIsNNps() const;
		void setIsNNps(bool isNNps);

	protected:
		PipelineCurve1DDataObject();

	private:
		std::vector<float> m_x;
		std::vector<float> m_y;
		String m_title;
		String m_xLabel;
		String m_yLabel;
		String m_xUnit;
		String m_yUnit;
		PipelineCurve1DKind m_kind;
		bool m_isNNps;
	};
}
