#pragma once
#include "RigelCore/RgPointSet.h"
#include "RigelRad/RgThreeDGeometry.h"
#include "RigelRad/RgRadUtil.h"
#include "RgRegistration2D3DResult.h"


namespace rg
{
	rgPointerDeclaration(PhantomPositionRegistration);

	enum class PhantomPositionType { GlobalPosition, BallPosition};


	class RIGELREGISTRATION2D3D_API PhantomPositionRegistration : public Object
	{
	public:
		using Self = PhantomPositionRegistration;
		using Pointer = std::shared_ptr<Self>;
		rgNewMacro(Self);
		rgClassNameMacro(PhantomPositionRegistration);

	public:
		using FixedPointSetType = PointSet<float, 2>;
		using FixedPointSetPointer = typename FixedPointSetType::Pointer;

		using MovingPointSetType = PointSet<float, 3>;
		using MovingPointSetPointer = typename  MovingPointSetType::Pointer;

	public:
		virtual ~PhantomPositionRegistration();

	public:
		void setComputationType(RgMemType memType, int devID);
		RgMemType getMemType() const;
		int getDeviceID() const;

		PhantomPositionType getPhantomPositionType() const;
		void setPhantomPositionType(PhantomPositionType val);

		void setGeometry(rg::rad::ThreeDGeometryPtr val);
		rg::rad::ThreeDGeometryPtr getGeometry()const;

		// Physical Position
		void setBlobPositionTable(const std::vector< std::vector<RgPoint2f>>& positions);
		const std::vector< std::vector<RgPoint2f>>& getBlobPositionTable() const;

		void setPhantomMarkers(const std::vector<RgPoint3f>& vals);
		const std::vector<RgPoint3f>& getPhantomMarkers() const;

	public:
		void setInitialStepLength(StepLengthType val);
		StepLengthType getInitialStepLength() const;

		size_t getMaximumIteration() const;
		void setMaximumIteration(size_t val);

		float getXTolerance() const;
		void setXTolerance(float val);

		void setInitialPosition(const VectorXf& val);
		const VectorXf& getInitialPosition() const;

	public:
		void initialize();
		bool initialized();
		void cleanUp();

	public:
		typename Registration2D3DResult::Pointer run();

	protected:
		PhantomPositionRegistration();

	private:
		PhantomPositionRegistration(const PhantomPositionRegistration& rhs) = delete;

		PhantomPositionRegistration& operator=(const PhantomPositionRegistration& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};

	void RIGELREGISTRATION2D3D_API transformGlobalPhantomPosition(const std::vector<RgPoint3f>& markers, std::vector<RgPoint3f>& outputPositions, const RgVec3f& rotationInRadian, const RgVec3f& translation);
	void RIGELREGISTRATION2D3D_API transformGlobalPhantomPosition(const std::vector<RgPoint3f>& markers, std::vector<RgPoint3f>& outputPositions, const rg::VectorXf& parameter);
	void RIGELREGISTRATION2D3D_API transformPhantomBallPosition(const std::vector<RgPoint3f>& markers, std::vector<RgPoint3f>& outputPositions, const rg::VectorXf& parameter);

	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const std::vector<RgPoint2f>& blobPos, const std::vector<RgPoint3f>& markers, rg::rad::ThreeDGeometryPtr geometry, int projIdx, RgMemType memType = RgMemGpu);
	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const std::vector<RgPoint2f>& blobPos, const std::vector<RgPoint3f>& markers, rg::rad::ThreeDGeometryPtr geometry, int projIdx, const rg::VectorXf& parameter, RgMemType memType = RgMemGpu);
	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const std::vector<RgPoint2f>& blobPos, const std::vector<RgPoint3f>& markers, rg::rad::ThreeDGeometryPtr geometry, int projIdx, const RgVec3f& translation, const RgVec3f& rotation, RgMemType memType = RgMemGpu);

	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const rg::rad::PhantomProjectionInfo& ppinfo, RgMemType memType = RgMemGpu);
	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const rg::rad::PhantomProjectionInfo& ppinfo, const rg::VectorXf& parameter, RgMemType memType = RgMemGpu);
	float RIGELREGISTRATION2D3D_API measurePhantomPositioningError(const rg::rad::PhantomProjectionInfo& ppinfo, const RgVec3f& translation, const RgVec3f& rotation, RgMemType memType = RgMemGpu);

	rg::VectorXf RIGELREGISTRATION2D3D_API findInitialPhantomPosition(const rg::rad::PhantomProjectionInfo& ppinfo, float tolerance);
}


