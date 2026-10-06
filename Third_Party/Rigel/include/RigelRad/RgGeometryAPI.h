#pragma once
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRad/RgHelicalGeometry.h"



namespace rg
{
	namespace rad
	{
		/**
		 * @brief Linear Tomosynthesis geometry를 생성한다.
		 *
		 * Source와 detector가 X 방향으로 선형 이동하는 tomosynthesis geometry를 생성한다.
		 * sourceStart와 detectorStart는 첫 projection의 시작 위치이며,
		 * sourceLength와 detectorLength는 전체 이동 길이이다. 이동 길이에 음수를 주면
		 * 반대 방향 이동을 표현할 수 있다.
		 *
		 * includeLastPosition이 false이면 step은 length / numProjections로 계산된다.
		 * includeLastPosition이 true이면 마지막 projection이 이동 구간의 끝점에 놓이도록
		 * step은 length / (numProjections - 1)로 계산된다.
		 *
		 * @param numProjections 생성할 projection 개수. 1 이상이어야 하며, includeLastPosition이 true이면 2 이상이어야 한다.
		 * @param SOD Source to Object Distance.
		 * @param SDD Source to Detector Distance.
		 * @param projectionOffsetX detector X offset 기준값.
		 * @param projectionOffsetY detector Y offset 기준값.
		 * @param sourceStart 첫 projection의 source X offset.
		 * @param sourceLength source의 전체 X 이동 길이.
		 * @param detectorStart 첫 projection의 detector X offset. projectionOffsetX에 더해진다.
		 * @param detectorLength detector의 전체 X 이동 길이.
		 * @param inplaneRotation projection in-plane rotation angle. 단위는 degree이다.
		 * @param outOfPlaneRotation projection out-of-plane rotation angle. 단위는 degree이다.
		 * @param includeLastPosition true이면 마지막 projection을 이동 구간의 끝점에 포함한다.
		 * @param trajectoryInplaneRotation 이동 trajectory의 in-plane rotation angle. 단위는 degree이다.
		 * @param gantryMovement true이면 detector Y 이동을 source 기준 상대 이동으로 적용한다.
		 * @return 생성된 3D geometry.
		 */
	 	RIGELRAD_API rg::rad::ThreeDGeometryPtr createLinearTomosynthesisGeometry(
			size_t numProjections,
			double SOD,
			double SDD,
			double projectionOffsetX,
			double projectionOffsetY,
			double sourceStart,
			double sourceLength,
			double detectorStart,
			double detectorLength,
			double inplaneRotation = 0.0,
			double outOfPlaneRotation = 0.0,
			bool includeLastPosition = false,
			double trajectoryInplaneRotation = 0.0,
			bool gantryMovement = false);


		/**
		 * @ingroup RadFunction
		 * @brief Linear Tomosynthesis geometry에서 이동 파라미터를 복원한다.
		 *
		 * 생성된 geometry의 projection별 SourceOffsetX, ProjectionOffsetX,
		 * ProjectionOffsetY 변화를 이용해 linear movement 파라미터를 역산한다.
		 *
		 * projectionOffsetX와 detectorStart는 분리해서 복원하지 않는다.
		 * 첫 projection의 ProjectionOffsetX가 detectorStart로 복원된다.
		 *
		 * @param geometry 복원 대상 geometry. nullptr이 아니고 projection이 2개 이상이어야 한다.
		 * @param sourceStart 복원된 source 시작 위치.
		 * @param sourceLength 복원된 source 이동 길이.
		 * @param detectorStart 복원된 detector 시작 위치.
		 * @param detectorLength 복원된 detector 이동 길이.
		 * @param trajectoryInplaneRotation 복원된 trajectory in-plane rotation angle. 단위는 degree이다.
		 * @param includeLastPosition 생성 시 마지막 위치를 포함했는지 여부.
		 * @return 복원에 성공하면 true, 입력 geometry가 유효하지 않으면 false.
		 */
		RIGELRAD_API bool restoreLinearTomosynthesisMovement(
			const rg::rad::ThreeDGeometry* geometry,
			double& sourceStart,
			double& sourceLength,
			double& detectorStart,
			double& detectorLength,
			double& trajectoryInplaneRotation,
			bool includeLastPosition);


