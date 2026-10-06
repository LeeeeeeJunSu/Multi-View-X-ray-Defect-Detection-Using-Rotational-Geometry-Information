#pragma once
#include "CompleteGeoCalAlgorithm/DetectorAngleRefinement.h"
#include "RgDualCircleGeometryCalibrationResult.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(PhantomBallInfo);
		class RIGELRADEX_API PhantomBallInfo : public rg::Object
		{
		public:
			using Self = PhantomBallInfo;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(PhantomBallInfo);

		public:
			PhantomBallInfo();
			PhantomBallInfo(const Self& rhs);
			PhantomBallInfo(const RgPoint2f& pt, bool found = true);
			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			bool operator!=(const Self& rhs) const;

		public:
			__declspec(property(get = getPoint, put = setPoint)) const RgPoint2f& Point;
			const RgPoint2f& getPoint() const { return m_point; }
			void setPoint(const RgPoint2f& pt) { m_point = pt; }

			__declspec(property(get = getFound, put = setFound)) bool Found;
			bool getFound() const { return m_found; }
			void setFound(bool val) { m_found = val; }

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			RgPoint2f m_point;
			bool m_found = true;
		};




		rgPointerDeclaration(DualCircleGeometryCalibrationParameter);
		class RIGELRADEX_API DualCircleGeometryCalibrationParameter : public rg::Object
		{
		public:
			using Self = DualCircleGeometryCalibrationParameter;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleGeometryCalibrationParameter);
			static Pointer New(uint num_proj) { return Pointer(new Self(num_proj)); }

		protected:
			DualCircleGeometryCalibrationParameter();

		public:			
			DualCircleGeometryCalibrationParameter(uint num_proj);
			DualCircleGeometryCalibrationParameter(const Self& rhs);
			virtual ~DualCircleGeometryCalibrationParameter();
			Self& operator=(const Self& rhs);
			bool operator==(const Self& rhs) const;
			bool operator!=(const Self& rhs) const;

		public:
			uint getPhantomBallCount() const;
			void setPhantomBallCount(uint cnt);

			float getPhantomRadius() const;
			void setPhantomRadius(float rad);

			float getPhantomLength() const;
			void setPhantomLength(float len);

			rg::ImageInfo<2>::Pointer getProjectionImageInfo() const;
			void setProjectionImageInfo(rg::ImageInfo<2>::Pointer proj_info);

		public:
			void addDetectedBall(uint proj_idx, const PhantomBallInfo& ball_info);
			void setDetectedBalls(uint proj_idx, const std::vector<PhantomBallInfo>& ball_infos);

			bool getDetectionError(uint proj_idx, rg::String& msg) const;
			void setDetectionError(uint proj_idx, const rg::String& msg);

			uint getNumProjections() const;
			uint getNumDetectedBalls(uint proj_idx) const;
			const PhantomBallInfo& getDetectedBall(uint proj_idx, uint ball_idx) const;
			const std::vector<PhantomBallInfo>& getDetectedBalls(uint proj_idx) const;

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
		


		rgPointerDeclaration(DualCircleGeometryCalibration);
		class RIGELRADEX_API DualCircleGeometryCalibration : public rg::Object
		{
		public:
			using Self = DualCircleGeometryCalibration;
			using Pointer = std::shared_ptr<Self>;
			using ResultType = rg::rad::DualCircleGeometryCalibrationResult;
			using ResultListType = rg::rad::DualCircleGeometryCalibrationResultList;
			rgClassNameMacro(DualCircleGeometryCalibration);
			rgNewMacro(Self);

		public:
			DualCircleGeometryCalibration();
			virtual ~DualCircleGeometryCalibration();
			RgSignal<void(const size_t& cur, const size_t& total, const rg::String& name)> ProgressEvent;

		public:
			void setCalibrationParameter(rg::rad::DualCircleGeometryCalibrationParameterPtr param);
			rg::rad::DualCircleGeometryCalibrationParameterPtr getCalibrationParameter() const;

			void setPhantomOffsetSearchRange(const rg::float2& range, float step);
			void setPhantomTiltSearchRange(const rg::float2& range, float step);
			void setMeasureIsocenterGeometry(bool val);
			void setShortScan(bool val);
			void setSmoothAlgorithmResults(bool val);
			void setThetaPhiApproximation(bool val);
			void setDetectorAngleRefinement(bool val);
			void setSourceStationarityRefinement(bool val);
			void setDetectorAngleRefinementMethod(DetectorAngleRefinementMethod method);
			void setDetectorAngleRefinementCoarseSearch(double half_range_deg, double step_deg);
			void setDetectorAngleRefinementFineSearch(double half_range_deg, double step_deg);
			void setDetectorAngleRefinementCoordinateDescentIterations(int iterations);

		public:
			ResultListType::Pointer execute(rg::Win32Event& stopEvt);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::rad::PhantomBallInfo, rg::Object, 0);
rgRegisterSerializableClass(rg::rad::DualCircleGeometryCalibrationParameter, rg::Object, 0);
