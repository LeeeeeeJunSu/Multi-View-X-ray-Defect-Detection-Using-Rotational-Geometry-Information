#pragma once
#include "RigelRad/RgOfflineGeoCalibrationPhantom.h"
#include "RigelCore/RgSphere.hpp"





namespace rg
{
	namespace rad
	{
		class CalibrationPhantomBallDetector;
		//using GelCalBallShapeType = rg::Sphere<float, 2>;
		using GelCalBallShapeType = rg::RotatedBox;

		struct RIGELRADEX_API EllipseFitResidualStatistics
		{
			bool valid = false;
			size_t pointCount = 0;
			rg::RotatedBox ellipse;
			float minDistance = 0.0f;
			float maxDistance = 0.0f;
			float meanDistance = 0.0f;
			float medianDistance = 0.0f;
		};

		rgPointerDeclaration(CalibrationPhantomBallDetectorResult);
		/// @ingroup RadClass
		/// @brief CalibrationPhantomBallDetector의 결과를 저장하는 클래스.
		///
		/// X-ray 이미지에서 검출된 볼의 정보를 저장하고 관리하는 기능을 제공합니다.
		/// 검출된 볼의 개수와 각 볼의 정보를 조회할 수 있습니다.
		class RIGELRADEX_API CalibrationPhantomBallDetectorResult : public rg::Object {
		public:
			using Self = CalibrationPhantomBallDetectorResult;
			using Pointer = std::shared_ptr<Self>;

			/// @brief 새로운 객체를 생성하기 위한 매크로.
			rgNewMacro(Self);

		public:
			/// @brief 소멸자.
			virtual ~CalibrationPhantomBallDetectorResult() {};

			/// @brief 검출된 볼의 총 개수를 반환합니다.
			///
			/// @return 검출된 볼의 개수.
			size_t numOfBalls() const { return m_balls.size(); }

			RgPoint2f getBallPosition(int idx) const;

			std::vector<RgPoint2f> getBallPositions() const;

			RgSize2f getBallRadius(int idx) const;

			const std::vector<GelCalBallShapeType>& getBalls() const { return m_balls; }

			void setBalls(const std::vector<GelCalBallShapeType>& val) { m_balls = val; }

			const std::vector<EllipseFitResidualStatistics>& getEllipseFitStatistics() const { return m_ellipseFitStatistics; }
			const EllipseFitResidualStatistics& getEllipseFitStatistics(int idx) const { return m_ellipseFitStatistics.at(idx); }

			void setEllipseFitStatistics(const std::vector<EllipseFitResidualStatistics>& val) { m_ellipseFitStatistics = val; }
			bool hasEllipseFitStatistics() const { return m_ellipseFitStatistics.empty() == false; }

			std::vector<rg::RotatedBox> getFittedEllipses() const;
			const rg::RotatedBox& getFittedEllipse(int idx) const;

			bool getResultValid() const { return m_resultValid; }
			void setResultValid(bool val) { m_resultValid = val; }


		protected:
			CalibrationPhantomBallDetectorResult() {};

			friend class CalibrationPhantomBallDetector;

		protected:
			std::vector<GelCalBallShapeType> m_balls;
			std::vector<EllipseFitResidualStatistics> m_ellipseFitStatistics;
			bool m_resultValid = true; ///< 검출 결과의 유효성 여부를 나타내는 플래그. true이면 검출된 볼 정보가 유효함을 의미합니다.
		};


		/// @ingroup RadEnum
		/// @enum BackgroundSubtractAlgorithmType
		/// @brief 배경 제거 알고리즘의 유형을 정의합니다.
		enum class BackgroundSubtractAlgorithmType {
			RollingBallMethod, ///< 롤링 볼 방식으로 배경 제거.
			MorphologicalMethod ///< 형태학적 연산을 이용한 배경 제거.
		};

		/// @ingroup RadEnum
		/// @enum BallDetectionAlgorithmType
		/// @brief 볼 검출 알고리즘의 유형을 정의합니다.
		enum class BallDetectionAlgorithmType {
			CircleDetection,	///< 원 검출 기반의 볼 검출.
			BlobDetection		///< Blob 분석 기반의 볼 검출.
		};

		/// @ingroup RadEnum
		/// @enum BallRejectionAlgorithmType
		/// @brief 잘못된 위치에서 검출된 볼(Ball)을 제거하는 알고리즘의 유형을 정의합니다.
		///
		/// 볼 검출 과정에서 이상 위치에 있는 볼을 제거하기 위한 방식을 선택합니다.
		enum class BallRejectionAlgorithmType {
			None,					///< 볼 제거를 수행하지 않음.
			PhantomInformation,		///< 팬텀의 정보를 기반으로 이상 위치를 제거.
			DistanceBased,			///< 주변에 정상적으로 검출된 볼을 기준으로 이상 위치를 제거.
		};

		/// @ingroup RadEnum
		/// @enum BallBearingArrangement
		/// @brief 
		///
		/// 이 열거형은 CT Geometry Calibration Phantom에서 사용되는 볼 베어링의 배열 유형을 나타냅니다.
		enum class BallBearingArrangementType {
			LinearVertical, ///< 
			Helical,        ///< 외벽에 Helix 모양으로 나열된 경우
			DualCircle,     ///< 이중 원형 배열
			Other           ///< 그 외의 모든 배열 방식
		};



