#pragma once
#include "RgHelicalFBPTypes.h"
#include "RgRecon.h"
#include "RigelRad/RgHelicalGeometry.h"
#include "RigelRad/RgHelicalWeightFilter.h"
#include "RigelRad/RgRadDef.h"


namespace rg
{
	namespace rad
	{
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	T	현재 float 만 지원 (helical 파이프라인 블록이 float 전용 —
		/// 			명시적 인스턴스화도 float 만 제공, RgHalf 는 후순위).
		///
		/// @brief	Helical CT 대용량 볼륨 스트리밍 FBP 재구성.
		/// 		투영 스택과 출력 볼륨이 GPU 에 담기지 않는 규모를 z-슬랩 행진으로
		/// 		분할 처리한다 (slab-outer 스트리밍, 설계 문서 부록 A-5 및
		/// 		HelicalCT_NextPlan_LargeVolumeStreaming.md).
		///
		/// 		- 입력: IProjectionSource (native cone-beam 투영, 뷰 단위 pull)
		/// 		- 출력: IVolumeSink (슬랩 단위 z-오프셋 배출)
		/// 		- 피크 GPU: 슬랩(num/den/out) + prepare/weight 청크 버퍼 —
		/// 		  전체 데이터 규모와 무관한 상수
		///
		/// 		v1 지원 범위(validate): 단일 출력 볼륨, 축정렬 direction(대각 ±1),
		/// 		rotationDir=±1. FOV round mask 는 기본 off 를 권장한다.
		template <typename T>
		class RIGELRADEX_API InternalHelicalFBP : public Recon<T>
		{
		public:
			using Self = InternalHelicalFBP;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(InternalHelicalFBP);
			rgNewMacro(Self);

		public:
			virtual ~InternalHelicalFBP();

		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	helical 기하를 설정한다. base geometry 리스트에도 함께 등록되므로
			/// 		setGeometry/setGeometryList 를 따로 부를 필요가 없다 (다른 기하로
			/// 		덮어쓰면 실행 시 예외).
			void setHelicalGeometry(HelicalGeometryPtr val);
			HelicalGeometryPtr getHelicalGeometry() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	GPU 상주 예산 상한 (bytes). 0 이면 장치 computationMemory 로 자동 결정.
			/// 		저예산 강제 테스트와 분할 동작 검증에 사용한다.
			void setGpuMemoryBudget(size_t bytes);
			size_t getGpuMemoryBudget() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	w3d weight 옵션 (mode, 지수 k). 기본 W3D + k 자동(4/h).
			void setWeightOptions(const HelicalWeightOptions& val);
			HelicalWeightOptions getWeightOptions() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	뷰 창/마진 산출용 재구성 관심영역 반경 (mm). 0 이면 sink 볼륨의
			/// 		XY 4모서리(복셀 중심) 회전축 거리 최대값으로 자동 유도 —
			/// 		오프센터 ROI 에서도 창이 과소평가되지 않는다.
			void setFovRadius(double mm);
			double getFovRadius() const;

			void setRampFilterType(RampFilterType val);
			RampFilterType getRampFilterType() const;

			void setRampFilterCutoffFrequency(float val);
			float getRampFilterCutoffFrequency() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	슬랩 창 길이를 회전수로 제한 (multi-turn 중복 제한, preview 용).
			/// 		0 = 무제한(기본). 1 미만 양수는 computeViewWindowForSlab 예외.
			void setMaxTurns(double val);
			double getMaxTurns() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	재구성 결과의 음수 값을 0 으로 강제한다 (슬랩 finalize 직후 적용).
			void setForcePositivity(bool val);
			bool getForcePositivity() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	측정 attenuation 투영 캡처 스택 (host, 전체 뷰 크기). 설정하면 source 에서
			/// 		pull 한 native 뷰를 뷰 인덱스로 기입한다 — 아티팩트 보정 체인의 측정 투영
			/// 		확보용 (InternalFDK::setOutputProjection 대응). nullptr 이면 비활성.
			void setOutputProjection(rg::Image<T, 3>* val);
			rg::Image<T, 3>* getOutputProjection() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	직전 execute 의 스트리밍 계측 결과.
			HelicalStreamingStats getStreamingStats() const;

		protected:
			/// Internal Use !!
			virtual ReconReportPtr internal_execute(Win32Event& stopEvent) override;

		protected:
			InternalHelicalFBP();
			InternalHelicalFBP(const InternalHelicalFBP& rhs) = delete;
			InternalHelicalFBP& operator=(const InternalHelicalFBP& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
