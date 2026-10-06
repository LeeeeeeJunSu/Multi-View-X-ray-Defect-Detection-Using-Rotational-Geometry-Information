#pragma once
#include "RgCalibrationPhantomBallDetector.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineGeometryParameter);
		class RIGELRADEX_API StaticOfflineGeometryParameter : public rg::Object
		{
		public:
			using Self = StaticOfflineGeometryParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(StaticOfflineGeometryParameter);
			rgNewMacro(Self);

		public:
			StaticOfflineGeometryParameter();
			StaticOfflineGeometryParameter(const Self& rhs);
			virtual ~StaticOfflineGeometryParameter();

			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			__declspec(property(get = getBallDistance, put = setBallDistance)) float ballDistance;
			float getBallDistance() const;
			void setBallDistance(float val);

			__declspec(property(get = getSelectProjectionIdx, put = setSelectProjectionIdx)) int selectProjectionIdx;
			int getSelectProjectionIdx() const;
			void setSelectProjectionIdx(int val);

			__declspec(property(get = getScanAngle, put = setScanAngle)) float scanAngle;
			float getScanAngle() const;
			void setScanAngle(float val);

			__declspec(property(get = getPhantomRadius, put = setPhantomRadius)) float phantomRadius;
			float getPhantomRadius() const;
			void setPhantomRadius(float val);

			__declspec(property(get = getBallArrangement, put = setBallArrangement)) rg::rad::BallBearingArrangementType ballArrangement;
			rg::rad::BallBearingArrangementType getBallArrangement() const;
			void setBallArrangement(rg::rad::BallBearingArrangementType val);

			__declspec(property(get = getEstimationMethod, put = setEstimationMethod)) rg::rad::TrajectoryEstimationMethod estimationMethod;
			rg::rad::TrajectoryEstimationMethod getEstimationMethod() const;
			void setEstimationMethod(rg::rad::TrajectoryEstimationMethod val);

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

rgRegisterSerializableClass(rg::rad::StaticOfflineGeometryParameter, rg::Object, 0);
