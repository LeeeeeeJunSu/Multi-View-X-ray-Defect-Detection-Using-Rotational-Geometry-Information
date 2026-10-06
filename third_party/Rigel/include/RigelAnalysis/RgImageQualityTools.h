#pragma once

#include "RigelPipeline/RgPipelineAnalysisToolBase.h"
#include "RigelPipeline/RgPipelineToolFactory.h"
#include "RigelAnalysis/RgDqeAnalyzer.h"
#include "RigelAnalysis/RgGCnrAnalyzer.h"
#include "RigelAnalysis/RgMtfAnalyzer.h"
#include "RigelAnalysis/RgNpsAnalyzer.h"
#include "RigelAnalysis/RgSnrAnalyzer.h"

namespace rg
{
	enum class RqaStandard;
	rgPointerDeclaration(Image2DSnrTool);
	rgPointerDeclaration(Image2DSnrToolFactory);
	rgPointerDeclaration(Image2DGCnrTool);
	rgPointerDeclaration(Image2DGCnrToolFactory);
	rgPointerDeclaration(Image2DDqeTool);
	rgPointerDeclaration(Image2DDqeToolFactory);

	class RIGELANALYSIS_API Image2DSnrTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = Image2DSnrTool;
		using Pointer = Image2DSnrToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSnrTool);

		~Image2DSnrTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& region);
		bool getAnalysisRegion(RgBox2f& region) const;

		/**
		 * @brief 마지막 실행의 SNR 분석 결과를 반환한다.
		 * @return SNR 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		SnrAnalysisResultPtr getSnrResult() const;

		rgPipelineToolDefaultSerialization(Image2DSnrTool);

	protected:
		Image2DSnrTool();
	};

	class RIGELANALYSIS_API Image2DSnrToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DSnrToolFactory;
		using Pointer = Image2DSnrToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSnrToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~Image2DSnrToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DSnrToolFactory();
	};

	class RIGELANALYSIS_API Image2DGCnrTool : public Image2DAnalysisToolBase
	{
	public:
		using Self = Image2DGCnrTool;
		using Pointer = Image2DGCnrToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGCnrTool);

		~Image2DGCnrTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setAnalysisRegion(const RgBox2f& foregroundRegion);
		bool getAnalysisRegion(RgBox2f& foregroundRegion) const;
		void setAnalysisRegions(const RgBox2f& foregroundRegion, const RgBox2f& backgroundRegion);
		bool getBackgroundRegion(RgBox2f& backgroundRegion) const;
		void setUseSeparateBackgroundRoi(bool use);
		bool getUseSeparateBackgroundRoi() const;
		void setNumBins(int numBins);
		int getNumBins() const;
		void setInnerScale(float scale);
		float getInnerScale() const;
		void setOuterScale(float scale);
		float getOuterScale() const;

		/**
		 * @brief 마지막 실행의 CNR/gCNR 분석 결과를 반환한다.
		 * @return CNR/gCNR 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		GCnrAnalysisResultPtr getGCnrResult() const;

		rgPipelineToolDefaultSerialization(Image2DGCnrTool);

	protected:
		Image2DGCnrTool();
	};

	class RIGELANALYSIS_API Image2DGCnrToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DGCnrToolFactory;
		using Pointer = Image2DGCnrToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DGCnrToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~Image2DGCnrToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DGCnrToolFactory();
	};

	class RIGELANALYSIS_API Image2DDqeTool : public PipelineTool
	{
	public:
		using Self = Image2DDqeTool;
		using Pointer = Image2DDqeToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDqeTool);

		~Image2DDqeTool() override;
		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;

		void setMtf(MtfPtr mtf);
		MtfPtr getMtf() const;
		void setNps(NpsPtr nps);
		NpsPtr getNps() const;
		void setExposure(float exposure);
		float getExposure() const;
		void setRqaStandard(RqaStandard standard);
		RqaStandard getRqaStandard() const;
		void setCustomQValue(float qValue);
		float getCustomQValue() const;

		/**
		 * @brief 마지막 실행의 DQE 분석 결과를 반환한다.
		 * @return DQE 분석 결과. 아직 실행하지 않았거나 실패했으면 null 이다.
		 */
		DqeAnalysisResultPtr getDqeResult() const;

		rgPipelineToolDefaultSerialization(Image2DDqeTool);

	protected:
		Image2DDqeTool();
	};

	class RIGELANALYSIS_API Image2DDqeToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DDqeToolFactory;
		using Pointer = Image2DDqeToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DDqeToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

		~Image2DDqeToolFactory() override;
		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DDqeToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DSnrTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DGCnrTool, rg::PipelineTool, 0);
rgRegisterSerializableClass(rg::Image2DDqeTool, rg::PipelineTool, 0);
