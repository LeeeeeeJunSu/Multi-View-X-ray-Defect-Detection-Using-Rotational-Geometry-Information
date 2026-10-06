#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgStream.h"
#include "RgAutoAlignmentResult.h"

namespace rg
{
	namespace rad
	{
		struct FDKParameter;   // RgInternalFDK.h

		/// @brief	탐색 모드. Local = 현재 geometry 값 주변 소폭(운영 drift 보정, 기본). FullGrid = 넓은 전수 탐색(초기·대폭 오정렬, 옵션).
		enum class AutoAlignmentSearchMode { Local, FullGrid };

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		///	@tparam	T	Internal pixel type (float).
		///
		/// @brief	CT geometry auto-alignment.
		///			transmittance projection stack + nominal geometry 로부터 geometry misalignment
		///			(ProjectionOffsetX, InplaneRotation)를 추정한다. coarse 탐색 후 원본 해상도의
		///			fine 탐색으로 정밀화하며, 결과는 AutoAlignmentResult 로 반환된다.
		template <typename T>
		class RIGELRADEX_API AutoAlignment : public Object
		{
		public:
			using Self = AutoAlignment;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(AutoAlignment);
			rgNewMacro(Self);

		public:
			virtual ~AutoAlignment();

			void setComputationDevices(ComputationDevicesPtr val);
			void setGeometry(rg::rad::ThreeDGeometry* val);
			void setTransmittanceStack(rg::Image<ushort, 3>* val);

			// 재구성에 반영할 scan 파라미터(ShortScan/OffsetScan/LocalScan/TruncationCorrectionFactor 등).
			// 기본값: LocalScan on + truncation 1.0.
			void setFDKParameter(const FDKParameter& val);

			void setViewStride(int val);                   // 기본 1(full).
			void setSmoothSigma(float val);                // 투영 잡음 제거 Gaussian sigma. 기본 1.0, 0=off.

			// 디버그: 지정 시 coarse 재구성 볼륨(initvol_*.raw)과 ROI 강조 볼륨(roi_highlight_*.raw)을
			// 해당 폴더에 저장한다(playground 와 동일 포맷). 빈 문자열(기본) = off.
			void setDebugDumpDir(const rg::String& val);

			void setSearchMode(AutoAlignmentSearchMode val);  // 기본 Local

			// 추정 대상 선택: ProjectionOffsetX / InplaneRotation. 기본 (true, true).
			// 비활성 파라미터는 base geometry 값으로 고정되며 탐색에서 제외된다.
			void setEstimationParameters(bool offX, bool inplane);

			// Local: 현재값 ± radius 를 step 간격으로. (파라미터별 개별 설정)
			void setLocalWindowOffsetX(float radius, float step);   // 기본 ±2.0 / 0.25
			void setLocalWindowInplane(float radius, float step);   // 기본 ±1.0 / 0.5
			// FullGrid: 절대 범위 [min, max] 를 step 간격으로. (파라미터별 개별 설정)
			void setFullGridRangeOffsetX(float minVal, float maxVal, float step);   // 기본 [-8, 8] / 0.5
			void setFullGridRangeInplane(float minVal, float maxVal, float step);   // 기본 [-2, 2] / 1.0

			// CoR(X) 사전 추정 (사이노그램 쌍별 중복성, SinogramCorCalibration) — 하이브리드 게이트.
			// 기본 on. focus 는 평소대로 X 를 탐색하고, coarse 결과가 사전 추정 시드와 게이트 폭
			// (검출기 픽셀 피치 기반) 이상 어긋나면 focus 의 X 를 기각하고 시드로 고정한 뒤
			// inplane 만 재최적화한다. 합치하면 focus 결과를 그대로 채택한다(시드는 교차 검증자).
			// 추정 무효(기울어진 궤적·스팬 미달 등)면 기존 경로 그대로.
			void setCorPreEstimation(bool val);          // 기본 true

			// MI 재투영 시드 폴백 (MiReprojectionCalibration) — SinogramCor 가 무효(기울어진 궤적 등)일 때만
			// 실행되는 2차 시드. 궤적 형태 무관이라 oblique 데이터를 커버하지만 후보마다 재구성이 필요해
			// 수십 초가 든다. 기본 off (관측된 실패 사례는 SinogramCor 가 커버 — oblique 에서 joint 추정을
			// 쓰는 경우 on 권장). 채택 시 시드 처리(게이트 포함)는 SinogramCor 와 동일하며, Result 의
			// seedSource 로 출처를 구분한다.
			void setMiFallback(bool val);                // 기본 false

		public:
			AutoAlignmentResultPtr execute(Win32Event& stopEvent);

			RgSignal<void(const rg::String& step, const float&)>& progressEvent();

		protected:
			AutoAlignment();
			AutoAlignment(const AutoAlignment& rhs) = delete;
			AutoAlignment& operator=(const AutoAlignment& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
			RgSignal<void(const rg::String& step, const float&)> m_progressEvent;
		};
	}
}
