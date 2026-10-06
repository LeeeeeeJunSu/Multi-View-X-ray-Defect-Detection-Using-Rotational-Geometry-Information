#pragma once
#include "RgConebeamGeometryISO.h"




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(HelicalGeometry);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical 스캔 구성 파라미터입니다. (설계 문서 §3.1)
		/// 		내부 표준 표현은 H(mm/rot) 하나로 통일합니다.
		/// 		beta 는 nominal 나선의 world 각도(부록 A-1 world 모델 기준)이며,
		/// 		ISO gantry 각도로의 매핑은 클래스 내부에서 수행합니다.
		struct HelicalScanConfig
		{
			double sod = 0;                  ///< source-isocenter 거리 (mm)
			double sdd = 0;                  ///< source-detector 거리 (mm)
			double detPitchU = 0;            ///< 검출기 픽셀 간격 u (mm)
			double detPitchV = 0;            ///< 검출기 픽셀 간격 v (mm)
			int    nCols = 0;                ///< 검출기 열 수
			int    nRows = 0;                ///< 검출기 행 수
			double detOffsetU = 0;           ///< 검출기 오프셋 u (mm) — rebinning 경로는 아직 미지원(0 필수)
			double detOffsetV = 0;           ///< 검출기 오프셋 v (mm) — rebinning 경로는 아직 미지원(0 필수)
			double heightPerRotation = 0;    ///< H: 회전당 z 이송 (mm/rot). 0 이면 circular
			int    rotationDir = +1;         ///< +1: β 증가 시 z 증가
			int    viewsPerRotation = 0;     ///< 회전당 뷰 수
			int    numViews = 0;             ///< 전체 뷰 수
			double betaStartDeg = 0;         ///< view 0 의 world β (deg)
			double zStart = 0;               ///< view 0 의 소스 z (mm)
			int    activeRowBand[2] = { 0, 0 };  ///< 재구성 사용 row 범위 [first,last]. [0,0]=전체

			// ---- 갠트리 이송축 기울기 보정 (manual geometry calibration, 부록 A-6) ----
			// 갠트리(소스+디텍터)가 z 이송 중 미세하게 기울면 회전축의 검출기상 투영
			// (projection offset X)이 소스 z 에 선형으로 드리프트한다. 아래 두 필드가
			// offsetX(z) = tiltOffsetUAtZ0 + tiltOffsetUSlopePerMm·z (검출기-평면 mm,
			// z = world 소스 z) 를 기술한다. 기본 0 = 보정 없음.
			// 소비처는 cone-parallel BP 의 t-주소 시프트(kIdx += gammaSign·offsetX/detPitchU)
			// 뿐이며, rebin 은 nominal 을 유지한다 (detOffsetU 와 별개 필드 — New() 의
			// detOffset 검증과 무관). CBCT 의 GeoCalFactor::ProjOffsetX 를 BP 에서 적용하는
			// InternalManualCalibration 규약과 일관.
			double tiltOffsetUAtZ0 = 0;       ///< 소스 z=0 에서의 projection offset X (검출기-평면 mm)
			double tiltOffsetUSlopePerMm = 0; ///< d(offsetX)/d(소스 z) (mm/mm)
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	cone angle 품질 등급입니다. half cone angle 이 클수록 FDK 근사 오차가
		/// 		커져 등급이 낮아집니다. (설계 문서 §7.1)
		enum class ConeAngleGrade
		{
			Q1,   ///< half cone ≤ 2° — 2D weighting 만으로 안정 (의료 MDCT 급)
			Q2,   ///< 2° < half cone ≤ 5° — w3d(3D weighting) 전제로 양호
			Q3,   ///< half cone > 5° — FBP 근사 한계 영역, exact/iterative 비교 권장
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	z-슬랩 재구성용 기여 뷰 창입니다. (계획서 §1.3)
		/// 		clamped* 는 요청 창(기하 기여 창 + w3d conjugate 여유)이 스캔 데이터 경계에서
		/// 		잘렸음을 뜻하며, 오류가 아닙니다 — 잘려나간 뷰는 애초에 데이터에 없던 뷰라
		/// 		full 재구성과 동일한 기여 집합을 가지며 validity/weight-sum 정규화가 자동 처리합니다.
		struct HelicalViewWindow
		{
			int  first = 0;             ///< 시작 뷰 인덱스 (포함)
			int  last = 0;              ///< 끝 뷰 인덱스 (포함)
			bool clampedLow = false;    ///< 창 하단이 view 0 에서 잘림
			bool clampedHigh = false;   ///< 창 상단이 view numViews-1 에서 잘림
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	슬랩 재구성에 필요한 검출기 row 밴드입니다 (부록 A-5). 밴드 밖 row 는
		/// 		지정한 뷰 구간에서 슬랩 복셀의 BP 가 참조하지 않으므로 rebin/ramp/weight
		/// 		처리에서 제외해도 결과가 변하지 않습니다.
		struct HelicalRowBand
		{
			int first = 0;   ///< 시작 row (포함, 원 검출기 기준)
			int last = 0;    ///< 끝 row (포함)
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical config 검증 결과입니다. (설계 문서 §3.3)
		struct HelicalValidationReport
		{
			double hMax = 0;                 ///< FOV 반경 기준 normalized pitch 상한
			double h = 0;                    ///< 현재 normalized pitch (active band 기준)
			bool   pitchValid = false;       ///< h ≤ hMax 여부 (데이터 충분성 만족)
			ConeAngleGrade grade = ConeAngleGrade::Q3;   ///< half cone angle 품질 등급
			double halfConeAngleDeg = 0;     ///< active band 의 half cone angle (deg)
			bool   viewSamplingWarning = false;  ///< views/rot < 720 경고
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical 스캔 기하입니다. ConebeamGeometryISO 에서 파생하며,
		/// 		생성 시 nominal 나선(등각도·등피치)으로부터 뷰별 ISO geometry 를 자동 구축합니다.
		///
		/// 		- 개별 뷰: ISO convention 의 유효한 cone-beam 뷰 (기존 FP/행렬 BP 에 그대로 사용)
		/// 		- nominal 나선 스칼라: rebinning 목표 grid / w2d·w3d conjugate / cone-parallel BP
		/// 		  주소계산과 검증기(§3.3)에 사용
		///
		/// 		헬리컬 불변식(등각도·등피치) 보장을 위해 수동 addProjection 은 금지됩니다.
		/// 		실측(캘리브레이션) 뷰별 geometry 로부터의 나선 피팅 생성 경로는 Phase 5 확장 항목.
		/// 		world 모델 좌표 규약은 설계 문서 부록 A-1, ISO 매핑 상수는 부록 A-4 를 따릅니다.
		class RIGELRAD_API HelicalGeometry : public ConebeamGeometryISO
		{
		public:
			using Self = HelicalGeometry;
			using SuperClass = ConebeamGeometryISO;
			rgClassNameMacro(HelicalGeometry);

			///-------------------------------------------------------------------------------------------------
			/// @brief	config 로 helical 기하를 생성합니다. 생성 시 nominal 나선의 뷰별 ISO geometry 를
			/// 		자동 구축합니다.
			///
			/// @param	config	helical 스캔 구성. 유효하지 않은 값(det offset ≠ 0, 필수 파라미터 누락 등)은 예외.
			///
			/// @return	생성된 HelicalGeometry 의 스마트 포인터.
			static HelicalGeometryPtr New(const HelicalScanConfig& config);

			virtual ~HelicalGeometry();

			/// @brief	생성에 사용된 helical 스캔 구성을 반환합니다.
			/// @return	내부 보관 중인 HelicalScanConfig 에 대한 const 참조.
			const HelicalScanConfig& getConfig() const { return m_helicalConfig; }

			// ---- nominal 나선 파생량 ----

			/// @brief	회전당 z 이송 H 를 반환합니다.
			/// @return	H (mm/rot).
			double getHeightPerRotation() const { return m_helicalConfig.heightPerRotation; }

			/// @brief	active band 기준 iso z-coverage L = rows·pitchV·SOD/SDD 를 반환합니다.
			/// @return	L (mm).
			double getCoverage() const;

			/// @brief	normalized pitch h = H/L (active band 기준) 를 반환합니다.
			/// @return	h (무차원).
			double getNormalizedPitch() const;

			/// @brief	지정한 view 의 world β 를 반환합니다.
			/// @param	view	뷰 인덱스 [0, numViews).
			/// @return	world β (deg).
			double getBetaDeg(int view) const;

			/// @brief	world β 에서의 소스 z 좌표 z_s(β) = z0 + dir·(H/2π)·(β − β0) 를 반환합니다.
			/// @param	betaRad	world β (rad).
			/// @return	소스 z (mm).
			double getSourceZ(double betaRad) const;

			/// @brief	지정한 view 의 소스 z 좌표를 반환합니다.
			/// @param	view	뷰 인덱스 [0, numViews).
			/// @return	소스 z (mm).
			double getSourceZOfView(int view) const;

			/// @brief	active band 의 half cone angle 을 반환합니다.
			/// @return	half cone angle (deg).
			double getHalfConeAngleDeg() const;

			// ---- 갠트리 기울기 보정 (manual geometry calibration, 부록 A-6) ----

			/// @brief	소스 z 에서의 projection offset X 를 반환합니다 (검출기-평면 mm).
			/// 		offsetX(z) = tiltOffsetUAtZ0 + tiltOffsetUSlopePerMm·z.
			/// @param	z	world 소스 z (mm).
			/// @return	projection offset X (mm).
			double offsetUAtZ(double z) const
			{
				return m_helicalConfig.tiltOffsetUAtZ0 + m_helicalConfig.tiltOffsetUSlopePerMm * z;
			}

			/// @brief	상/하 두 소스 z 에서 측정한 offset X 로부터 tilt 두 필드를 도출해
			/// 		config 에 기록합니다. (manual calibration 의 상/하 슬라이스 픽 결과 반영)
			///
			/// @param	config	[in/out] tilt 필드를 기록할 config.
			/// @param	zBottom	하부 측정 소스 z (mm). zTop 과 달라야 합니다.
			/// @param	offsetBottom	하부에서 선택한 offset X (검출기-평면 mm).
			/// @param	zTop	상부 측정 소스 z (mm).
			/// @param	offsetTop	상부에서 선택한 offset X (mm).
			static void deriveOffsetTilt(HelicalScanConfig& config,
				double zBottom, double offsetBottom, double zTop, double offsetTop);

			/// @brief	현재 config 에 deriveOffsetTilt 를 적용한 새 HelicalGeometry 를 반환합니다.
			/// 		manual calibration UI 가 상/하 offset 픽 이후 호출하는 진입점.
			///
			/// @param	zBottom	하부 측정 소스 z (mm).
			/// @param	offsetBottom	하부 offset X (mm).
			/// @param	zTop	상부 측정 소스 z (mm).
			/// @param	offsetTop	상부 offset X (mm).
			/// @return	tilt 가 반영된 새 HelicalGeometry.
			HelicalGeometryPtr withOffsetTilt(double zBottom, double offsetBottom,
				double zTop, double offsetTop) const;

			// ---- 검증기 (설계 문서 §3.3) ----

			/// @brief	주어진 FOV 반경에 대한 데이터 충분성/등급을 검증합니다.
			/// @param	fovRadiusMm	재구성 관심영역(FOV) 반경 (mm).
			/// @return	pitch 유효성·hMax·cone 등급·half cone angle 등을 담은 검증 리포트.
			HelicalValidationReport validate(double fovRadiusMm) const;

			/// @brief	FOV 반경의 점이 π+2γ_f 각도범위 동안 검출기에 투영되는 최대 normalized pitch 를
			/// 		수치(이분법)로 산출합니다.
			/// @param	fovRadiusMm	FOV 반경 (mm).
			/// @return	데이터 충분성을 만족하는 normalized pitch 상한 hMax.
			double computeMaxNormalizedPitch(double fovRadiusMm) const;

			// ---- z-슬랩 최소 재구성 (계획서 §1) ----

			/// @brief	z-슬랩 [z0, z1] 재구성에 필요한 기여 뷰 창을 닫힌식으로 산출합니다.
			///
			/// 		기여 조건은 |z − zSrc(j)| ≤ (L_full/2)·m 이며, L_full 은 **전체 row 기준**
			/// 		z-coverage (nRows·detPitchV·SOD/SDD) 입니다 — rebin/weight/BP 파이프라인이
			/// 		전체 row 로 동작하므로 activeRowBand 기준 coverage 를 쓰면 슬랩과 full
			/// 		재구성의 동일성이 깨집니다. 산출 구간은 w3d conjugate 여유로 양쪽에
			/// 		viewsPerRotation (1회전) 씩 확장한 뒤 [0, numViews−1] 로 클램프합니다.
			///
			/// @param	z0				슬랩 하단 복셀 중심 z (mm). 복셀 중심 범위이며 슬랩 물리 외곽이 아닙니다.
			/// @param	z1				슬랩 상단 복셀 중심 z (mm). z0 ≤ z1 이어야 합니다.
			/// @param	fovRadiusMm		재구성 관심영역 반경 (mm). 자동 마진 m = 1 + fovRadiusMm/SOD 에 사용.
			/// @param	marginFactor	> 0 이면 자동 마진 m 에 곱하는 계수, ≤ 0 이면 자동 마진 그대로.
			/// @param	maxTurns		> 0 이면 창 전체 길이를 슬랩 중심 소스 뷰 기준 maxTurns 회전으로
			/// 						제한합니다 (multi-turn 중복 제한 — preview/GeoCal 용).
			/// 						제한 시 full 재구성과의 동일성은 사라지고 잡음이 증가하지만,
			/// 						w3d + weight-sum 정규화 구조에서 추정치는 편향되지 않습니다.
			/// 						1 미만은 short-scan 가중이 필요한 영역이라 예외. ≤ 0 은 무제한.
			///
			/// @return	기여 뷰 창. 기하 기여 창이 스캔 범위와 전혀 겹치지 않으면(슬랩이 재구성
			/// 		가능 z 범위 밖) 예외를 던집니다. 데이터 경계 클램프는 예외가 아니라
			/// 		clampedLow/High 플래그로 보고합니다.
			HelicalViewWindow computeViewWindowForSlab(double z0, double z1,
				double fovRadiusMm, double marginFactor = 0.0, double maxTurns = 0.0) const;

			/// @brief	연속 뷰 부분구간 [firstView, lastView] 로 부분 helical 기하를 생성합니다.
			/// 		nominal 나선의 연속 부분구간은 그 자체로 nominal 나선이므로, 반환 기하는
			/// 		기존 rebin/weight/BP 파이프라인에 무수정으로 사용할 수 있습니다.
			///
			/// @param	firstView	시작 뷰 인덱스 (포함). 0 ≤ firstView ≤ lastView < numViews.
			/// @param	lastView	끝 뷰 인덱스 (포함). 구간 길이는 최소 2 (rebin 보간 전제).
			///
			/// @return	부분 config (numViews' = lastView−firstView+1, betaStartDeg' = β(firstView),
			/// 		zStart' = zSrc(firstView), 나머지 필드 보존) 로 생성한 HelicalGeometry.
			HelicalGeometryPtr cropViews(int firstView, int lastView) const;

			/// @brief	뷰 구간 [viewFirst, viewLast] 에서 z-슬랩 [z0, z1] 재구성이 참조하는
			/// 		검출기 row 밴드를 보수적 구간 산술로 산출합니다 (부록 A-5).
			/// 		BP row 주소식 v = dz·SDD·R/(ℓ0·s_P) 의 상하계에, rebin 의 native 뷰
			/// 		혼합(±γ_fan)에 따른 소스 z 스프레드와 보간 여유(±2 row)를 더한 것.
			/// 		뷰 청크 분할 처리에서 청크별 union 밴드로 사용합니다.
			///
			/// @param	z0			슬랩 하단 복셀 중심 z (mm).
			/// @param	z1			슬랩 상단 복셀 중심 z (mm). z0 ≤ z1.
			/// @param	fovRadiusMm	재구성 그리드의 최대 in-plane 반경 (mm, 사각 그리드면 모서리 반경).
			/// @param	viewFirst	뷰 구간 시작 (포함).
			/// @param	viewLast	뷰 구간 끝 (포함).
			///
			/// @return	원 검출기 기준 row 밴드 ([0, nRows−1] 로 클램프).
			HelicalRowBand computeRowBandForSlab(double z0, double z1, double fovRadiusMm,
				int viewFirst, int viewLast) const;

			// ---- 헬리컬 불변식 보호: 수동 뷰 추가 금지 ----

			/// @brief	[금지] 수동 뷰 추가. 헬리컬 불변식(등각도·등피치) 보호를 위해 항상 예외를 던집니다.
			/// @param	PMat	사용되지 않습니다.
			/// @return	반환하지 않습니다(예외).
			bool addProjection(const RgMatrix3x4f& PMat) override;

			/// @brief	[금지] 수동 뷰 추가. 헬리컬 불변식(등각도·등피치) 보호를 위해 항상 예외를 던집니다.
			/// @param	param	사용되지 않습니다.
			void addProjection(const GeometryParameter& param) override;

			/// @brief	[금지] 수동 뷰 추가. 헬리컬 불변식(등각도·등피치) 보호를 위해 항상 예외를 던집니다.
			/// @param	sduv	사용되지 않습니다.
			/// @return	반환하지 않습니다(예외).
			bool addProjection(const SDUV& sduv) override;

		protected:
			explicit HelicalGeometry(const HelicalScanConfig& config);

		private:
			HelicalScanConfig m_helicalConfig;
		};
	}
}
