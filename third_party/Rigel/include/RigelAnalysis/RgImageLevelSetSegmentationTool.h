#pragma once
#include "RigelAnalysis/RgImageBlobDataObject.h"
#include "RigelAnalysis/RgImageLevelSetSegmentation.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	enum class Image2DLevelSetMethod
	{
		GeodesicActiveContour,
		ChanVese
	};

	rgPointerDeclaration(Image2DLevelSetSegmentationTool);
	rgPointerDeclaration(Image2DLevelSetSegmentationToolFactory);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Level Set 분할(GAC/Chan-Vese) Pipeline Tool — 2D.
	///
	/// - GAC 속도영상 g 생성 수식(재현성 고정):
	///   `blur = GaussianBlur(image, edgeSigma)` → `gm = GradientMagnitude(blur)` → gmMax 실측 →
	///   `g = Sigmoid(gm, 0, edgeScale×gmMax, 1, 0)` (edgeScale ∈ (0,1], 기본 1).
	/// - initialMask 입력은 maskThreshold 초과 화소를 전경으로 이진화해 사용한다.
	/// - ROI(입력 region) 미지원 — Level Set 알고리즘이 ROI 를 받지 않는다(v1 제외).
	/// - DRLSE(distanceRegWeight>0) 선택 시 재초기화 파라미터는 은닉되며, 위반 조합
	///   (예: 직렬화 로드로 유입된 distanceRegWeight>0 && reinitInterval>0)은 예외가 아니라
	///   Failed 결과로 보고된다.
	/// - CV 의 mu 와 DRLSE 의 distanceRegWeight 는 **강도² 스케일 법칙**을 따른다 — 기본값은
	///   [0,1] 정규화 강도 전제이며, 강도범위 S 인 영상에서는 ×S² 로 키워야 같은 거동이다.
	/// - blobs 출력의 연결성은 **EightConnected CCL 고정**이다(파라미터 노출은 후속).
	/// - **취소는 단계 경계(coarse)**: stopEvent 는 입력 준비/실행/출력 단계 경계에서만 확인된다.
	///   Level Set 반복 루프는 **단일 알고리즘 호출**이라 실행 중 취소가 불가능한 구간이 가장
	///   길다(maxIterations 전체) — 알고리즘 내부 취소 훅은 비목표(후속).
	class RIGELANALYSIS_API Image2DLevelSetSegmentationTool : public PipelineTool
	{
	public:
		using Self = Image2DLevelSetSegmentationTool;
		using Pointer = Image2DLevelSetSegmentationToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DLevelSetSegmentationTool);

	public:
		~Image2DLevelSetSegmentationTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;
		bool loadState(const PipelineSerializedToolCommonState& state,
			const PipelineSerializationContext* context = nullptr) override;

		void setMethod(Image2DLevelSetMethod method);
		Image2DLevelSetMethod getMethod() const;
		void setMaskThreshold(float threshold);
		float getMaskThreshold() const;
		void setMaxIterations(int count);
		int getMaxIterations() const;
		void setRmsThreshold(float value);
		float getRmsThreshold() const;
		void setReinitMethod(LevelSetReinitMethod method);
		LevelSetReinitMethod getReinitMethod() const;
		void setReinitInterval(int interval);
		int getReinitInterval() const;
		void setNarrowBandWidth(int width);
		int getNarrowBandWidth() const;
		void setDistanceRegWeight(float weight);
		float getDistanceRegWeight() const;
		void setPropagationWeight(float weight);
		float getPropagationWeight() const;
		void setCurvatureWeight(float weight);
		float getCurvatureWeight() const;
		void setAdvectionWeight(float weight);
		float getAdvectionWeight() const;
		void setEdgeSigma(float sigma);
		float getEdgeSigma() const;
		void setEdgeScale(float scale);
		float getEdgeScale() const;
		void setLambda1(float value);
		float getLambda1() const;
		void setLambda2(float value);
		float getLambda2() const;
		void setMu(float value);
		float getMu() const;
		void setNu(float value);
		float getNu() const;
		void setEpsilon(float value);
		float getEpsilon() const;

		RgImage2bPtr getLabelImage() const;
		BlobMap2Ptr getBlobMap() const;
		void clearRuntimeResults();
		void updateMethodParameterVisibility();

		rgPipelineToolDefaultSerialization(Image2DLevelSetSegmentationTool);

	protected:
		Image2DLevelSetSegmentationTool();
		void onParameterEdited(const std::vector<size_t>& indexPath) override;

	private:
		RgImage2bPtr m_cachedInitialMask;
		RgImage2fPtr m_cachedSpeedImage;
		RgImage2bPtr m_labelImage;
		BlobMap2Ptr m_blobMap;
	};

	class RIGELANALYSIS_API Image2DLevelSetSegmentationToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DLevelSetSegmentationToolFactory;
		using Pointer = Image2DLevelSetSegmentationToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DLevelSetSegmentationToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DLevelSetSegmentationToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DLevelSetSegmentationToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DLevelSetSegmentationTool, rg::PipelineTool, 0);
