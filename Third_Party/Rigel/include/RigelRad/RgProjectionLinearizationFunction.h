#pragma once
#include "RigelCore/RgPolynomial.hpp"





namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ProjectionLinearizationFunction);


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A ProjectionLinearizationFunction api.
		class RIGELRAD_API ProjectionLinearizationFunction : public Object
		{
		public:
			using Self = ProjectionLinearizationFunction;
			using Pointer = ProjectionLinearizationFunctionPtr;
			rgClassNameMacro(ProjectionLinearizationFunction);

		public:
			static Pointer create(int type, const std::vector<float>& params);

			static bool isGroup(int type);

		public:
			virtual ~ProjectionLinearizationFunction();

		public:
			virtual bool isGroup() const;

			
			virtual int getType() const;
			virtual float evaluate(float val) const = 0;
			virtual std::vector<float> getParameters() const = 0;

		public:
			virtual Pointer copyBase() const = 0;
			virtual bool equals(const Self* other) const;

		public:
			void write(const String& filename, float maxProjVal);

		protected:
			ProjectionLinearizationFunction(int type);

		protected:
			int m_type;
		};



		rgPointerDeclaration(ProjectionLinearizationFunctionGroup);
		class RIGELRAD_API ProjectionLinearizationFunctionGroup : public ProjectionLinearizationFunction
		{
		public:
			using Self = ProjectionLinearizationFunctionGroup;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(ProjectionLinearizationFunctionGroup);
			rgNewMacro(Self);

		public:
			virtual ~ProjectionLinearizationFunctionGroup();

		public:
			uint numOfFunctions() const;
			void clear();
			void add(float physicalCoordYInProjection, ProjectionLinearizationFunctionPtr func);
			float getPhysicalCoordYInProjection(int idx) const;
			ProjectionLinearizationFunctionPtr getFunction(int idx) const;
			void setSelectedFunctionIndex(int idx);
			int getSelectedFunctionIndex() const;
			ProjectionLinearizationFunction::Pointer copyBase() const override;
			ProjectionLinearizationFunctionGroupPtr copy() const
			{
				return std::static_pointer_cast<Self>(copyBase());
			}

			bool equals(const ProjectionLinearizationFunction* other) const;

		public:
			bool isGroup() const override;
			int getType() const override;
			float evaluate(float val) const  override;
			std::vector<float> getParameters() const  override;

			int getInternalType() const;

		protected:
			ProjectionLinearizationFunctionGroup();

		protected:
			// 다중 함수이므로 어떤 함수에 대한 evaluation을 수행할 것인지 인덱스 명시
			int m_curFunctionIndex;	
			std::vector<float> m_physicalCoordYInProjection;
			std::vector<ProjectionLinearizationFunctionPtr> m_functionGroup;

		};
	}
}




///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Polynomial projection linearization function 
///
/// @param        val	The value.
///
/// @return	A rg::rad::ProjectionLinearizationFunctionPtr.

RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunction(const rg::PolynomialFunction<float>& val);


RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunction(const rg::PolynomialFunction<float>& val, float projMax);


RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunction(const rg::PolynomialFunction<float>& val, float projMax, float slope);


///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Rigel optimized projection linearization function
///
/// @param	factor		 	The factor.
/// @param	fixturePointX	The fixture point x coordinate.
/// @param	scale		 	The scale.
///
/// @return	A rg::rad::ProjectionLinearizationFunctionPtr.

RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunction(float factor, float fixturePointX, float scale);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Physics based beam hardening correction function
///
/// @param	artifactFreeThreshold	The artifact free threshold in projection domain.
/// @param	factor				 	The beam hardening correction factor.
///
/// @return	A rg::rad::ProjectionLinearizationFunctionPtr.

RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunction(float artifactFreeThreshold, float factor);



RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgProjectionLinearizationFunctionEx(float artifactFreeThreshold, float lambda1, float lambda2, float lambda3, float lambda4);

///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Rigel optimized projection linearization function
///
/// @param	factor		 	The factor.
/// @param	scale		 	The scale.
///
/// @return	A rg::rad::ProjectionLinearizationFunctionPtr.

RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgSimpleBHCCoefficient(float factor, float scale);








RIGELRAD_API rg::rad::ProjectionLinearizationFunctionPtr rgBienergyModelProjectionLinearizationFunction(
	float m1, float m2, float alpha, float offset, float maximumThickness, float mu_linear = 0.0f);