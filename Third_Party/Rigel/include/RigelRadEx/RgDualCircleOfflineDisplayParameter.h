#pragma once

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCircleOfflineDisplayParameter);
		class RIGELRADEX_API DualCircleOfflineDisplayParameter : public rg::Object
		{
		public:
			using Self = DualCircleOfflineDisplayParameter;
			using SuperClass = rg::Object;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleOfflineDisplayParameter);
			rgNewMacro(Self);

		public:
			DualCircleOfflineDisplayParameter();
			DualCircleOfflineDisplayParameter(const Self& rhs);
			virtual ~DualCircleOfflineDisplayParameter();

			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			bool operator!=(const Self& rhs) const;
			Pointer copy() const;
			bool equal(const Self* rhs) const;

		public:
			__declspec(property(get = getTrajectory, put = setTrajectory)) bool trajectory;
			bool getTrajectory() const;
			void setTrajectory(bool val);

			__declspec(property(get = getCalibratedPoints, put = setCalibratedPoints)) bool calibratedPoints;
			bool getCalibratedPoints() const;
			void setCalibratedPoints(bool val);

			__declspec(property(get = getOptimizedPoints, put = setOptimizedPoints)) bool optimizedPoints;
			bool getOptimizedPoints() const;
			void setOptimizedPoints(bool val);

			__declspec(property(get = getPiercingPoint, put = setPiercingPoint)) bool piercingPoint;
			bool getPiercingPoint() const;
			void setPiercingPoint(bool val);

			__declspec(property(get = getDetectorRoll, put = setDetectorRoll)) bool detectorRoll;
			bool getDetectorRoll() const;
			void setDetectorRoll(bool val);

			__declspec(property(get = getDetectorPitch, put = setDetectorPitch)) bool detectorPitch;
			bool getDetectorPitch() const;
			void setDetectorPitch(bool val);

			__declspec(property(get = getDetectorYaw, put = setDetectorYaw)) bool detectorYaw;
			bool getDetectorYaw() const;
			void setDetectorYaw(bool val);

			__declspec(property(get = getProcessedPoints, put = setProcessedPoints)) bool processedPoints;
			bool getProcessedPoints() const;
			void setProcessedPoints(bool val);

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

rgRegisterSerializableClass(rg::rad::DualCircleOfflineDisplayParameter, rg::Object, 0);
