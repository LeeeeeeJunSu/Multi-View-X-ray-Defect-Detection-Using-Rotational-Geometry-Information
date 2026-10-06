#pragma once
#include "RgCalibrationPhantomBallDetector.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineSegmentationParameter);
		class RIGELRADEX_API StaticOfflineSegmentationParameter : public rg::Object
		{
		public:
			using Self = StaticOfflineSegmentationParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(StaticOfflineSegmentationParameter);
			rgNewMacro(Self);

		public:
			StaticOfflineSegmentationParameter();
			StaticOfflineSegmentationParameter(const Self& rhs);
			virtual ~StaticOfflineSegmentationParameter();
			
			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			__declspec(property(get = getBackgroundSubtractionRadius, put = setBackgroundSubtractionRadius)) int backgroundSubtractionRadius;
			int getBackgroundSubtractionRadius() const;
			void setBackgroundSubtractionRadius(int radius);

			__declspec(property(get = getBallCount, put = setBallCount)) int ballCount;
			int getBallCount() const;
			void setBallCount(int count);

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

			__declspec(property(get = getBallCenterOffset, put = setBallCenterOffset)) RgVec2f ballCenterOffset;
			RgVec2f getBallCenterOffset() const;
			void setBallCenterOffset(const RgVec2f& offset);

			__declspec(property(get = getGeometry, put = setGeometry)) rg::rad::ThreeDGeometryPtr geometry;
			rg::rad::ThreeDGeometryPtr getGeometry() const;
			void setGeometry(rg::rad::ThreeDGeometryPtr geometry);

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

rgRegisterSerializableClass(rg::rad::StaticOfflineSegmentationParameter, rg::Object, 0);
