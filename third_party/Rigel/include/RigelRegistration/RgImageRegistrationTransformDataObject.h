#pragma once

#include "RigelPipeline/RgPipelineDataObject.h"
#include "RgRegistrationAPI.h"

namespace rg
{
	rgPointerDeclaration(Image2DRegistrationTransformDataObject);

	class RIGELREGISTRATION_API Image2DRegistrationTransformDataObject : public PipelineDataObject
	{
	public:
		using Self = Image2DRegistrationTransformDataObject;
		using Pointer = Image2DRegistrationTransformDataObjectPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRegistrationTransformDataObject);

	public:
		~Image2DRegistrationTransformDataObject() override;

		static const String& DataType();

		void setTransform(rg::TransformBasePtr<2, 2> transform);
		rg::TransformBasePtr<2, 2> getTransform() const;

		bool empty() const;
		void clear();

	protected:
		Image2DRegistrationTransformDataObject();

	private:
		rg::TransformBasePtr<2, 2> m_transform;
	};
}
