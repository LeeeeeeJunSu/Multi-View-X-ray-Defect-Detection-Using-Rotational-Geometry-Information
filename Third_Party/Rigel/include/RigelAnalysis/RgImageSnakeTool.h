#pragma once
#include "RigelAnalysis/RgSnakeActiveContour.h"
#include "RigelPipeline/RgPipelineTool.h"
#include "RigelPipeline/RgPipelineToolFactory.h"

namespace rg
{
	rgPointerDeclaration(Image2DSnakeTool);
	rgPointerDeclaration(Image2DSnakeToolFactory);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup AnalClass
	/// @brief	Snake(Kass 1988) + GVF 능동 윤곽 Pipeline Tool — 2D.
	///
	/// - 초기 윤곽은 **입력 region 프레임워크**로 받는다(터미널 id = "region", 표시명
	///   "Initial Contour" — UI 로컬 드로잉과 업스트림 GraphicCollection 연결 모두
	///   getEffectiveInputRegions() 로 전달된다). 허용 도형 = Box/RotatedBox/Circle/Ellipse.
	///   우선순위: "region" 터미널에 업스트림이 연결되어 있으면 그 도형을 사용하고, 없으면
	///   로컬(사용자 드로잉) 도형으로 폴백한다 — 연결된 동안 로컬 도형은 무시됨(프레임워크 공통 규약).
	/// - **다중 도형 지원(Variable)**: 도형 N개 → 스네이크 N개 **독립 진화** → 결과 폴리곤 N개.
	///   에지맵/GVF 는 1회 계산해 공유한다. 0개 또는 미지원 도형 → Failed.
	///   (HoughCircle 등 검출 도구가 다중 후보 도형을 넘기는 파이프라인 연계 시나리오.)
	///   출력 순서 규약: 도형 타입 그룹 순(Box→RotatedBox→Circle→Ellipse), 그룹 내 입력 순 —
	///   GraphicCollection 이 타입별로 저장되어 혼합 타입의 원본 인터리브 순서는 보존되지 않는다
	///   (동일 타입만 넘기는 일반 시나리오에서는 입력 순 그대로).
	///   각 도형은 @c samplePointCount 점의 폴리곤으로 균등 샘플링된다(폴리곤 초기 윤곽 직접
	///   입력은 후속).
	/// - 외력장: `blur = GaussianBlur(image, edgeSigma)` → `gm = GradientMagnitude(blur)` →
	///   `f = gm / max(gm)` (에지맵 [0,1] 정규화) → `GVF(f; gvfMu, gvfIterations)`.
	///   GVF 의 @c normalize 는 **내부 고정 true**(단위 힘장) — 미정규화 장은 오목 채널 내부에서
	///   크기가 감쇠해 스네이크 장력에 밀려 진입에 실패한다(U자 팬텀 실측: 14.5px 정지 vs 1.2px 도달).
	/// - **취소는 단계 경계(coarse)**: 에지맵/GVF/각 도형의 Snake 사이에서만 stopEvent 를
	///   확인한다 — 실행 중인 단계는 끝까지 진행된 뒤 취소가 반영된다(알고리즘 내부 취소 훅은 비목표).
	/// - 출력: 결과 폴리곤들(GraphicCollection) + 래스터 윤곽 이미지.
	class RIGELANALYSIS_API Image2DSnakeTool : public PipelineTool
	{
	public:
		using Self = Image2DSnakeTool;
		using Pointer = Image2DSnakeToolPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSnakeTool);

	public:
		~Image2DSnakeTool() override;

		PipelineRunResultPtr run(Win32Event& stopEvent) override;
		PipelineToolPtr copy() const override;
		void copyFrom(const PipelineTool* rhs) override;

		void setEdgeSigma(float sigma);
		float getEdgeSigma() const;
		void setGvfMu(float mu);
		float getGvfMu() const;
		void setGvfIterations(int iterations);
		int getGvfIterations() const;
		void setAlpha(float value);
		float getAlpha() const;
		void setBeta(float value);
		float getBeta() const;
		void setGamma(float value);
		float getGamma() const;
		void setKappa(float value);
		float getKappa() const;
		void setBalloon(float value);
		float getBalloon() const;
		void setIterations(int iterations);
		int getIterations() const;
		void setConvergenceThreshold(float value);
		float getConvergenceThreshold() const;
		void setResampleInterval(int interval);
		int getResampleInterval() const;
		void setSamplePointCount(int count);
		int getSamplePointCount() const;

		const std::vector<std::vector<RgPoint2f>>& getResultContours() const;
		RgImage2bPtr getContourImage() const;
		void clearRuntimeResults();

		rgPipelineToolDefaultSerialization(Image2DSnakeTool);

	protected:
		Image2DSnakeTool();

	private:
		std::vector<std::vector<RgPoint2f>> m_resultContours;
		RgImage2bPtr m_contourImage;
	};

	class RIGELANALYSIS_API Image2DSnakeToolFactory : public PipelineToolFactory
	{
	public:
		using Self = Image2DSnakeToolFactory;
		using Pointer = Image2DSnakeToolFactoryPtr;

		rgNewMacro(Self);
		rgClassNameMacro(Image2DSnakeToolFactory);

		/// 요구 Feature 는 값이므로 cpp 의 rgToolRequiresFeaturesImpl 에 둔다.
		rgToolRequiresFeatures();

	public:
		~Image2DSnakeToolFactory() override;

		String getToolTypeId() const override;
		PipelineToolPtr create() const override;

	protected:
		Image2DSnakeToolFactory();
	};
}

rgRegisterSerializableClass(rg::Image2DSnakeTool, rg::PipelineTool, 0);
