#pragma once

#include "RgImageRegistrationTransformDataObject.h"
#include "RgImageRegistration.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DRegistrationTool);
	rgPointerDeclaration(Image2DRegistrationToolFactory);

	class RIGELREGISTRATION_API Image2DRegistrationTool : public PipelineTool
	{
	public:
		using Self = Image2DRegistrationTool;
		using Pointer = Image2DRegistrationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRegistrationTool);

	public:
		~Image2DRegistrationTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

		void setTransformKind(TransformKind kind);
		TransformKind getTransformKind() const;

		void setTransformModelType(TransformModelType type);
		TransformModelType getTransformModelType() const;

		void setNonRigidTransformType(NonRigidTransformType type);
		NonRigidTransformType getNonRigidTransformType() const;

		void setOptimizationType(OptimizationType type);
		OptimizationType getOptimizationType() const;

		void setStepLengthType(StepLengthType type);
		StepLengthType getStepLengthType() const;

		void setSamplingRatio(float ratio);
		float getSamplingRatio() const;

		void setStopCriteria(StopCriteriaType type, float val);
		float getStopCriteria(StopCriteriaType type) const;

		void setMaximumIteration(int iteration);
		int getMaximumIteration() const;

		void setDirectMaximumIteration(int iteration);
		int getDirectMaximumIteration() const;

		void setBSplineMeshSize(const RgSize2u& meshSize);
		RgSize2u getBSplineMeshSize() const;
		RegistrationResult<2>::Pointer getRegistrationResult() const;

		rgPipelineToolDefaultSerialization(Image2DRegistrationTool);

	protected:
		Image2DRegistrationTool();

	private:
		void updateTransformParameterVisibility();
		void clearRegistrationResult();

	private:
		RegistrationResult<2>::Pointer m_registrationResult;
	};

	class RIGELREGISTRATION_API Image2DRegistrationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DRegistrationToolFactory;
		using Pointer = Image2DRegistrationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DRegistrationToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DRegistrationToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DRegistrationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DRegistrationTool, rg::PipelineTool, 0);
