#pragma once
#include "RigelCore/RgCollection.hpp"
#include "RigelRad/RgThreeDGeometry.h"

class DualCircleCalibrationState;
namespace rg
{
	namespace rad
	{
		enum class CalibrationTrajectoryType
		{
			ProjectedInPixel,
			RawPoseInPhantomUV,
			EtaCorrectedInPhantomUV,
			CalibratedInPhantomUV,
		};

		rgPointerDeclaration(PhantomTrajectory);
		class RIGELRADEX_API PhantomTrajectory : public rg::Object
		{
		public:
			using Self = PhantomTrajectory;
			using Pointer = std::shared_ptr<Self>;
			using MarkerListType = std::vector<RgPoint2f>;
			rgClassNameMacro(PhantomTrajectory);
			rgNewMacro(Self);
			static Pointer New(uint numTraj) {
				return Pointer(new Self(numTraj));
			}
			static Pointer New(std::initializer_list<MarkerListType> markerLists) {
				return Pointer(new Self(markerLists));
			}

		public:
			PhantomTrajectory();
			PhantomTrajectory(uint numTraj);
			PhantomTrajectory(std::initializer_list<MarkerListType> markerLists);
			virtual ~PhantomTrajectory();

		public:
			void addMarkers(const MarkerListType& pts);
			void setMarkers(const MarkerListType& pts, uint idx);
			const MarkerListType& getMarkers(uint idx) const;
			void getMarkers(MarkerListType& pts, uint idx) const;
			rg::RotatedBox getEllipse(uint idx) const;

			size_t size() const;
			void clear();

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};





		rgPointerDeclaration(DualCircleGeometryCalibrationResult);
		class RIGELRADEX_API DualCircleGeometryCalibrationResult : public rg::Object
		{
		public:
			using Self = DualCircleGeometryCalibrationResult;
			using Pointer = std::shared_ptr<Self>;
			using TrajectoryType = rg::rad::PhantomTrajectory;
			using TrajectoryTypePtr = TrajectoryType::Pointer;
			rgClassNameMacro(DualCircleGeometryCalibrationResult);
			rgNewMacro(Self);

		public:
			DualCircleGeometryCalibrationResult();
			virtual ~DualCircleGeometryCalibrationResult();

		public:
			uint getProjectionIndex() const;
			void setProjectionIndex(uint idx);

			const rg::ImageInfo<2>* getProjectionImageInfo() const;
			void setProjectionImageInfo(const rg::ImageInfo<2>* proj_info);

			const RgPoint2f& getPiercingPoint() const;
			void setPiercingPoint(const RgPoint2f& pt);

			const RgPoint2f& getPiercingPointUV() const;
			void setPiercingPointUV(const RgPoint2f& pt);

			float getDetectorAngleEta() const;
			void setDetectorAngleEta(float eta_rad);

			float getDetectorAngleTheta() const;
			void setDetectorAngleTheta(float theta_rad);

			float getDetectorAnglePhi() const;
			void setDetectorAnglePhi(float phi_rad);

			const RgPoint3f& getSourcePositionVirtual() const;
			void setSourcePositionVirtual(const RgPoint3f& pos);

			const RgPoint3f& getSourcePositionReal() const;
			void setSourcePositionReal(const RgPoint3f& pos);

			const RgPoint3f& getDetectorPositionVirtual() const;
			void setDetectorPositionVirtual(const RgPoint3f& pos);

			float getGantryAngle() const;
			void setGantryAngle(float angle_rad);

			const rg::rad::SDUV& getSDUVPhantomCoord() const;
			void setSDUVPhantomCoord(const rg::rad::SDUV& sduv);

			const rg::rad::SDUV& getSDUVIsocenterCoord() const;
			void setSDUVIsocenterCoord(const rg::rad::SDUV& sduv);

			const rg::rad::GeometryParameter& getGeometryParamPhantomCoord() const;
			void setGeometryParamPhantomCoord(const rg::rad::GeometryParameter& param);

			const rg::rad::GeometryParameter& getGeometryParamIsocenterCoord() const;
			void setGeometryParamIsocenterCoord(const rg::rad::GeometryParameter& param);

