#pragma once


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineGeoCalibrationParameter);

		/**
		 * @ingroup RadClass
		 * @brief Static Offline Geometry Calibration을 위한 Trajectory Detector 클래스입니다.
		 *
		 * 본 클래스는 정적 오프라인 기하 보정을 수행하기 위해 동일한 타원 궤적을 포함하는 Blob을 분류하는 역할을 합니다.
		 * Blob이 검출된 경우, 순서가 보장되지 않을 수도 있고 잡음이 포함될 수 있으므로 사전 처리가 필요합니다.
		 *
		 * 이 과정에서 타원 궤적을 가지지 않는 모든 Blob이 제거되며, 타원의 궤적을 형성하는 Blob을 분류합니다.
		 * 이후, StaticOfflineGeoCalibrationParameter 객체를 생성하고 반환하여 보정에 사용할 수 있도록 합니다.
		 * 특정 투영에서 Blob이 정상적으로 검출된 하나의 투영 이미지를 선택하여 사용해야 합니다.
		 */
		class RIGELRAD_API StaticOfflineGeoCalTrajectoryDetector
		{
		public:
			/**
			 * @brief 기본 생성자
			 */
			StaticOfflineGeoCalTrajectoryDetector();

			/**
			 * @brief 소멸자
			 */
			~StaticOfflineGeoCalTrajectoryDetector();

		public:

			/**
			 * @brief Trajectory Detector 객체를 초기화합니다.
			 * @param numProj 투영 이미지의 개수
			 * @param policy 검출되지 않은 Blob에 대한 처리 방식. Exclude의 경우 누락된 위치를 추론하지 않음
			 */
			void init(int numProj, MissingTrajectoryPolicy policy = MissingTrajectoryPolicy::Estimation);

			/**
			 * @brief 객체를 초기 상태로 되돌립니다.
			 */
			void clear();

			/**
			 * @brief 투영 이미지의 개수를 반환합니다.
			 * @return 총 투영 이미지 개수
			 */
			uint numOfProjection() const;


			uint numOfBlobs(uint projIdx) const;

			/**
			 * @brief 특정 투영 이미지에 대해 검출된 Blob 좌표를 추가합니다.
			 *
			 * 이 좌표들은 픽셀 좌표계 기준이며, run 함수 실행 시 물리 좌표계로 변환됩니다.
			 * @param projIdx 투영 이미지의 인덱스 (0부터 시작)
			 * @param pts 추가할 Blob의 픽셀 좌표
			 */
			void addPoint(int projIdx, const RgPoint2f pts);

			/**
			 * @brief 특정 투영 이미지에 대해 검출된 Blob 좌표 리스트를 추가합니다.
			 *
			 * @param projIdx 투영 이미지의 인덱스 (0부터 시작)
			 * @param pts 추가할 Blob 좌표 리스트
			 */
			void addPointList(int projIdx, const std::vector<RgPoint2f>& pts);


			RgPoint2f getPoint(int projIdx, int ballID) const;

			std::vector<RgPoint2f> getPointList(int projIdx) const;

			void setEstimateMissingBallPositions(bool val);

			bool getEstimateMissingBallPositions() const;

			void setScanAngle(float val);

			float getScanAngle() const;

			void setProjectionInfo(ImageInfo<2>::Pointer projInfo);

			ImageInfo<2>::Pointer getProjectionInfo() const;


			/**
			 * @brief 특정 Blob을 선택적으로 사용하여 Trajectory Detection을 실행합니다.
			 *
			 * 일부 팬텀의 금속 구슬을 제외하고 특정 Blob만을 선택적으로 사용할 수 있도록 합니다.
			 * @param projIdx 투영 이미지의 인덱스 (0부터 시작)
			 * @param NumOfBalls ProjIdx에 해당하는 투영 영상에서 검출된 Blob 중에서 NumOfBalls 개수만큼만 
			 *  Calibration 에 사용된다. 이미지 중앙에서 가까운 Ball 개수만큼 사용한다.
			 * @return 생성된 StaticOfflineGeoCalibrationParameter 객체
			 */
			StaticOfflineGeoCalibrationParameterPtr run(int projIdx, int NumOfBalls);


			/**
			 * @brief 객체를 직렬화하여 저장합니다.
			 * @param archive 저장할 아카이브 객체
			 */
			template <typename Archive>
			inline void serialize(Archive& archive) { 
				archive(rgMakeNvp2("EstimateBallPosition", m_estimateMissingBallPositions));
				archive(rgMakeNvp2("ProjectionInfo", m_projInfo));
				archive(rgMakeNvp2("BlobPositions", m_blobPositions)); 
				
			}

			/**
			 * @brief 특정 파일로 Blob 좌표 정보를 저장합니다. (내부 사용)
			 * @param filename 저장할 파일 이름
			 */
			void save(const String& filename);

		private:
			void detectTrajectory(int pid, int prev_idx, float failure_searching_angle);
			void sortTrajectories();
			void removeAbnormalPoints();
			void findMissingBalls(std::vector<std::vector<bool>>& EstimatedBalls);
			RgPoint2f getBlobPosition(uint pid, uint bid, const std::vector<bool>& proj_estimations);

			/**
			 * @brief 특정 Blob을 선택적으로 사용하여 Trajectory Detection을 실행합니다.
			 *
			 * 일부 팬텀의 금속 구슬을 제외하고 특정 Blob만을 선택적으로 사용할 수 있도록 합니다.
			 * @param projIdx 투영 이미지의 인덱스 (0부터 시작)
			 * @param ball_indices 사용할 Blob의 인덱스 리스트
			 * @return 생성된 StaticOfflineGeoCalibrationParameter 객체
			 */
			StaticOfflineGeoCalibrationParameterPtr run(int projIdx, const std::vector<int>& ball_indices);


		public:
			ImageInfo<2>::Pointer m_projInfo;
			std::vector<std::vector<RgPoint2f>> m_blobPositions;	///< 검출된 Blob 위치 리스트
			std::vector<std::vector<RgPoint2f>> ConfirmedBalls;		///< 확인된 Blob 리스트
			bool m_estimateMissingBallPositions;
			rg::rad::MissingTrajectoryPolicy m_missing_policy = rg::rad::MissingTrajectoryPolicy::Estimation;
			float m_scanAngle;
		};

		using OfflineGeoCalTrajectoryDetector = StaticOfflineGeoCalTrajectoryDetector;	///< legacy compatability
	}
}
