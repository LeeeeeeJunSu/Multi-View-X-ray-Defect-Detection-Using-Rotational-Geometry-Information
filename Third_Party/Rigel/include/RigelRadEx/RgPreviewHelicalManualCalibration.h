#pragma once
#include "RgRadExDef.h"
#include "RigelRad/RgHelicalGeometry.h"




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(HelicalManualCalibrationSweep);
		rgPointerDeclaration(HelicalManualCalibrationResult);
		rgPointerDeclaration(PreviewHelicalManualCalibration);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	한 슬라이스에 대한 projection offset X sweep 결과입니다 (부록 A-6).
		/// 		offset 후보마다 재구성된 축(axial) 슬라이스와 선명도 측정치를 담습니다.
		/// 		사용자 수동 픽이 1차 UX 이고, getOptimalValue() 는 선명도 최대 기본 추천입니다.
		class RIGELRADEX_API HelicalManualCalibrationSweep : public Object
		{
		public:
			using Self = HelicalManualCalibrationSweep;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(HelicalManualCalibrationSweep);
			rgNewMacro(Self);

		public:
			virtual ~HelicalManualCalibrationSweep();

			/// @brief	이 sweep 이 측정한 슬라이스의 world z (mm) — withOffsetTilt 의 z 인자로 사용.
			double getSliceZ() const { return m_sliceZ; }
			void setSliceZ(double val) { m_sliceZ = val; }

			/// @brief	후보 추가 (offset 값, 재구성 슬라이스, 선명도 측정치).
			void add(float offsetU, RgImage2fPtr slice, float measure);

			size_t size() const { return m_values.size(); }
			float getValue(size_t idx) const { return m_values[idx]; }
			RgImage2fPtr getSlice(size_t idx) const { return m_slices[idx]; }
			float getMeasure(size_t idx) const { return m_measures[idx]; }

			/// @brief	선명도 측정치가 최대인 offset 값 (기본 추천). 비어 있으면 0.
			float getOptimalValue() const;

		protected:
			HelicalManualCalibrationSweep();

		private:
			double m_sliceZ = 0;
			std::vector<float> m_values;
			std::vector<RgImage2fPtr> m_slices;
			std::vector<float> m_measures;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	상/하 두 슬라이스의 offset X sweep 결과 묶음입니다.
		/// 		UI 가 각 sweep 에서 offset 을 픽한 뒤
		/// 		HelicalGeometry::withOffsetTilt(bottom->getSliceZ(), offBottom,
		/// 		top->getSliceZ(), offTop) 으로 tilt 반영 geometry 를 얻습니다.
		class RIGELRADEX_API HelicalManualCalibrationResult : public Object
		{
		public:
			using Self = HelicalManualCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(HelicalManualCalibrationResult);
			rgNewMacro(Self);

		public:
			virtual ~HelicalManualCalibrationResult();

			HelicalManualCalibrationSweepPtr getBottom() const { return m_bottom; }
			HelicalManualCalibrationSweepPtr getTop() const { return m_top; }
			void setBottom(HelicalManualCalibrationSweepPtr val) { m_bottom = val; }
			void setTop(HelicalManualCalibrationSweepPtr val) { m_top = val; }

			/// @brief	두 슬라이스의 z 간격이 짧아 tilt 기울기 정밀도가 낮을 수 있음을 경고.
			/// 		(기울기 오차 ≈ offset step / 베이스라인)
			bool getShortBaselineWarning() const { return m_shortBaselineWarning; }
			void setShortBaselineWarning(bool val) { m_shortBaselineWarning = val; }

		protected:
			HelicalManualCalibrationResult();

		private:
			HelicalManualCalibrationSweepPtr m_bottom;
			HelicalManualCalibrationSweepPtr m_top;
			bool m_shortBaselineWarning = false;
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Helical CT 수동 geometry calibration 프리뷰입니다 (부록 A-6).
		///
		/// 		갠트리(소스+디텍터)가 z 이송 중 기울면 회전축의 검출기상 투영
		/// 		(projection offset X)이 소스 z 에 선형으로 드리프트합니다. 상/하 두 축(axial)
		/// 		슬라이스를 각각 offset X 후보 범위로 sweep 재구성해 제공하고, 사용자가
		/// 		슬라이스별로 offset 을 픽하면 HelicalGeometry::withOffsetTilt 로 tilt 를
		/// 		geometry 에 반영합니다.
		///
		/// 		CBCT 의 PreviewManualGeometryCalibration 대응이지만 offset X 단일 파라미터·
		/// 		축 슬라이스 2장으로 축소했고, 재구성은 경량 slice 경로
		/// 		(HelicalSliceReconstruction: rebin 1회 + ramp 1회 + 후보당 2D BP)를 씁니다.
		/// 		offset 적용은 CBCT InternalManualCalibration 과 같은 BP 시점 적용입니다.
		///
		/// 		비용: 슬라이스당 rebin ~1초(창 1회전 기준) + 후보당 수십 ms (256²~512² 권장).
		class RIGELRADEX_API PreviewHelicalManualCalibration : public Object
		{
		public:
			using Self = PreviewHelicalManualCalibration;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PreviewHelicalManualCalibration);
			rgNewMacro(Self);

		public:
			virtual ~PreviewHelicalManualCalibration();

			/// @brief	GPU 장치 목록 (rebin/ramp 용 — 첫 활성 장치 사용). null = 장치 0.
			void setComputationDevices(ComputationDevicesPtr val);

			/// @brief	전체 스캔의 helical 기하 (tilt 미반영 nominal).
			void setGeometry(HelicalGeometryPtr val);

			/// @brief	native 투영 스택 (host, 전체 뷰, 저장방향 규약 적용본).
			void setProjectionStack(rg::Image<float, 3>* val);

			/// @brief	하부 슬라이스 사양: XY grid(Size/Spacing/Origin)와 z 위치(Origin[2],
			/// 		Size[2] 는 통상 1 — 2 이상이면 중앙 z 사용)를 기술하는 ImageInfo.
			void setBottomSliceInfo(rg::ImageInfo<3>* val);

			/// @brief	상부 슬라이스 사양 (setBottomSliceInfo 와 동일 형식).
			void setTopSliceInfo(rg::ImageInfo<3>* val);

			/// @brief	슬라이스당 뷰 창 회전수 제한. 기본 1 (측정을 소스 z ≈ 슬라이스 z 로
			/// 		국소화 + 프리뷰 가속, 편향 없음 — A-5.1). 0 = 무제한.
			void setMaxTurns(double val);

		public:
			RgSignal<void(const rg::String&, const float&)> ProgressEvent;

		public:
			/// @brief	상/하 슬라이스를 offset X 범위 [offsetMin, offsetMax) step 간격으로
			/// 		sweep 재구성합니다 (offset 단위: 검출기-평면 mm, CBCT ProjOffsetX 규약).
			/// @return	두 sweep 결과. 중단 시 nullptr.
			HelicalManualCalibrationResultPtr execute(float offsetMin, float offsetMax, float offsetStep,
				rg::Win32Event& stopEvent);

		protected:
			PreviewHelicalManualCalibration();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
