#pragma once
#include "RigelCore/RgPointSet.h"
#include "RigelRad/RgThreeDGeometry.h"
#include "RgRegistration2D3DResult.h"



namespace rg
{
	rgPointerDeclaration(PointSetRegistration2D3D);

	class RIGELREGISTRATION2D3D_API PointSetRegistration2D3D : public Object
	{
	public:
		using Self = PointSetRegistration2D3D;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(PointSetRegistration2D3D);

	public:
		using FixedPointSetType = PointSet<float, 2>;
		using FixedPointSetPointer = typename FixedPointSetType::Pointer;

		using MovingPointSetType = PointSet<float, 3>;
		using MovingPointSetPointer = typename  MovingPointSetType::Pointer;

	public:
		virtual ~PointSetRegistration2D3D();

	public:
		void setInitialGeometry(rg::rad::ThreeDGeometryPtr val);
		rg::rad::ThreeDGeometryPtr getInitialGeometry()const;

		void setFixedPointSet(FixedPointSetPointer val, int projIndex);
		FixedPointSetPointer getFixedPointSet() const;
		void updateFixedPointSet(FixedPointSetPointer val, int projIndex);

		void setMovingPointSet(MovingPointSetPointer val);
		MovingPointSetPointer getMovingPointSet() const;
		void updateMovingPointSet(MovingPointSetPointer val);

		int getProjectionIndex() const;

	public:
		void setInitialStepLength(StepLengthType val);
		StepLengthType getInitialStepLength() const;
		
		size_t getMaximumIteration() const;
		void setMaximumIteration(size_t val);
		
		float getXTolerance() const;
		void setXTolerance(float val);

		bool getOptimizationFlag(RayCastParameterType val) const;
		void setOptimizationFlag(RayCastParameterType type, bool val);

	public:
		void initialize();

		bool initialized();

		void cleanUp();


	public:
		typename Registration2D3DResult::Pointer run();

	protected:
		PointSetRegistration2D3D();

	private:
		PointSetRegistration2D3D(const PointSetRegistration2D3D& rhs) = delete;

		PointSetRegistration2D3D& operator=(const PointSetRegistration2D3D& rhs) = delete;

	private:
		struct impl;
		std::unique_ptr<impl> m_impl;
	};
}