			std::vector<float> getBallDistances() const;
			void setBallDistances(const std::vector<float>& dists);
			float getMeanBallDistance() const;
			float getMinBallDistance() const;
			float getMaxBallDistance() const;
			float getMeanBallDistanceInPixel() const;

			void addTrajectory(CalibrationTrajectoryType type, TrajectoryTypePtr trajectory);
			TrajectoryTypePtr getTrajectory(CalibrationTrajectoryType type) const;

			bool getError(rg::String* msg = nullptr) const;
			void setError(bool err, const rg::String& msg = L"");

			void setInternalParam(const DualCircleCalibrationState& state);
			const DualCircleCalibrationState& getInternalParam() const;

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;

		};




		rgPointerDeclaration(OfflineGeoCalibrationPhantom);
		rgPointerDeclaration(DualCircleGeometryCalibrationResultList);
		class RIGELRADEX_API DualCircleGeometryCalibrationResultList : public rg::Collection<DualCircleGeometryCalibrationResultPtr>
		{
		public:
			using Self = DualCircleGeometryCalibrationResultList;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCircleGeometryCalibrationResultList);
			rgNewMacro(Self);
			static Pointer New(size_t num_results) { return Pointer(new Self(num_results)); }

		public:
			DualCircleGeometryCalibrationResultList();
			DualCircleGeometryCalibrationResultList(size_t num_results);
			virtual ~DualCircleGeometryCalibrationResultList();

		public:
			size_t getNumResults() const;			
			void addResult(DualCircleGeometryCalibrationResultPtr result);
			void setResult(uint idx, DualCircleGeometryCalibrationResultPtr result);
			DualCircleGeometryCalibrationResultPtr addResult();
			DualCircleGeometryCalibrationResultPtr getResult(uint idx) const;
			void clearResults();

		public:
			float getElapsedTime() const;
			void setElapsedTime(float ms);

			const RgVec3f& getPhantomTranslation() const;
			void setPhantomTranslation(const RgVec3f& pos);

			const RgVec2f& getPhantomOrientation() const;
			void setPhantomOrientation(const RgVec2f& orient);

			const RgMatrix3x3f& getPhantomTiltMatrix() const;
			void setPhantomTiltMatrix(const RgMatrix3x3f& mat);

			OfflineGeoCalibrationPhantomPtr getIdealPhantom() const;
			void setIdealPhantom(const OfflineGeoCalibrationPhantomPtr& phantom);

		public:
			bool isExistError() const;
			OfflineGeoCalibrationPhantomPtr createCurrentPhantom() const;
			ThreeDGeometryPtr createIsocenterGeometry(float start_angle = 0.f) const;
			ThreeDGeometryPtr createPhantomCoordGeometry() const;
			ThreeDGeometryPtr createPhantomCoordGeometry(float start_angle) const;

			std::vector<float> getMeanBallDistances(bool pixel_unit, bool err_interp = false, std::set<uint>* err_indices = nullptr) const;
			std::set<uint> getErrorProjectionIndices() const;

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const rg::rad::DualCircleGeometryCalibrationResult& val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const rg::rad::DualCircleGeometryCalibrationResult& val);
RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const rg::rad::DualCircleGeometryCalibrationResult* val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const rg::rad::DualCircleGeometryCalibrationResult* val);
RIGELRADEX_API std::ostream& operator<<(std::ostream& os, rg::rad::DualCircleGeometryCalibrationResultPtr val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, rg::rad::DualCircleGeometryCalibrationResultPtr val);

RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const rg::rad::DualCircleGeometryCalibrationResultList& val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const rg::rad::DualCircleGeometryCalibrationResultList& val);
RIGELRADEX_API std::ostream& operator<<(std::ostream& os, const rg::rad::DualCircleGeometryCalibrationResultList* val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, const rg::rad::DualCircleGeometryCalibrationResultList* val);
RIGELRADEX_API std::ostream& operator<<(std::ostream& os, rg::rad::DualCircleGeometryCalibrationResultListPtr val);
RIGELRADEX_API std::wostream& operator<<(std::wostream& os, rg::rad::DualCircleGeometryCalibrationResultListPtr val);