		/**
		 * @ingroup RadFunction
		 * @brief Circular Tomosynthesis geometry를 생성한다.
		 *
		 * Source와 detector가 원형 trajectory를 따라 이동하는 tomosynthesis geometry를 생성한다.
		 * startAngle은 첫 projection의 실제 시작 각도이며, scanAngle은 전체 scan 각도이다.
		 * scanAngle에 음수를 주면 역방향 scan을 표현할 수 있다.
		 *
		 * @param numProjections 생성할 projection 개수. 1 이상이어야 하며, includeLastPosition이 true이면 2 이상이어야 한다.
		 * @param SOD Source to Object Distance.
		 * @param SDD Source to Detector Distance.
		 * @param projectionOffsetX detector X offset 기준값.
		 * @param projectionOffsetY detector Y offset 기준값.
		 * @param startAngle 첫 projection의 circular trajectory angle. 단위는 degree이다.
		 * @param scanAngle 전체 scan angle. 단위는 degree이다.
		 * @param theta source와 detector의 원형 이동 반경을 결정하는 tilt angle. 단위는 degree이다.
		 * @param inplaneRotation projection in-plane rotation angle. 단위는 degree이다.
		 * @param outOfPlaneRotation projection out-of-plane rotation angle. 단위는 degree이다.
		 * @param includeLastPosition true이면 마지막 projection을 scan 끝 각도에 포함한다.
		 * @return 생성된 3D geometry.
		 */
		RIGELRAD_API rg::rad::ThreeDGeometryPtr createCircularTomosynthesisGeometry(
			size_t numProjections,
			double SOD,
			double SDD,
			double projectionOffsetX,
			double projectionOffsetY,
			double startAngle,
			double scanAngle,
			double theta,
			double inplaneRotation = 0.0,
			double outOfPlaneRotation = 0.0,
			bool includeLastPosition = false);


		/**
		 * @ingroup RadFunction
		 * @brief Full Isocentric Tomosynthesis geometry를 생성한다.
		 *
		 * CBCT와 같은 full isocentric geometry에서 회전 각도만 제한한 tomosynthesis geometry를 생성한다.
		 * startAngle은 첫 projection의 실제 gantry angle이며, scanAngle은 전체 gantry scan angle이다.
		 * scanAngle에 음수를 주면 역방향 scan을 표현할 수 있다.
		 *
		 * 기존 FullIsoCentricTomosynthesisGeometryParameter의 StartAngleOffset은 scan 중심 offset이다.
		 * 기존 API와 동일한 각도열을 만들려면 normal scan은
		 * startAngle = StartAngleOffset - ScanAngle / 2, scanAngle = ScanAngle로 변환한다.
		 * inverse scan은 startAngle = StartAngleOffset + ScanAngle / 2, scanAngle = -ScanAngle로 변환한다.
		 *
		 * @param numProjections 생성할 projection 개수. 1 이상이어야 하며, includeLastPosition이 true이면 2 이상이어야 한다.
		 * @param SOD Source to Object Distance.
		 * @param SDD Source to Detector Distance.
		 * @param projectionOffsetX detector X offset.
		 * @param projectionOffsetY detector Y offset.
		 * @param startAngle 첫 projection의 gantry angle. 단위는 degree이다.
		 * @param scanAngle 전체 scan angle. 단위는 degree이다.
		 * @param inplaneRotation projection in-plane rotation angle. 단위는 degree이다.
		 * @param outOfPlaneRotation projection out-of-plane rotation angle. 단위는 degree이다.
		 * @param includeLastPosition true이면 마지막 projection을 scan 끝 각도에 포함한다.
		 * @return 생성된 3D geometry.
		 */
		RIGELRAD_API rg::rad::ThreeDGeometryPtr createFullIsoCentricTomosynthesisGeometry(
			size_t numProjections,
			double SOD,
			double SDD,
			double projectionOffsetX,
			double projectionOffsetY,
			double startAngle,
			double scanAngle,
			double inplaneRotation = 0.0,
			double outOfPlaneRotation = 0.0,
			bool includeLastPosition = false);


