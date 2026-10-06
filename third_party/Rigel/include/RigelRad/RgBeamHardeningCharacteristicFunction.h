#pragma once
#include "RigelRad/RgProjectionLinearizationFunction.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(BeamHardeningCharacteristicFunction);

		class RIGELRAD_API BeamHardeningCharacteristicFunction : public Object
		{
		public:
			using Self = BeamHardeningCharacteristicFunction;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(BeamHardeningCharacteristicFunction);
			using PointList = std::vector<rg::Point<double, 2>>;

		public:
			virtual bool isGroup() const { return false; }
			void setThicknessAndAttenuationData(const std::vector<rg::Point<double, 2>>& pts);
			const std::vector<rg::Point<double, 2>>& getThicknessAndAttenuationData()const;
			virtual void estimateParameter() = 0;
			virtual double getMaximumThickness() const = 0;

			double getMinimumEstimationThickness() const { return m_minEstimationThickness; }
			void setMinimumEstimationThickness(double val);
			double getMaximumEstimationThickness() const { return m_maxEstimationThickness; }
			void setMaximumEstimationThickness(double val);


		public:
			virtual double getMuLinear() const = 0;
			virtual double evaluatePoly(double thickness) const = 0;
			virtual double evaluateMono(double thickness) const = 0;
			virtual ProjectionLinearizationFunctionPtr getCorrectionFunction(double mu_linear = 0.0) const = 0;

		public:
			virtual void write(const String& filename, float maxThickness = 1000);

			void writeAttenudationData(const String& filename);
			void readAttenuationData(const String& filename);
		protected:
			BeamHardeningCharacteristicFunction();
			virtual ~BeamHardeningCharacteristicFunction();

		protected:
			BeamHardeningCharacteristicFunction(const Self&) = delete;
			BeamHardeningCharacteristicFunction& operator=(const Self&) = delete;

			std::vector<rg::Point<double, 2>> m_thicknessAttenuationRelationPoints;
			double m_minEstimationThickness;
			double m_maxEstimationThickness;
		};


		rgPointerDeclaration(BeamHardeningCharacteristicFunctionGroup);


		class RIGELRAD_API BeamHardeningCharacteristicFunctionGroup : public BeamHardeningCharacteristicFunction
		{
		public:
			using Self = BeamHardeningCharacteristicFunctionGroup;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(BeamHardeningCharacteristicFunctionGroup);
			

		public:
			virtual bool isGroup() const { return true; }
			uint numOfFunctions() const;
			void clear();
			void add(float physicalCoordYInProjection, BeamHardeningCharacteristicFunctionPtr func);
			float getPhysicalCoordYInProjection(int idx) const;
			BeamHardeningCharacteristicFunctionPtr getFunction(int idx) const;
			void setSelectedFunctionIndex(int idx);
			int getSelectedFunctionIndex() const;

		public:
			void estimateParameter() override;
			double getMaximumThickness() const  override;
			double evaluatePoly(double thickness) const override;
			double evaluateMono(double thickness) const override;
			ProjectionLinearizationFunctionPtr getCorrectionFunction(double mu_linear = 0.0) const override;
			double getMuLinear() const override;

		public:
			virtual ~BeamHardeningCharacteristicFunctionGroup();

		protected:
			BeamHardeningCharacteristicFunctionGroup();

			virtual void printSelf(std::wostream& os, Indent indent) const;

		private:
			int m_curFunctionIndex;
			std::vector<float> m_physicalCoordYInProjection;
			std::vector<BeamHardeningCharacteristicFunctionPtr> m_functionGroup;
		};
	}
}