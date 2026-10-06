#pragma once

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCircleGeometryCalibrationParameter);
		rgPointerDeclaration(DualCircleGeometryCalibrationTrajectoryDetector);
		class RIGELRADEX_API DualCircleGeometryCalibrationTrajectoryDetector : public rg::Object
		{
		public:
			using Self = DualCircleGeometryCalibrationTrajectoryDetector;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleGeometryCalibrationTrajectoryDetector);
			static Pointer New(uint num_proj) { return Pointer(new Self(num_proj)); }

		public:
			DualCircleGeometryCalibrationTrajectoryDetector(uint num_proj);
			virtual ~DualCircleGeometryCalibrationTrajectoryDetector();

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
			void setBlobPositions(uint proj_idx, const std::vector<RgPoint2f>& pts);
			void setBalls(uint proj_idx, const std::vector<RgSphere2f>& detected_balls);
			void setBalls(uint proj_idx, const std::vector<rg::RotatedBox>& detected_ellipsed);
			
			uint getNumProjections() const;
			uint getNumBlobs(uint proj_idx) const;

			const RgSphere2f& getBall(uint proj_idx, uint ball_idx) const;
			const std::vector<RgSphere2f>& getBalls(uint proj_idx) const;

		public:
			DualCircleGeometryCalibrationParameterPtr execute() const;

			void sortPhantomBalls(uint proj_idx, std::vector<RgSphere2f>& upper_balls, std::vector<RgSphere2f>& lower_balls) const;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