		/**
		 * @ingroup RadFunction
		 * @brief Partial Isocentric Tomosynthesis geometry를 생성한다.
		 *
		 * Source가 isocenter를 기준으로 부분 회전하는 tomosynthesis geometry를 생성한다.
		 * scan은 내부적으로 -scanAngle / 2에서 시작한다. scanAngle에 음수를 주면
		 * 역방향 scan을 표현할 수 있다.
		 *
		 * fixedDetector가 true이면 detector offset은 projectionOffsetX/Y에 고정된다.
		 * fixedDetector가 false이면 source 회전에 맞춰 detector X offset도 이동한다.
		 *
		 * @param numProjections 생성할 projection 개수. 1 이상이어야 하며, includeLastPosition이 true이면 2 이상이어야 한다.
		 * @param SOD Source to Object Distance.
		 * @param SDD Source to Detector Distance.
		 * @param projectionOffsetX detector X offset 기준값.
		 * @param projectionOffsetY detector Y offset 기준값.
		 * @param scanAngle 전체 scan angle. 단위는 degree이다.
		 * @param fixedDetector true이면 detector를 고정하고, false이면 detector를 source 회전에 맞춰 이동한다.
		 * @param inplaneRotation projection in-plane rotation angle. 단위는 degree이다.
		 * @param outOfPlaneRotation projection out-of-plane rotation angle. 단위는 degree이다.
		 * @param includeLastPosition true이면 마지막 projection을 scan 끝 각도에 포함한다.
		 * @return 생성된 3D geometry.
		 */
		RIGELRAD_API rg::rad::ThreeDGeometryPtr createPartialIsoCentricTomosynthesisGeometry(
			size_t numProjections,
			double SOD,
			double SDD,
			double projectionOffsetX,
			double projectionOffsetY,
			double scanAngle,
			bool fixedDetector,
			double inplaneRotation,
			double outOfPlaneRotation,
			bool includeLastPosition = false);





		RIGELRAD_API RgPoint3f getSourcePositionFromProjectionMatrix(const RgMatrix3x4f& pmat);





		struct ConebeamGeometryScanParameter
		{
			ConebeamGeometryScanParameter() {
				GeometryType = rg::rad::GeometryTypeConstants::ISOCoord;
				SOD = 0.0f;
				SDD = 0.0f;
				NumOfProj = 0;
				StartAngle = 0.0f;
				ScanAngle = 0.0f;
				InplaneRotation = 0.0f;
				OutOfPlaneRotation = 0.0f;
				InverseRotationDir = false;
			}
			ConebeamGeometryScanParameter(rg::rad::GeometryTypeConstants _GeometryType,
				float _SOD,
				float _SDD,
				int _NumOfProj,
				float _StartAngle,
				float _ScanAngle,
				bool _InverseRotationDir,
				float _ProjOffsetX,
				float _InplaneRotation = 0.0f,
				float _OutOfPlaneRotation = 0.0f,
				float _ProjOffsetY = 0.0f,
				float _SourceOffsetX = 0.0f,
				float _SourceOffsetY = 0.0f
			)
				: GeometryType(_GeometryType)
				, SOD(_SOD)
				, SDD(_SDD)
				, NumOfProj(_NumOfProj)
				, StartAngle(_StartAngle)
				, ScanAngle(_ScanAngle)
				, ProjOffset(rgVec2f(_ProjOffsetX, _ProjOffsetY))
				, SourceOffset(rgVec2f(_SourceOffsetX, _SourceOffsetY))
				, InplaneRotation(_InplaneRotation)
				, OutOfPlaneRotation(_OutOfPlaneRotation)
				, InverseRotationDir(_InverseRotationDir)
			{}
			rg::rad::GeometryTypeConstants GeometryType;
			float SOD;
			float SDD;
			int NumOfProj;
			float StartAngle;
			float ScanAngle;
			RgVec2f ProjOffset;
			RgVec2f SourceOffset;
			float InplaneRotation;
			float OutOfPlaneRotation;
			bool InverseRotationDir;
		};
		RIGELRAD_API ThreeDGeometryPtr createConebeamGeometry(const ConebeamGeometryScanParameter& param);


		/**
		 * @ingroup RadFunction
		 * @brief Helical CT geometry를 생성한다.
		 *
		 * nominal 나선(등각도·등피치) 파라미터로부터 뷰별 ISO geometry를 자동 구축한
		 * HelicalGeometry를 생성한다 (ConebeamGeometryISO 파생).
		 * 좌표 규약은 helical CT 설계 문서 부록 A-1/A-4를 따른다.
		 *
		 * @param config helical 스캔 구성 (설계 문서 §3.1).
		 * @return 생성된 helical geometry.
		 */
		RIGELRAD_API HelicalGeometryPtr createHelicalGeometry(const HelicalScanConfig& config);
	}
}
