#pragma once
#include "RigelPipeline/RgPipelineDataObject.h"
#include "RgAutoJitterDiagnostics.h"
#include "RigelRad/RgThreeDGeometry.h"
#include <vector>

namespace rg
{
	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	JitterAnalysisTool 의 분석 스냅샷 — display item 생성과 후속 Tool 이 소비하는 값 묶음.
	///
	///			원본 진단(AutoJitterDiagnostics)과 run() 시점에 파생된 지표(레퍼런스 대비 step별
	///			게이지 여집합 상관 등)를 담는다. 레퍼런스 대비 상관은 진단 파일에 저장하지 않고
	///			분석 시 파생한다는 규약(#560)의 소비처다.
	struct JitterAnalysisSnapshot
	{
		rad::AutoJitterDiagnosticsPtr Diagnostics;   ///< 원본 진단(step/뷰/매치/결정 전부)
		rg::String DumpRoot;                         ///< Tier-3 raw 상대 경로 해석 기준(절대경로)
		rad::ThreeDGeometryPtr BaseGeometry;         ///< baseGeometryRelPath 로드 결과(없으면 null)
		rad::ThreeDGeometryPtr ReferenceGeometry;    ///< 선택 입력(없으면 null)
		std::vector<double> ThetaRad;                ///< gantryThetaRad(base) — 없으면 빈 벡터
		std::vector<double> RefDeltaX;               ///< ref.ProjectionOffsetX − base.PO per view
		std::vector<double> RefDeltaY;
		std::vector<double> PerStepCorrX;            ///< step별 게이지 여집합 상관(레퍼런스+θ 있을 때)
		std::vector<double> PerStepCorrY;            ///< steps 와 동일 크기(미산출 step 은 0)
		bool HasReference = false;
		bool HasTheta = false;
	};

	rgPointerDeclaration(JitterAnalysisResult);

	///-------------------------------------------------------------------------------------------------
	/// @ingroup RadClass
	/// @brief	JitterAnalysisTool 출력 DataObject — 불변 분석 스냅샷 래퍼.
	///			출력 전용이라 직렬화하지 않는다(Job 저장 대상은 Tool 파라미터 —
	///			GeometryReproducibilityAnalysisResult 와 동일 규약).
	class RIGELRADEX_API JitterAnalysisResult : public PipelineDataObject
	{
	public:
		using Self = JitterAnalysisResult;
		using Pointer = JitterAnalysisResultPtr;
		rgNewMacro(Self);
		rgClassNameMacro(JitterAnalysisResult);

		~JitterAnalysisResult() override;

		void setSnapshot(std::shared_ptr<const JitterAnalysisSnapshot> snapshot);
		std::shared_ptr<const JitterAnalysisSnapshot> getSnapshot() const;

	protected:
		JitterAnalysisResult();

	private:
		std::shared_ptr<const JitterAnalysisSnapshot> m_snapshot;
	};
}
