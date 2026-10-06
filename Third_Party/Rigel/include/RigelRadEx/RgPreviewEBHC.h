#pragma once
#include "RigelRadEx/RgEBHCDef.h"
#include "RigelRad/RgProjectionGeometry.hpp"
#include "RigelRad/RgStreakCorrectionMonomial.h"
#include "RigelRadEx/RgEBHC.h"
#include "RigelRadEx/RgFDKParameter.h"
#include "RigelRadEx/RgHelicalFBP.h"   // HelicalFBPParameter
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgVectorX.h"
#include <vector>

namespace rg
{
	namespace rad
	{
		namespace bhc
		{
		// PreviewEBHC(추정/탐색) 설정 — PreviewEBHC 의 입력. 보정 실행 파라미터(EBHCParameter)와 분리.
		// 개별 setter 대신 이 객체에 설정해 setParameter 로 전달한다(MdBHCPreviewParameter 와 동일 방식).
		struct EBHCPreviewParameter
		{
			// --- 보정 모델(monomial) ---
			std::vector<StreakCorrectionMonomialTerm> MonomialTerms = { { 1, 1 }, { 0, 2 } };
			float ThresholdMu = 1.0f;              // 고밀도 경계(mu, 직접 지정)
			float SoftThresholdLowRatio = 0.9f;    // SoftMembership 완화 노브: 하단 0.9 고정, ↓일수록 상단 확장↑(밝은 streak 완화↑)
			// --- 탐색 ---
			EBHCOptimizerMethod OptimizerMethod = EBHCOptimizerMethod::Amoeba;
			float PenaltyWeightRatio = 1.0f;
			float EntropyRangeLowPercentile = 0.01f;
			float EntropyRangeHighPercentile = 0.99f;
			uint NumberOfIteration = 100;
			VectorXf InitialCoefficient;
			float GridSearchHalfRange = 0.3f;      // GridSearch 전용: 각 계수 탐색 반범위 [-r,+r](projection). 계수당 10점 고정 → 10x10=100 전수.
			int   SweepCoefficientIndex = 0;       // Sweep 전용: 훑을 계수 인덱스(0=c11, 1=c02)
			float SweepHalfRange = 0.2f;           // Sweep 전용: 중심(InitialCoefficient) ± 반범위(절대값)
			int   SweepSteps = 21;                 // Sweep 전용: 후보 수(중심 포함 홀수 권장)

			void setThresholdMu(float v) { ThresholdMu = v; }
			void setEntropyRangeTrim(float lo, float hi) { EntropyRangeLowPercentile = lo; EntropyRangeHighPercentile = hi; }

			// ───────────────────────── [LEGACY] 외부 미노출 ─────────────────────────
			// sfEBHC(NonlinearTransform) / HU 변환 / cost-method 선택 파라미터.
			// sfEBHC 가 기존 EBHC 대비 성능이 부족해 외부 노출을 제거함. 내부는
			// EBHC(SoftThreshold) + Entropy + ThresholdMu(mu 직접) 로 고정 동작한다(impl 기본값).
			// 복원: 아래 필드/세터를 되살리고 PreviewEBHC::setParameter 매핑을 복구한다.
			//   EBHCTransformMethod TransformMethod = EBHCTransformMethod::SoftThreshold;
			//   EBHCCostMethod CostMethod = EBHCCostMethod::Entropy;
			//   float MuWater = 0.0f; bool MuWaterSet = false;
			//   float ThresholdHu = 0.0f; bool UseThresholdMu = true;
			//   float EtaMuInv = 0.0f;
			//   void setMuWater(float v) { MuWater = v; MuWaterSet = true; }
			//   void setThresholdHu(float hu) { ThresholdHu = hu; UseThresholdMu = false; }
			//   void setThresholdHu(float hu, float waterMu) { ThresholdHu = hu; ThresholdMu = waterMu * (1.0f + hu / 1000.0f); UseThresholdMu = true; }
			//   void setEtaMuInv(float v) { EtaMuInv = v; }
			//   void setEtaHuInv(float etaHu, float waterMu) { EtaMuInv = etaHu * 1000.0f / waterMu; }
			// ────────────────────────────────────────────────────────────────────────
		};

		template <typename T, uint Dim>
		class PreviewEBHC;


