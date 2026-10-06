#pragma once
#include "RgRadExDef.h"
#include "RgPreviewHelicalManualCalibration.h"   // HelicalManualCalibrationSweep 재사용




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(HelicalAutoCalibrationMeasurement);
		rgPointerDeclaration(HelicalAutoCalibrationResult);
		rgPointerDeclaration(AutoHelicalCalibration);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	한 측정 밴드(하부 또는 상부)의 자동 offset X 측정 결과입니다 (부록 A-6).
		/// 		자동 선택된 슬라이스 z, 정밀 탐색된 offset, 판별력, 검토용 coarse sweep 과
		/// 		후보 슬라이스 진단(z / 콘텐츠 점수)을 담습니다.
		class RIGELRADEX_API HelicalAutoCalibrationMeasurement : public Object
		{
		public:
			using Self = HelicalAutoCalibrationMeasurement;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(HelicalAutoCalibrationMeasurement);
			rgNewMacro(Self);

		public:
			virtual ~HelicalAutoCalibrationMeasurement();

			/// @brief	자동 선택된 측정 슬라이스의 world z (mm) — withOffsetTilt 의 z 인자.
			double getSliceZ() const { return m_sliceZ; }
			void setSliceZ(double val) { m_sliceZ = val; }

			/// @brief	정밀 탐색된 projection offset X (검출기-평면 mm, CBCT ProjOffsetX 규약).
			float getOffsetU() const { return m_offsetU; }
			void setOffsetU(float val) { m_offsetU = val; }

			/// @brief	선택 슬라이스 coarse sweep 의 판별력 = (피크 − 중앙값) / 중앙값.
			/// 		낮으면(≲0.05) offset 에 둔감한 콘텐츠라 측정 신뢰도가 낮습니다.
			float getPeakProminence() const { return m_peakProminence; }
			void setPeakProminence(float val) { m_peakProminence = val; }

			/// @brief	선택 슬라이스의 coarse sweep (검토/수동 오버라이드용 — manual preview 와 동일 형식).
			HelicalManualCalibrationSweepPtr getSweep() const { return m_sweep; }
			void setSweep(HelicalManualCalibrationSweepPtr val) { m_sweep = val; }

			/// @brief	후보 슬라이스 진단: z 와 콘텐츠 점수(패치 상위 gradient 에너지 합).
			void addCandidate(double z, float score);
			size_t numCandidates() const { return m_candidateZ.size(); }
			double getCandidateZ(size_t idx) const { return m_candidateZ[idx]; }
			float getCandidateScore(size_t idx) const { return m_candidateScore[idx]; }

		protected:
			HelicalAutoCalibrationMeasurement();

		private:
			double m_sliceZ = 0;
			float m_offsetU = 0;
			float m_peakProminence = 0;
			HelicalManualCalibrationSweepPtr m_sweep;
			std::vector<double> m_candidateZ;
			std::vector<float> m_candidateScore;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	상/하 두 밴드의 자동 측정 결과와 도출된 tilt 입니다.
		/// 		getCorrectedGeometry() 가 withOffsetTilt 반영본을 제공하며, 사용자는
		/// 		각 측정의 sweep 을 검토해 수동 픽으로 오버라이드할 수도 있습니다.
		class RIGELRADEX_API HelicalAutoCalibrationResult : public Object
		{
		public:
			using Self = HelicalAutoCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(HelicalAutoCalibrationResult);
			rgNewMacro(Self);

		public:
			virtual ~HelicalAutoCalibrationResult();

			HelicalAutoCalibrationMeasurementPtr getBottom() const { return m_bottom; }
			HelicalAutoCalibrationMeasurementPtr getTop() const { return m_top; }
			void setBottom(HelicalAutoCalibrationMeasurementPtr val) { m_bottom = val; }
			void setTop(HelicalAutoCalibrationMeasurementPtr val) { m_top = val; }

			/// @brief	도출된 tilt: offsetX(z) = atZ0 + slopePerMm·z (deriveOffsetTilt 와 동일).
			double getTiltOffsetUAtZ0() const { return m_tiltAtZ0; }
			double getTiltOffsetUSlopePerMm() const { return m_tiltSlopePerMm; }
			void setTilt(double atZ0, double slopePerMm) { m_tiltAtZ0 = atZ0; m_tiltSlopePerMm = slopePerMm; }

			/// @brief	tilt 가 반영된 새 HelicalGeometry (입력 geometry 의 withOffsetTilt 결과).
			HelicalGeometryPtr getCorrectedGeometry() const { return m_correctedGeometry; }
			void setCorrectedGeometry(HelicalGeometryPtr val) { m_correctedGeometry = val; }

			/// @brief	두 밴드 z 간격이 소스 이동거리의 1/4 미만이면 true (기울기 정밀도 경고).
			bool getShortBaselineWarning() const { return m_shortBaselineWarning; }
			void setShortBaselineWarning(bool val) { m_shortBaselineWarning = val; }

		protected:
			HelicalAutoCalibrationResult();

		private:
			HelicalAutoCalibrationMeasurementPtr m_bottom;
			HelicalAutoCalibrationMeasurementPtr m_top;
			double m_tiltAtZ0 = 0;
			double m_tiltSlopePerMm = 0;
			HelicalGeometryPtr m_correctedGeometry;
			bool m_shortBaselineWarning = false;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 자동 geometry calibration 입니다 (부록 A-6 — offset X tilt 자동 선택).
		///
		/// 		PreviewHelicalManualCalibration 의 자동화: 상/하 측정 밴드에서
		/// 		(1) 후보 슬라이스들을 nominal 재구성해 콘텐츠 점수(고구조 패치 gradient
		/// 		에너지)로 프리필터하고, (2) 상위 슬라이스들의 coarse offset sweep 에서
		/// 		실측 판별력(피크 돌출도)이 최대인 슬라이스를 확정한 뒤, (3) step 축소 +
		/// 		파라볼라 보간으로 offset 을 sub-step 정밀도로 탐색합니다. 두 밴드의
		/// 		(z, offset) 으로 withOffsetTilt 를 도출해 보정 geometry 를 반환합니다.
		///
		/// 		선명도 metric 은 슬라이스 내 고구조 패치 마스크(gradient 상위 k 패치)에서만
		/// 		측정하는 하이브리드가 기본입니다 — 공기 영역 잡음이 metric 을 희석하는 것을
		/// 		막습니다 (CBCT AutoAlignment 의 ROI 개념의 2D 대응). setUsePatchMask(false)
		/// 		로 manual preview 와 동일한 full-slice metric 으로 전환할 수 있습니다.
		///
		/// 		offset X 이외의 파라미터(SOD/SDD, 검출기 틸트 등)는 offline calibration
		/// 		phantom 으로 확정되었다고 가정합니다.
		class RIGELRADEX_API AutoHelicalCalibration : public Object
		{
		public:
			using Self = AutoHelicalCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoHelicalCalibration);
			rgNewMacro(Self);

		public:
			virtual ~AutoHelicalCalibration();

			/// @brief	GPU 장치 목록 (rebin/ramp 용 — 첫 활성 장치 사용). null = 장치 0.
			void setComputationDevices(ComputationDevicesPtr val);

			/// @brief	전체 스캔의 helical 기하 (tilt 미반영 nominal). H > 0 필수.
			void setGeometry(HelicalGeometryPtr val);

			/// @brief	native 투영 스택 (host, 전체 뷰, 저장방향 규약 적용본).
			void setProjectionStack(rg::Image<float, 3>* val);

			/// @brief	평가 슬라이스 XY 그리드 한 변 픽셀 수. 기본 256 (manual preview 권장 하한).
			void setSliceGridSize(uint val);

			/// @brief	평가 슬라이스 FOV 반경 (mm). 0 = 기하 fan 커버리지에서 자동.
			void setFovRadius(double val);

			/// @brief	측정 밴드 배치: 소스 z 이동 구간의 [inset, inset+widthFrac·travel] (하부) /
			/// 		대칭(상부). inset = max(edgeMarginFrac·travel, 0.55·H) — 하한 0.55·H 는
			/// 		슬라이스 측정 창(소스 z ±H/2)이 스캔 끝에서 잘려 offset 이 스캔 중앙 쪽으로
			/// 		수축하는 계통 바이어스를 차단한다. 기본 0.10 / 0.25.
			void setBands(double edgeMarginFrac, double widthFrac);

			/// @brief	밴드당 후보 슬라이스 수 (균일 그리드). 기본 9.
			void setCandidatesPerBand(int val);

			/// @brief	콘텐츠 점수 상위 몇 개 슬라이스를 coarse sweep 으로 판별력 비교할지. 기본 3.
			void setTopSlicesPerBand(int val);

			/// @brief	offset 탐색 범위 ±halfRangeMm, coarse step (mm). 기본 ±2.0 / 0.25.
			void setSearchRange(float halfRangeMm, float coarseStepMm);

			/// @brief	고구조 패치 마스크 metric 사용 여부. 기본 true. false = full-slice metric.
			void setUsePatchMask(bool val);

		public:
			RgSignal<void(const rg::String&, const float&)> ProgressEvent;

		public:
			/// @brief	상/하 밴드 자동 측정 → tilt 도출을 수행합니다.
			/// @return	측정/도출 결과. 중단 시 nullptr.
			HelicalAutoCalibrationResultPtr execute(rg::Win32Event& stopEvent);

		protected:
			AutoHelicalCalibration();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
