#pragma once
#include "RigelRad/RgThreeDGeometry.h"



namespace rg
{
	class Registration2D3DResultImpl;

	rgPointerDeclaration(Registration2D3DResult);

	class RIGELREGISTRATION2D3D_API Registration2D3DResult : public Object
	{
	public:
		using Self = Registration2D3DResult;
		using SuperClass = Object;
		using Pointer = std::shared_ptr<Self>;
		using ConstPointer = std::shared_ptr<const Self>;
		rgNewMacro(Self);
		rgClassNameMacro(Registration2D3DResult);

	public:
		virtual ~Registration2D3DResult();

	public:
		float elapsedMilliseconds() const;
		size_t numOfIteration() const;
		size_t numOfFunctionEval() const;
		float getValue(size_t idx) const;
		const std::vector<float>& getValueHistory() const;
		const VectorXf& getPosition(size_t idx) const;
		const std::vector<VectorXf>& getPositionHistory() const;
		const VectorXf& getBestPosition() const;
		float getBestCost() const;
		const String& getStopConditionDescription() const;
		const rg::rad::GeometryParameter& getGeometryParameter() const;
		void setGeometryParameter(const rg::rad::GeometryParameter& param);

	protected:
		void printSelf(std::wostream& os, Indent indent) const override;

	protected:
		Registration2D3DResult();
		Registration2D3DResult(const Registration2D3DResult& rhs) = delete;
		Registration2D3DResult& operator=(const Registration2D3DResult& rhs) = delete;

	public:
		std::unique_ptr<Registration2D3DResultImpl> m_impl;
	};
}
