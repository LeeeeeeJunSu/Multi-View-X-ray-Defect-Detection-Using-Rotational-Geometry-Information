#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelCore/RgComputationDevices.h"
#include "RigelCore/RgStream.h"
#include "RgFDKParameter.h"
#include <vector>

// =================================================================================================
// InternalAlignmentEngine — AutoAlignment(정적, 뷰 공통 파라미터) 와 AutoJitterCorrection(동적,
//   각도 의존 궤적) 이 공유하는 공통 배관.
//
//   설계 원칙: 설정 상태(geometry/transmittance/fdk/...)는 각 공개 클래스가 소유한다. 여기서는
//   상태를 갖지 않고 순수 공통 함수만 제공하며, 입력은 Config 로 전달한다. 두 클래스의 유일한
//   차이는 "후보 per-view geometry 를 어떻게 만들고 어떤 축으로 탐색하느냐"이므로, 재구성/ROI/
//   ProjectionMatrix 배관은 이 엔진 하나로 공유하고 파라미터화/탐색만 각 클래스가 담당한다.
//
//   상세 근거/검증: AI_Spec/WorkReports/AutoAlignmentDynamicTrajectoryPlan.md,
//   메모리 geocal-roi-selector.md.
// =================================================================================================

namespace rg
{
	namespace rad
	{
		// AutoAlignment / AutoJitterCorrection 공용 ROI (물리 격자 + 관측성 weight).
		struct AlignmentRoi
		{
			RgSize3u idxMin, idxMax;
			rg::ImageInfo<3>::Pointer info;   // 물리 격자
			float weight = 0.f;
		};

		class InternalAlignmentEngine
		{
		public:
			// 기본 재구성 파라미터: LocalScan on + truncation 1.0 (기존 검증 파이프라인과 동치).
			static FDKParameter defaultFdkParameter();

			// 공통 입력. 각 공개 클래스가 자신의 setter 값으로 채워 넘긴다.
			struct Config
			{
				ComputationDevicesPtr  devs;
				ThreeDGeometry*        geometry = nullptr;
				rg::Image<ushort, 3>*  transmittance = nullptr;
				FDKParameter           fdk = defaultFdkParameter();
				int    maxRoi = 20;
				int    viewStride = 1;
				uint   volXY = 256;
				uint   binOverride = 0;            // 0=자동(volXY 기준 2^k). >0 강제 — 1 이면 입력 해상도 그대로.
				float  fovFracXY = 0.70f;
				float  coarseSmoothSigma = 1.0f;   // coarse 투영 잡음 제거 Gaussian sigma(0=off).
				rg::String debugDir;               // 비어있지 않으면 coarse 볼륨/ROI overlay 저장.
			};

			// ---- coarse 파이프라인 ----
			// 프레임 단위 binning + Gaussian smooth + transmission→attenuation. outBin = 적용 binning.
			// memType = RgMemHost 지정 시 프레임 처리(GPU)는 그대로 두고 결과 스택만 host 에
			// 적재한다(대용량 fine 스택 — GPU 상주 불가 스케일용).
			static rg::Image<float, 3>::Pointer buildCoarseStack(const Config& cfg, uint& outBin,
			                                                     RgMemType memType = RgMemGpu);
			// viewStride 서브샘플 geometry (탐색용 base).
			static ThreeDGeometryPtr subGeometry(ThreeDGeometry* geometry, uint stride);
			// FOV 축소(fovFracXY) + 등방 spacing 축소 볼륨 info.
			static rg::ImageInfo<3>::Pointer reducedVolumeInfo(const Config& cfg, rg::Image<float, 3>* proj);
			// Mayo 재투영 정렬용 볼륨 info — reducedVolumeInfo 의 일반화.
			//   xyScale: getReconstructionFov XY 대비 배율(1.0 = default FOV, >1 확장 가능 —
			//            truncation 데이터에서 재투영 내용 부족을 줄인다).
			//   includeCone: z 의 cone region 포함 여부(재투영 내용 완전성 — v-방향).
			//   voxelSize: 등방 voxel 크기[mm]. 0 = CP 탐색과 동일(fovFracXY·FOVx / volXY) —
			//              (xyScale = cfg.fovFracXY, includeCone = false, voxelSize = 0) 이면
			//              reducedVolumeInfo 와 동일 격자를 재현한다(등가성 보장).
			static rg::ImageInfo<3>::Pointer mayoVolumeInfo(const Config& cfg, rg::Image<float, 3>* proj,
			                                                float xyScale, bool includeCone, float voxelSize = 0.f);
			// FDKEngine 순서 스택 필터링: FDKWeight → shortScan → offsetScan(확장) → ramp.
			static rg::Image<float, 3>::Pointer filterStack(const Config& cfg, rg::Image<float, 3>* atten, ThreeDGeometry* geom);
			// 저수준 FDK: 필터 1회(base geom) 후 whole volume backproject.
			static rg::Image<float, 3>::Pointer reconVolume(const Config& cfg, rg::Image<float, 3>* atten, ThreeDGeometry* geom, rg::ImageInfo<3>* volInfo);

			// ---- ROI 선택 ----
			// ImageRoiSelector 후보 + Fisher/score 하이브리드 선발. estX/estY/estInplane 은 관측성
			//   motion field 구성용 — estY 는 동적(궤적) 추정에서 활성(정적 경로는 false).
			static std::vector<AlignmentRoi> selectRois(const Config& cfg, rg::Image<float, 3>* vol, float& outCondNumber,
			                                            bool estX, bool estY, bool estInplane,
			                                            double* tCandidates = nullptr, double* tSelect = nullptr);

			// coarse 재구성/ROI 확인용 덤프 (debugDir 비어있으면 no-op).
			static void dumpCoarseDebug(const Config& cfg, rg::Image<float, 3>* vol, const std::vector<AlignmentRoi>& rois);

			// ---- geometry 헬퍼 (무상태) ----
			// 전 뷰 ProjectionOffsetX 에 상수 dxMm 를 더한 geometry 사본 (정적 X 후보/채택 조립).
			// 나머지 파라미터는 그대로 복사한다 — 기지 오프셋 보존.
			static ThreeDGeometryPtr shiftAllProjectionOffsetX(ThreeDGeometry* base, float dxMm);
			// internals::getProjectionMatrix 와 동일 산식(공개 API 만 사용, rot-center perspFactor 정규화 포함).
			static RgMatrix3x4f projectionMatrixFor(rg::ImageBase<2>* projection, ThreeDGeometry* geometry, int viewIdx,
			                                        rg::ImageBase<3>* volume);
		};
	}
}
