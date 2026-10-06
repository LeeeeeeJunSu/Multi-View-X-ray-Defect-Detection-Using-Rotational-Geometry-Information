#pragma once
#include "RgCalibrationPhantomBallDetector.h"
#include "RgDualCircleOfflineDisplayParameter.h"
#include "RgDualCircleGeometryCalibrationDef.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DetectorAngleRefinementParam)
		rgPointerDeclaration(DualCircleOfflineParameter);

		class RIGELRADEX_API DualCircleOfflineParameter : public rg::Object
		{
		public:
			using Self = DualCircleOfflineParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleOfflineParameter);
			rgNewMacro(Self);

		public:
			DualCircleOfflineParameter();
			DualCircleOfflineParameter(const Self& rhs);
			virtual ~DualCircleOfflineParameter();

			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			bool operator!=(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			// ---------------------------------------------
			//	Legacy Ball Detection Parameters
			// ---------------------------------------------
			__declspec(property(get = getBackgroundSubtractionRadius, put = setBackgroundSubtractionRadius)) int backgroundSubtractionRadius;
			int getBackgroundSubtractionRadius() const;
			void setBackgroundSubtractionRadius(int radius);

			__declspec(property(get = getBallThreshold, put = setBallThreshold)) float ballThreshold;
			float getBallThreshold() const;
			void setBallThreshold(float threshold);

			__declspec(property(get = getMinRadius, put = setMinRadius)) int minRadius;
			int getMinRadius() const;
			void setMinRadius(int radius);

			__declspec(property(get = getMaxRadius, put = setMaxRadius)) int maxRadius;
			int getMaxRadius() const;
			void setMaxRadius(int radius);

			__declspec(property(get = getBallDetectionAlgorithm, put = setBallDetectionAlgorithm)) rg::rad::BallDetectionAlgorithmType ballDetectionAlgorithm;
			rg::rad::BallDetectionAlgorithmType getBallDetectionAlgorithm() const;
			void setBallDetectionAlgorithm(rg::rad::BallDetectionAlgorithmType val);

			__declspec(property(get = getCircleRefinement, put = setCircleRefinement)) bool circleRefinement;
			bool getCircleRefinement() const;
			void setCircleRefinement(bool val);

			__declspec(property(get = getEllipseRefinement, put = setEllipseRefinement)) bool ellipseRefinement;
			bool getEllipseRefinement() const;
			void setEllipseRefinement(bool val);

			__declspec(property(get = getAvoidVicinityDetection, put = setAvoidVicinityDetection)) float avoidVicinityDetection;
			float getAvoidVicinityDetection() const;
			void setAvoidVicinityDetection(float ratio);

			// ---------------------------------------------
			//	Dual-Circle Feature Detection Parameters
			// ---------------------------------------------
			__declspec(property(get = getBallAutoDetection, put = setBallAutoDetection)) bool ballAutoDetection;
			bool getBallAutoDetection() const;
			void setBallAutoDetection(bool val);

			__declspec(property(get = getFeatureRadius, put = setFeatureRadius)) float featureRadius;
			float getFeatureRadius() const;
			void setFeatureRadius(float val);

			__declspec(property(get = getBallDetectionRefinementMethod, put = setBallDetectionRefinementMethod)) rg::rad::BallDetectionRefinementMethod ballDetectionRefinementMethod;
			rg::rad::BallDetectionRefinementMethod getBallDetectionRefinementMethod() const;
			void setBallDetectionRefinementMethod(rg::rad::BallDetectionRefinementMethod method);

			// ---------------------------------------------
			//	Ball Position Refinement Parameters
			// ---------------------------------------------
			__declspec(property(get = getBallTrajectoryPreprocessMethod, put = setBallTrajectoryPreprocessMethod)) rg::rad::BallTrajectoryPreprocessMethod ballTrajectoryPreprocessMethod;
			rg::rad::BallTrajectoryPreprocessMethod getBallTrajectoryPreprocessMethod() const;
			void setBallTrajectoryPreprocessMethod(rg::rad::BallTrajectoryPreprocessMethod val);

			__declspec(property(get = getBallCenterOffset, put = setBallCenterOffset)) RgVec2f ballCenterOffset;
			RgVec2f getBallCenterOffset() const;
			void setBallCenterOffset(const RgVec2f& offset);

			// ---------------------------------------------
			//	Scanning Geometric Parameters
			// ---------------------------------------------
			__declspec(property(get = getStartAngle, put = setStartAngle)) float startAngle;
			float getStartAngle() const;
			void setStartAngle(float angle);

			__declspec(property(get = getShortScan, put = setShortScan)) bool shortScan;
			bool getShortScan() const;
			void setShortScan(bool val);

			// ---------------------------------------------
			//	Phantom Information Parameters
			// ---------------------------------------------
			__declspec(property(get = getPhantomBallCount, put = setPhantomBallCount)) uint phantomBallCount;
			uint getPhantomBallCount() const;
			void setPhantomBallCount(uint count);

			__declspec(property(get = getPhantomBallRadius, put = setPhantomBallRadius)) float phantomBallRadius;
			float getPhantomBallRadius() const;
			void setPhantomBallRadius(float radius);

			__declspec(property(get = getPhantomRadius, put = setPhantomRadius)) float phantomRadius;
			float getPhantomRadius() const;
			void setPhantomRadius(float radius);

			__declspec(property(get = getPhantomLength, put = setPhantomLength)) float phantomLength;
			float getPhantomLength() const;
			void setPhantomLength(float length);

			// ---------------------------------------------
			//	Calibration Algorithm Options
			// ---------------------------------------------
			__declspec(property(get = getPhantomOffsetSearchRange, put = setPhantomOffsetSearchRange)) rg::float2 phantomOffsetSearchRange;
			rg::float2 getPhantomOffsetSearchRange() const;
			void setPhantomOffsetSearchRange(const rg::float2& range);

			__declspec(property(get = getPhantomOffsetSearchStep, put = setPhantomOffsetSearchStep)) float phantomOffsetSearchStep;
			float getPhantomOffsetSearchStep() const;
			void setPhantomOffsetSearchStep(float step);

			__declspec(property(get = getPhantomTiltSearchRange, put = setPhantomTiltSearchRange)) rg::float2 phantomTiltSearchRange; // degree
			rg::float2 getPhantomTiltSearchRange() const;
			void setPhantomTiltSearchRange(const rg::float2& range);

			__declspec(property(get = getPhantomTiltSearchStep, put = setPhantomTiltSearchStep)) float phantomTiltSearchStep; // degree
			float getPhantomTiltSearchStep() const;
			void setPhantomTiltSearchStep(float step);

			__declspec(property(get = getMeasureIsocenterGeometry, put = setMeasureIsocenterGeometry)) bool measureIsocenterGeometry;
			bool getMeasureIsocenterGeometry() const;
			void setMeasureIsocenterGeometry(bool val);

			__declspec(property(get = getSmoothAlgorithmResults, put = setSmoothAlgorithmResults)) bool smoothAlgorithmResults;
			bool getSmoothAlgorithmResults() const;
			void setSmoothAlgorithmResults(bool val);

			__declspec(property(get = getThetaPhiApproximation, put = setThetaPhiApproximation)) bool thetaPhiApproximation;
			bool getThetaPhiApproximation() const;
			void setThetaPhiApproximation(bool val);

			__declspec(property(get = getSourceStationarityRefinement, put = setSourceStationarityRefinement)) bool sourceStationarityRefinement;
			bool getSourceStationarityRefinement() const;
			void setSourceStationarityRefinement(bool val);

			__declspec(property(get = getDetectorAngleRefinementParam)) rg::rad::DetectorAngleRefinementParam& detectorAngleRefinementParam;
			rg::rad::DetectorAngleRefinementParam& getDetectorAngleRefinementParam();
			const rg::rad::DetectorAngleRefinementParam& getDetectorAngleRefinementParam() const;

			// ---------------------------------------------
			//	Etc.
			// ---------------------------------------------
			__declspec(property(get = getDebugDirectory, put = setDebugDirectory)) rg::String debugDirectory;
			rg::String getDebugDirectory() const;
			void setDebugDirectory(const rg::String& path);

			__declspec(property(get = getDisplayParam, put = setDisplayParam)) const rg::rad::DualCircleOfflineDisplayParameter& displayParam;
			const rg::rad::DualCircleOfflineDisplayParameter& getDisplayParam() const;
			void setDisplayParam(const rg::rad::DualCircleOfflineDisplayParameter& dispParam);

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		class RIGELRADEX_API DetectorAngleRefinementParam : public rg::Object
		{
		public:
			using Self = DetectorAngleRefinementParam;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DetectorAngleRefinementParam);
			rgNewMacro(Self);

		public:
			DetectorAngleRefinementParam();
			DetectorAngleRefinementParam(const Self& rhs);
			virtual ~DetectorAngleRefinementParam();

			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			bool operator!=(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			__declspec(property(get = getEnabled, put = setEnabled)) bool enabled;
			bool getEnabled() const;
			void setEnabled(bool val);

			__declspec(property(get = getMethod, put = setMethod)) rg::rad::DetectorAngleRefinementMethod method;
			rg::rad::DetectorAngleRefinementMethod getMethod() const;
			void setMethod(rg::rad::DetectorAngleRefinementMethod method);

			__declspec(property(get = getCoarseSearchHalfRangeDeg, put = setCoarseSearchHalfRangeDeg)) double coarseSearchHalfRangeDeg;
			double getCoarseSearchHalfRangeDeg() const;
			void setCoarseSearchHalfRangeDeg(double halfRangeDeg);

			__declspec(property(get = getCoarseSearchStepDeg, put = setCoarseSearchStepDeg)) double coarseSearchStepDeg;
			double getCoarseSearchStepDeg() const;
			void setCoarseSearchStepDeg(double stepDeg);
			void setCoarseSearch(double half_range_deg, double step_deg);

			__declspec(property(get = getFineSearchHalfRangeDeg, put = setFineSearchHalfRangeDeg)) double fineSearchHalfRangeDeg;
			double getFineSearchHalfRangeDeg() const;
			void setFineSearchHalfRangeDeg(double halfRangeDeg);

			__declspec(property(get = getFineSearchStepDeg, put = setFineSearchStepDeg)) double fineSearchStepDeg;
			double getFineSearchStepDeg() const;
			void setFineSearchStepDeg(double stepDeg);
			void setFineSearch(double half_range_deg, double step_deg);

			__declspec(property(get = getCoordinateDescentIterations, put = setCoordinateDescentIterations)) int coordinateDescentIterations;
			int getCoordinateDescentIterations() const;
			void setCoordinateDescentIterations(int iterations);

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::rad::DetectorAngleRefinementParam, rg::Object, 0);
rgRegisterSerializableClass(rg::rad::DualCircleOfflineParameter, rg::Object, 2);