		struct EBHCCostHistory
		{
			double BaseCost = 0.0;
			double RangePenalty = 0.0;
			double HighDensityMeanPenalty = 0.0;
			double TotalPenalty = 0.0;
			double TotalCost = 0.0;
			double BaseCostDelta = 0.0;
			double TotalPenaltyDelta = 0.0;
			double PenaltyRatio = 0.0;
		};

		template <typename T, uint Dim>
		class RIGELRADEX_API PreviewEBHCHistory : public Object
		{
		public:
			using Self = PreviewEBHCHistory;
			using Pointer = std::shared_ptr<Self>;
			using ImagePtr = typename rg::Image<T, Dim>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewEBHCHistory);

		public:
			virtual ~PreviewEBHCHistory();

		public:
			size_t numOfHistory() const;
			const VectorXf& getCoefficient(size_t idx) const;
			VectorXf getLastCoefficient() const;
			double getCost(size_t idx) const;
			const EBHCCostHistory& getCostHistory(size_t idx) const;
			double getPenaltyRatio(size_t idx) const;
			ImagePtr getImage(size_t idx) const;
			bool hasCorrectionParameter() const;
			const bhc::EBHCParameter& getCorrectionParameter() const;
			const String& getStopConditionDescription() const;
			void write(const String& dir, bool deleteIfExists) const;
			// optimizer 로 자동 결정된 정렬키(GridSearch→DiffFromOriginalL1, 그 외→Entropy).
			bhc::EBHCSortKey sortKey() const;
			// 자동 정렬키 기준 오름차순 정렬한 History 인덱스(view). UI 소비 단일 경로.
			std::vector<size_t> sortedIndices(rg::Image<uchar, Dim>* roiMask = nullptr) const;
			// 선택 인덱스의 적용 파라미터: 기준 파라미터 + 해당 후보의 계수. (PreviewMdBHCHistory 와 동일 convention)
			EBHCParameter getParameter(size_t idx) const;

		public:
			void addResult(const VectorXf& coefficient, double cost, ImagePtr image);
			void addResult(const VectorXf& coefficient, const EBHCCostHistory& cost, ImagePtr image);
			void setStopConditionDescription(const String& val);

		protected:
			PreviewEBHCHistory();

		private:
			PreviewEBHCHistory(const PreviewEBHCHistory& rhs) = delete;
			PreviewEBHCHistory& operator=(const PreviewEBHCHistory& rhs) = delete;
			void setCorrectionParameter(const bhc::EBHCParameter& val);
			void setSortKey(bhc::EBHCSortKey key);
			// 명시 키 정렬(내부/진단용). 무인자 sortedIndices 가 m_sortKey 로 위임.
			std::vector<size_t> sortedIndices(bhc::EBHCSortKey key, rg::Image<uchar, Dim>* roiMask) const;
			void printSelf(std::wostream& os, Indent indent) const override;
			friend class PreviewEBHC<T, Dim>;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		template <typename T, uint Dim>
		class RIGELRADEX_API PreviewEBHC : public Object
		{
		public:
			using Self = PreviewEBHC;
			using Pointer = std::shared_ptr<Self>;
			using ResultPtr = typename PreviewEBHCHistory<T, Dim>::Pointer;
			rgNewMacro(Self);
			rgClassNameMacro(PreviewEBHC);

		public:
			virtual ~PreviewEBHC();

		public:
			void setProjectionStack(rg::Image<T, Dim>* projection);
			void setGeometry(ProjectionGeometry<Dim>* val);
			void setPreviewRoiInfo(rg::ImageInfo<Dim>* val);
			void setParameter(const EBHCPreviewParameter& val);   // 변환/탐색 설정 일괄
			void setCostMask(rg::Image<uchar, Dim>* val);
			void setFdkParameter(const FDKParameter& val);   // 외부에서 재구성 파라미터 주입(LocalScan 등 포함)
			void setHelicalFbpParameter(const HelicalFBPParameter& val); // HelicalGeometry 사용 시 재구성 설정
			void setGpuMemoryBudget(size_t bytes);           // Helical preview GPU 스트리밍 예산(0=자동)
			void setComputationDevices(ComputationDevicesPtr val);

		public:
			RgSignal<void(float progress)> ProgressEvent;

		public:
			ResultPtr execute(Win32Event& stopEvent);

		protected:
			PreviewEBHC();

		private:
			PreviewEBHC(const PreviewEBHC& rhs) = delete;
			PreviewEBHC& operator=(const PreviewEBHC& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};

		}
	}
}
