#pragma once
#include "RgCalibrationPhantomBallDetector.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DynamicOfflineParameter);
		class RIGELRADEX_API DynamicOfflineParameter : public rg::Object
		{
		public:
			using Self = DynamicOfflineParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DynamicOfflineParameter);
			rgNewMacro(Self);

		public:
			DynamicOfflineParameter();
			DynamicOfflineParameter(const Self& rhs);
			virtual ~DynamicOfflineParameter();

			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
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

			__declspec(property(get = getFindSOD, put = setFindSOD)) bool findSOD;
			bool getFindSOD() const;
			void setFindSOD(bool val);

			__declspec(property(get = getFindSDD, put = setFindSDD)) bool findSDD;
			bool getFindSDD() const;
			void setFindSDD(bool val);

			__declspec(property(get = getFindOffsetX, put = setFindOffsetX)) bool findOffsetX;
			bool getFindOffsetX() const;
			void setFindOffsetX(bool val);

			__declspec(property(get = getFindOffsetY, put = setFindOffsetY)) bool findOffsetY;
			bool getFindOffsetY() const;
			void setFindOffsetY(bool val);

			__declspec(property(get = getFindSrcOffsetX, put = setFindSrcOffsetX)) bool findSrcOffsetX;
			bool getFindSrcOffsetX() const;
			void setFindSrcOffsetX(bool val);

			__declspec(property(get = getFindSrcOffsetY, put = setFindSrcOffsetY)) bool findSrcOffsetY;
			bool getFindSrcOffsetY() const;
			void setFindSrcOffsetY(bool val);

			__declspec(property(get = getFindGantryAngle, put = setFindGantryAngle)) bool findGantryAngle;
			bool getFindGantryAngle() const;
			void setFindGantryAngle(bool val);

			__declspec(property(get = getFindInplaneRotation, put = setFindInplaneRotation)) bool findInplaneRotation;
			bool getFindInplaneRotation() const;
			void setFindInplaneRotation(bool val);

			__declspec(property(get = getFindOutofPlaneRotation, put = setFindOutofPlaneRotation)) bool findOutofPlaneRotation;
			bool getFindOutofPlaneRotation() const;
			void setFindOutofPlaneRotation(bool val);

			__declspec(property(get = getIteration, put = setIteration)) int iteration;
			int getIteration() const;
			void setIteration(int val);

			__declspec(property(get = getSmoothResult, put = setSmoothResult)) int smoothResult;
			int getSmoothResult() const;
			void setSmoothResult(int val);

			__declspec(property(get = getShortScan, put = setShortScan)) bool shortScan;
			bool getShortScan() const;
			void setShortScan(bool val);

			__declspec(property(get = getLocalScan, put = setLocalScan)) bool localScan;
			bool getLocalScan() const;
			void setLocalScan(bool val);

			__declspec(property(get = getOffsetScan, put = setOffsetScan)) bool offsetScan;
			bool getOffsetScan() const;
			void setOffsetScan(bool val);

			__declspec(property(get = getGeometry, put = setGeometry)) rg::rad::ThreeDGeometryPtr geometry;
			rg::rad::ThreeDGeometryPtr getGeometry() const;
			void setGeometry(rg::rad::ThreeDGeometryPtr geometry);

			__declspec(property(get = getCorrGeometry, put = setCorrGeometry)) rg::rad::ThreeDGeometryPtr corr_geometry;
			rg::rad::ThreeDGeometryPtr getCorrGeometry() const;
			void setCorrGeometry(rg::rad::ThreeDGeometryPtr geometry);

			__declspec(property(get = getBallRejectionAlgorithm, put = setBallRejectionAlgorithm)) rg::rad::BallRejectionAlgorithmType ballRejectionAlgorithm;
			rg::rad::BallRejectionAlgorithmType getBallRejectionAlgorithm() const;
			void setBallRejectionAlgorithm(rg::rad::BallRejectionAlgorithmType val);

			__declspec(property(get = getBallDetectionAlgorithm, put = setBallDetectionAlgorithm)) rg::rad::BallDetectionAlgorithmType ballDetectionAlgorithm;
			rg::rad::BallDetectionAlgorithmType getBallDetectionAlgorithm() const;
			void setBallDetectionAlgorithm(rg::rad::BallDetectionAlgorithmType val);

			__declspec(property(get = getCircleRefinement, put = setCircleRefinement)) bool circleRefinement;
			bool getCircleRefinement() const;
			void setCircleRefinement(bool val);

			__declspec(property(get = getEllipseRefinement, put = setEllipseRefinement)) bool ellipseRefinement;
			bool getEllipseRefinement() const;
			void setEllipseRefinement(bool val);

			__declspec(property(get = getBallCenterOffset, put = setBallCenterOffset)) RgVec2f ballCenterOffset;
			RgVec2f getBallCenterOffset() const;
			void setBallCenterOffset(const RgVec2f& offset);

			__declspec(property(get = getBallArrangement, put = setBallArrangement)) rg::rad::BallBearingArrangementType ballArrangement;
			rg::rad::BallBearingArrangementType getBallArrangement() const;
			void setBallArrangement(rg::rad::BallBearingArrangementType val);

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

rgRegisterSerializableClass(rg::rad::DynamicOfflineParameter, rg::Object, 0);
