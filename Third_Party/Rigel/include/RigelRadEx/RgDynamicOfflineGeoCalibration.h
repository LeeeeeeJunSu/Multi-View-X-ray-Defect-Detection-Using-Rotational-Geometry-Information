#pragma once
#include "RigelRad/RgOfflineGeoCalibrationPhantom.h"
#include "RigelRad/RgThreeDGeometry.h"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DynamicOfflineGeoCalibrationResult);
		rgPointerDeclaration(DynamicOfflineGeoCalibration);

		/**
		 * @ingroup RadClass
		 * @class DynamicOfflineGeoCalibrationResult
		 * @brief Dynamic Geometry Calibration의 결과를 저장하는 클래스입니다.
		 *
		 * 이 클래스는 CT에서 각 투영 영상에 대해 개별적으로 구해진 Geometry 결과를 나타냅니다.
		 * Dynamic Geometry Calibration은 Static Geometry Offline Calibration과 달리,
		 * 전체 Geometry에 대해 공통된 파라미터를 구하는 대신, 각 투영 이미지마다 별도의
		 * Geometry를 구하는 과정을 거칩니다. 이 과정은 여러 반복을 통해 최적의 Geometry를
		 * 찾는 방식으로 수행됩니다.
		 *
		 * 주요 역할:
		 * - 각 투영 영상에 대한 Geometry Parameter 저장
		 * - 각 반복에서 계산된 비용 히스토리(Global Cost) 저장
		 * - 마지막 반복에서 각 투영 영상의 비용 저장
		 * - 최적화된 Geometry 객체 생성
		 */
		class RIGELRADEX_API DynamicOfflineGeoCalibrationResult : public Object
		{
		public:
			using Self = DynamicOfflineGeoCalibrationResult; ///< 클래스 타입 정의
			using Pointer = std::shared_ptr<Self>; ///< 클래스 포인터 정의
			using ConstPointer = std::shared_ptr<const Self>; ///< 상수 클래스 포인터 정의

			rgClassNameMacro(DynamicOfflineGeoCalibrationResult);
			friend class DynamicOfflineGeoCalibration;
			friend class DualCircleGeometryCalibration;

		public:
			/**
			 * @brief 소멸자
			 */
			virtual ~DynamicOfflineGeoCalibrationResult();

		public:
			/**
			 * @brief 투영 영상의 총 개수를 반환합니다.
			 *
			 * Dynamic Geometry Calibration에서 사용된 투영 영상의 개수를 반환합니다.
			 *
			 * @return 투영 영상의 총 개수
			 */
			uint numOfProjections() const;

			/**
			 * @brief Calibration에 소요된 시간을 반환합니다.
			 *
			 * Geometry Calibration 전체 과정에 소요된 시간을 밀리초 단위로 반환합니다.
			 *
			 * @return Calibration 소요 시간 (ms)
			 */
			const float elapsedMilliseconds() const;

			/**
			 * @brief 특정 투영 영상의 Geometry Parameter를 반환합니다.
			 *
			 * 지정된 투영 영상에 대한 Geometry Parameter를 반환합니다.
			 *
			 * @param projIdx 투영 영상의 인덱스
			 * @return 지정된 투영 영상의 Geometry Parameter
			 */
			GeometryParameter getGeometryParameter(uint projIdx) const;

			/**
			 * @brief Ray Casting Factor별 최적화 여부를 반환합니다.
			 *
			 * 특정 Ray Casting Factor에 대해 최적화를 수행하는지 여부를 반환합니다.
			 *
			 * @param val Ray Casting Factor 타입
			 * @return 최적화 여부 (True: 최적화 수행, False: 수행하지 않음)
			 */
			bool getOptimizationFlag(RayCastParameterType val) const;

			/**
			 * @brief Calibration 중단 조건에 대한 설명을 반환합니다.
			 *
			 * Calibration 과정에서 중단된 조건에 대한 설명을 반환합니다.
			 *
			 * @return 중단 조건 설명 문자열
			 */
			const String& getStopConditionDescription() const;

			/**
			 * @brief 반복 과정에서 계산된 비용 히스토리를 반환합니다.
			 *
			 * Calibration 과정에서 각 반복에 대해 계산된 전체 비용(Global Cost)을 저장한
			 * 벡터를 반환합니다. 벡터의 크기는 반복 횟수와 같습니다.
			 *
			 * @return 반복 비용 히스토리 벡터
			 */
			const std::vector<float>& getCostHistory() const;

			/**
			 * @brief 마지막 반복에서 각 투영 영상의 비용을 반환합니다.
			 *
			 * 마지막 반복에서 각 투영 영상별로 측정된 비용을 반환합니다. 벡터의 크기는
			 * 투영 영상의 개수와 동일합니다.
			 *
			 * @return 각 투영 영상별 비용 벡터
			 */
			const std::vector<float>& getCostsPerProjection() const;

			/**
			 * @brief 최적화된 Geometry 객체를 생성합니다.
			 *
			 * 지정된 Smoothing Intensity를 적용하여 최적의 Geometry 객체를 생성합니다.
			 *
			 * @param smoothingIntensity Smoothing 강도
			 * @return 생성된 3D Geometry 객체 포인터
			 */
			ThreeDGeometryPtr createGeometry(uint smoothingIntensity) const;

			ThreeDGeometryPtr createGeometry() const;

			const std::vector<RgPoint3f>& getRefinedMarkerPosition() const;

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		public:
			bool equals(const Self* rhs) const;
			bool equals(ConstPointer rhs) const { return equals(rhs.get()); }

		protected:
			/**
			 * @brief 객체의 정보를 출력합니다.
			 *
			 * 객체의 내부 정보를 출력합니다. 디버깅 용도로 사용됩니다.
			 *
			 * @param os 출력 스트림
			 * @param indent 출력 들여쓰기 수준
			 */
			void printSelf(std::wostream& os, Indent indent) const override;

		protected:

			/**
			 * @brief 객체 생성자
			 *
			 * DynamicOfflineGeoCalibration 내부에서만 객체를 생성할 수 있습니다.
			 */
			rgNewMacro(Self);

			/**
			 * @brief 기본 생성자
			 */
			DynamicOfflineGeoCalibrationResult();

			struct impl;
			std::unique_ptr<impl> m_impl;
		};
		
		
	

		/**
		 * @ingroup RadClass
		 * @class DynamicOfflineGeoCalibration
		 * @brief Dynamic Offline Geometry Calibration을 수행하는 클래스입니다.
		 *
		 * 이 클래스는 CT에서 각 투영 이미지에 대해 개별적으로 Geometry를 추정하는
		 * Dynamic Geometry Calibration 과정을 수행합니다. 이 과정은 기계적 불안정성이나
		 * 기타 요인으로 인해 발생하는 흔들림 문제를 해결하기 위해 사용됩니다.
		 * Dynamic Offline Calibration은 반복 과정을 통해 최적의 Geometry를 찾는 데 사용되며,
		 * 정확한 구조가 사전에 알려진 팬텀(phantom)을 사용하여 수행됩니다.
		 *
		 * 주요 역할:
		 * - 각 투영 이미지에 대한 Geometry 추정
		 * - 팬텀의 3D 좌표를 투영 이미지의 좌표계로 변환
		 * - 반복적 과정을 통해 최적화된 결과 제공
		 * - Blob 위치 정보 관리 및 설정
		 *
		 * 사용 예시:
		 * 정확한 Geometry 설정이 필요한 경우, Dynamic Offline Calibration을 통해
		 * 각 투영 이미지별 Geometry를 추정하고 최적화합니다. 이 과정에서 팬텀의 구조와
		 * 위치 정보가 필요하며, 초기 Geometry를 가능한 실제 Geometry와 유사하게 설정해야 합니다.
		 */
		class RIGELRADEX_API DynamicOfflineGeoCalibration : public rg::Object
		{
		public:
			using Self = DynamicOfflineGeoCalibration; ///< 클래스 타입 정의
			using Pointer = std::shared_ptr<Self>; ///< 클래스 포인터 정의

			rgClassNameMacro(DynamicOfflineGeoCalibration);
			rgNewMacro(Self);

		public:
			/**
			 * @brief 소멸자
			 */
			virtual ~DynamicOfflineGeoCalibration();

		public:
			/**
			 * @brief 객체를 초기화합니다.
			 *
			 * 팬텀 객체와 초기 Geometry를 설정하여 Dynamic Offline Calibration을 시작할 준비를 합니다.
			 * 초기 Geometry는 내부 탐색의 시작값으로 사용되며, 가능한 실제 Geometry에 가까운 값을 설정해야 합니다.
			 *
			 * @param phantom 팬텀 객체 (위치 정보가 사전에 알려져야 함)
			 * @param initialGeometry 초기 Geometry 객체
			 * @param projInfo 투영 이미지 정보
			 */
			void init(OfflineGeoCalibrationPhantomPtr phantom, ThreeDGeometryPtr initialGeometry, ImageInfo<2>::Pointer projInfo);

			/**
			 * @brief 객체를 정리합니다.
			 *
			 * Calibration 작업이 끝난 후, 객체를 정리하고 메모리를 해제합니다.
			 */
			void cleanUp();

			/**
			 * @brief 객체가 초기화되었는지 확인합니다.
			 *
			 * 초기화 상태를 반환하여 Dynamic Offline Calibration이 준비되었는지 확인합니다.
			 *
			 * @return 초기화 여부 (True: 초기화 완료, False: 초기화되지 않음)
			 */
			bool initialized() const;

			/**
			 * @brief 주어진 객체와 현재 객체가 동일한지 비교합니다.
			 *
			 * @param val 비교할 객체
			 * @return 동일 여부 (True: 동일, False: 다름)
			 */
			bool equals(DynamicOfflineGeoCalibration* val) const;

			/**
			 * @brief 객체의 복사본을 생성합니다.
			 *
			 * @return 복사된 객체
			 */
			DynamicOfflineGeoCalibrationPtr copy() const;

		public:
			/**
			 * @brief 초기 Geometry를 반환합니다.
			 *
			 * Dynamic Calibration 과정에서 사용되는 초기 Geometry를 반환합니다.
			 *
			 * @return 초기 Geometry 객체
			 */
			const ThreeDGeometryPtr getInitialGeometry() const;

			/**
			 * @brief 팬텀 객체를 반환합니다.
			 *
			 * Calibration 과정에서 사용되는 팬텀 객체를 반환합니다.
			 *
			 * @return 팬텀 객체
			 */
			const OfflineGeoCalibrationPhantomPtr getPhantom() const;

			/**
			 * @brief 투영 이미지 정보를 반환합니다.
			 *
			 * Calibration 과정에서 사용되는 투영 이미지 정보를 반환합니다.
			 *
			 * @return 투영 이미지 정보 객체
			 */
			const ImageInfo<2>::Pointer getProjectionInfo() const;

			/**
			 * @brief Blob 위치를 설정합니다.
			 *
			 * 각 투영 이미지에서 Blob 위치를 픽셀 좌표로 설정합니다.
			 *
			 * @param projIdx 투영 이미지 인덱스
			 * @param ptsInPixelCoord 픽셀 좌표에 있는 Blob 위치
			 */
			void setBlobPositions(uint projIdx, const std::vector<RgPoint2f>& ptsInPixelCoord);

			/**
			 * @brief Blob 위치를 반환합니다.
			 *
			 * 지정된 투영 이미지에서 Blob 위치를 반환합니다.
			 *
			 * @param projIdx 투영 이미지 인덱스
			 * @return Blob 위치 벡터
			 */
			const std::vector<RgPoint2f>& getBlobPositions(uint projIdx);

			/**
			 * @brief Blob 위치 테이블을 반환합니다.
			 *
			 * 모든 투영 이미지의 Blob 위치 정보를 반환합니다.
			 *
			 * @return Blob 위치 테이블
			 */
			std::vector<std::vector<RgPoint2f>> getBlobPositionTable() const;

			/**
			 * @brief 객체가 유효한지 확인합니다.
			 *
			 * Calibration 작업이 유효한 상태인지 확인합니다.
			 *
			 * @return 유효 여부 (True: 유효, False: 유효하지 않음)
			 */
			bool valid() const;

		public:
			/**
			 * @brief Ray Casting Factor별 최적화 여부를 반환합니다.
			 *
			 * 특정 Ray Casting Factor에 대해 최적화를 수행하는지 여부를 반환합니다.
			 *
			 * @param val Ray Casting Factor 타입
			 * @return 최적화 여부 (True: 최적화 수행, False: 수행하지 않음)
			 */
			bool getOptimizationFlag(RayCastParameterType val) const;

			/**
			 * @brief Ray Casting Factor별 최적화 여부를 설정합니다.
			 *
			 * 기본적으로 모든 Ray Casting Factor에 대해 최적화를 수행합니다. 특정 파라미터에 대해서만
			 * 최적화를 수행하려는 경우 이 함수를 사용하여 설정할 수 있습니다.
			 *
			 * @param type Ray Casting Factor 타입
			 * @param val 최적화 여부 (True: 최적화 수행, False: 수행하지 않음)
			 */
			void setOptimizationFlag(RayCastParameterType type, bool val);

			/**
			 * @brief 반복 횟수를 설정합니다.
			 *
			 * Dynamic Offline Calibration에서 수행할 반복 횟수를 설정합니다.
			 *
			 * @param val 반복 횟수
			 */
			void setNumOfIteration(uint val);

			/**
			 * @brief 반복 횟수를 반환합니다.
			 *
			 * 현재 설정된 반복 횟수를 반환합니다.
			 *
			 * @return 반복 횟수
			 */
			uint getNumOfIteration() const;

		private:
			/**
			 * @brief 기본 생성자
			 *
			 * 외부에서 객체를 생성할 수 없으며, 내부 함수에서만 객체를 생성할 수 있습니다.
			 */
			DynamicOfflineGeoCalibration();

		public:
			/**
			 * @brief Calibration을 실행합니다.
			 *
			 * 주어진 파라미터를 사용하여 Calibration 작업을 수행하고 결과를 반환합니다.
			 *
			 * @param stopEvent 작업 중단 이벤트
			 * @return DynamicOfflineGeoCalibrationResultPtr 객체
			 */
			DynamicOfflineGeoCalibrationResultPtr execute(Win32Event& stopEvent);

		public:
			/**
			 * @brief 진행 상황을 알리기 위한 이벤트
			 *
			 * Calibration 진행 상황을 알리기 위해 호출되는 이벤트입니다.
			 */
			RgSignal<void(const rg::String&, const float&)> ProgressEvent;


		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::rad::DynamicOfflineGeoCalibrationResult, rg::Object, 0);