		/// @ingroup RadClass
		/// @class CalibrationPhantomBallDetectorParameter
		/// @brief CT 기하학 캘리브레이션 팬텀 이미지에서 볼 베어링 검출을 위한 매개변수 클래스.
		///
		/// Ball bearing이 장착된 CT 캘리브레이션 팬텀의 X-ray 이미지에서 볼을 검출하기 위한
		/// 설정값을 포함합니다. 잘못된 위치에서 검출된 볼을 제거하는 방식도 설정할 수 있습니다.
		class CalibrationPhantomBallDetectorParameter {
		public:
			/// @brief 기본 생성자.
			///
			/// 볼 검출 매개변수의 기본값을 초기화합니다. 여기에는 임계값, 반지름 제한,
			/// 그리고 알고리즘 선택 등이 포함됩니다.
			/// 
			/// 잘못된 위치의 볼 제거 방식(`BallRejectionAlgorithm`)은 팬텀 정보가
			/// 제공된 경우 팬텀 기반 제거(`PhantomInformation`)를 기본값으로 설정합니다.
			CalibrationPhantomBallDetectorParameter() 
			{
				BallThreshold = 0.0f;
				BallRadiusInPixel = 0;
				MinBallRadiusInPixel = 3;
				MaxBallRadiusInPixel = 15;
				DistanceThreshold = 0.0f;
				NumberOfBallsToDetect = 120;
				BallArrangement = BallBearingArrangementType::Other;
				BallRejectionAlgorithm = BallRejectionAlgorithmType::PhantomInformation;

				CenterAtMinimumIntensity = false;
				BallDetectionAlgorithm = BallDetectionAlgorithmType::CircleDetection;
				CircleRefinement = false;
				EllipseRefinement = false;
				AvoidVicinityDetectionRatio = 1.f;
			}

			int NumberOfBallsToDetect;			///< 이미지에서 검출할 볼의 개수.
			float BallThreshold;				///< 볼 검출을 위한 밝기 임계값.
			int BallRadiusInPixel;				///< 예상 볼 반지름(픽셀 단위)으로 배경 제거를 위하여 사용
			BallBearingArrangementType	BallArrangement;		///< 볼 배열의 종류 (LinearVertial, Helical or Ohter)
			int MinBallRadiusInPixel;			///< 허용되는 최소 볼 반지름(픽셀 단위).
			int MaxBallRadiusInPixel;			///< 허용되는 최대 볼 반지름(픽셀 단위).
			float DistanceThreshold;			///< 볼 제거를 위한 거리 임계값.
			rg::rad::ThreeDGeometryPtr geometry; //< 3D 기하학 객체에 대한 포인터.
			OfflineGeoCalibrationPhantomPtr phantom; ///< 캘리브레이션 팬텀 객체에 대한 포인터.
			BallRejectionAlgorithmType BallRejectionAlgorithm; ///< 잘못된 위치의 볼 제거 알고리즘 유형.
			bool CenterAtMinimumIntensity;
			BallDetectionAlgorithmType BallDetectionAlgorithm;
			bool CircleRefinement;				///< Circle Detection 알고리즘 원 검출 후 보정 수행 여부.
			bool EllipseRefinement;				///< Circle Detection 알고리즘 원 검출 후 타원 보정 수행 여부.
			RgVec2f BallCenterOffset;			///< 볼 중심의 예상 오프셋 (픽셀 단위). 검출된 볼의 위치를 보정하는 데 사용됩니다.
			float AvoidVicinityDetectionRatio;	///< 인접한 볼 검출 방지 거리 비율 (0.0~1.0)
		};

		/// @ingroup RadClass
		/// @class CalibrationPhantomBallDetector
		/// @brief CT 기하학 캘리브레이션 팬텀의 X-ray 이미지에서 볼 베어링 위치를 검출하는 클래스.
		///
		/// 이 클래스는 Ball bearing이 장착된 캘리브레이션 팬텀의 X-ray 이미지에서 볼의 위치를 검출하고
		/// 좌표를 저장하는 기능을 제공합니다.
		class RIGELRADEX_API CalibrationPhantomBallDetector {
		public:
			///// @brief 볼 검출 알고리즘을 실행합니다.
			/////
			///// 입력된 X-ray 이미지와 제공된 매개변수를 기반으로 볼을 검출하며,
			///// 필요 시 세그멘테이션 결과를 생성하여 활용합니다.
			/////
			///// @param rawImage 캘리브레이션 팬텀의 X-ray 입력 이미지.
			///// @param param 볼 검출을 위한 매개변수 (임계값, 반지름, 알고리즘 등 포함).
			///// @param segmentationResult [옵션] 볼 검출 과정에서 사용되는 이진 세그멘테이션 결과.
			/////                             전달되지 않을 경우, 내부에서 새로 생성하여 사용됩니다.
			///// @return 검출된 볼의 좌표와 메타데이터를 포함한 결과 객체에 대한 공유 포인터.
			static CalibrationPhantomBallDetectorResultPtr execute(
				RgImage2usPtr rawImage,
				ushort blackVal,
				ushort whiteVal,
				const CalibrationPhantomBallDetectorParameter& param,
				RgImage2bPtr segmentationResult
			);

			static std::vector<CalibrationPhantomBallDetectorResultPtr> execute(
				RgImage3usPtr rawImage,
				ushort blackVal,
				ushort whiteVal,
				const CalibrationPhantomBallDetectorParameter& param,
				RgSignal<void(const float&)>& progress,
				rg::Win32Event& stopEvent);
		};
	}
}

