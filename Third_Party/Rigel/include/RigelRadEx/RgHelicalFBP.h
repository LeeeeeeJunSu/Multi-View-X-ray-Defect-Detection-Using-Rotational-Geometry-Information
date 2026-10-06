#pragma once
#include "RgRecon.h"
#include "RgRadExDef.h"
#include "RigelRad/RgHelicalGeometry.h"
#include "RigelRad/RgHelicalWeightFilter.h"
#include "RigelRad/RgRadDef.h"
#include "RgHelicalFBPTypes.h"




namespace rg
{
	namespace rad
	{
		struct SMARTParameter;

		/**
		 * @brief HelicalFBP 재구성 설정 파라미터 묶음 (FDKParameter 대응).
		 *        I/O(projection source, volume sink, geometry)는 포함하지 않는다.
		 *        helical 에 해당 없는 short/offset/local scan, cosine weighting 은 없다.
		 */
		struct HelicalFBPParameter
		{
			RampFilterType RampFilter = RampFilterType::RamLak;
			float RampFilterCutoffFrequency = 1.0f;
			HelicalWeightOptions WeightOptions;   ///< w3d 모드/지수 k (k≤0 = 자동 4/h)
			double FovRadiusMm = 0.0;             ///< 0 = sink 볼륨에서 자동 유도
			double MaxTurns = 0.0;                ///< 0 = 무제한 (preview 용 창 캡)
			bool ForcePositivity = false;
		};

		/**
		 * @ingroup RadClass
		 * @class HelicalFBP
		 * @brief Helical CT 재구성의 공개 오케스트레이터입니다.
		 *
		 * CBCT 의 FDK 클래스와 동일한 2계층 구조로, 이 클래스는 공개 설정과 SMART 보정 체인을 조립하고 실제 대용량 분할 실행은
		 * InternalHelicalFBP(슬랩 행진 + 슬라이딩 링 스트리밍)에 위임합니다.
		 * 투영 스택과 출력 볼륨이 GPU 에 담기지 않는 규모를 처리하며, GPU 예산에 따라
		 * 링 모드(전송 ~1배)와 row 밴드 모드가 자동 선택됩니다.
		 *
		 * 주요 기능:
		 * - 램프 필터 유형/차단 주파수, w3d weight 옵션(모드/지수)
		 * - FOV 반경/창 회전수 제한/GPU 예산 설정 (0 = 자동)
		 * - SMART(MAR/BHC) 보정 시 Initial → SMART → Corrected Helical 재구성
		 * - Force Positivity, 최종 재구성 입력 투영 캡처(OutputProjection)
		 * - 스트리밍 계측 조회 (getStreamingStats)
		 *
		 * helical 에 해당 없는 Short/Offset/Local Scan, FDK cosine weighting, NLBP는 제공하지 않습니다.
		 *
		 * @tparam T 재구성 데이터 타입 — 현재 float 만 지원 (helical 파이프라인이 float 전용)
		 */
		template <typename T>
		class RIGELRADEX_API HelicalFBP : public Recon<T>
		{
		public:
			using Self = HelicalFBP;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(HelicalFBP);
			rgNewMacro(Self);

		public:
			virtual ~HelicalFBP();

		public:
			/**
			 * @brief helical 기하를 설정합니다. base geometry 리스트에도 함께 등록되므로
			 *        setGeometry/setGeometryList 를 따로 부를 필요가 없습니다.
			 */
			void setHelicalGeometry(HelicalGeometryPtr val);
			HelicalGeometryPtr getHelicalGeometry() const;

			/** @brief 램프 필터 유형 (기본 RamLak). */
			void setRampFilterType(rg::rad::RampFilterType val);
			rg::rad::RampFilterType getRampFilterType() const;

			/** @brief 램프 필터 차단 주파수 (기본 1, 0 에 가까울수록 고주파 제거). */
			void setRampFilterCutoffFrequency(float val);
			float getRampFilterCutoffFrequency() const;

			/** @brief w3d weight 옵션 (모드, 지수 k — k≤0 이면 4/h 자동). */
			void setWeightOptions(const HelicalWeightOptions& val);
			HelicalWeightOptions getWeightOptions() const;

			/**
			 * @brief 뷰 창/row 밴드 산출용 재구성 관심영역 반경 (mm).
			 *        0 이면 sink 볼륨의 XY 모서리(복셀 중심) 반경으로 자동 유도.
			 */
			void setFovRadius(double mm);
			double getFovRadius() const;

			/** @brief 슬랩 창 길이 회전수 제한 (preview 용, 0 = 무제한). */
			void setMaxTurns(double val);
			double getMaxTurns() const;

			/** @brief GPU 상주 예산 상한 (bytes, 0 = 장치 메모리 자동). */
			void setGpuMemoryBudget(size_t bytes);
			size_t getGpuMemoryBudget() const;

			/** @brief 재구성 결과의 음수 값을 0 으로 강제합니다. */
			void setForcePositivity(bool val);
			bool getForcePositivity() const;

			/**
			 * @brief SMART(Streak & Metal Artifact Reduction Technique) 파라미터를 설정합니다.
			 *        Materials가 비어 있지 않으면 단일 볼륨 Initial → SMART → Corrected 체인이 활성화됩니다.
			 */
			void setSmartParam(const SMARTParameter& val);
			const SMARTParameter& getSmartParam() const;

			/**
			 * @brief 최종 재구성에 실제 사용한 attenuation 투영 캡처 스택을 설정합니다 (host, 전체 뷰 크기).
			 *        SMART off에서는 측정 투영, SMART on에서는 corrected 투영이 기입됩니다.
			 */
			void setOutputProjection(typename rg::Image<T, 3>::Pointer val);
			typename rg::Image<T, 3>::Pointer getOutputProjection() const;

			/**
			 * @brief 재구성 설정 파라미터를 일괄 설정/조회합니다 (개별 setter 와 동일 필드).
			 *        I/O 는 포함하지 않습니다.
			 */
			void setHelicalFbpParameter(const HelicalFBPParameter& val);
			HelicalFBPParameter getHelicalFbpParameter() const;

			/** @brief 최종(Corrected) 재구성의 스트리밍 계측 결과. */
			HelicalStreamingStats getStreamingStats() const;

		protected:
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			HelicalFBP();
			HelicalFBP(const HelicalFBP& rhs) = delete;
			HelicalFBP& operator=(const HelicalFBP& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
