#pragma once
#include "RigelRad/RgConebeamGeometryIEC.h"




namespace rg
{
	namespace rad
	{
		/**
		 * @ingroup RadEnum
		 * @enum TomosynthesisGeometryType
		 * @brief Enum representing the type of tomosynthesis geometry.
		 */
		enum class TomosynthesisGeometryType
		{
			Circular,          ///< Circular geometry type
			FullIsoCentric,    ///< Full isocentric geometry type
			Linear,             ///< Linear geometry type
			PartialIsocentric,	///< Partial isocentric with fixed detector geometry type
		};


		/**
		 * @ingroup RadClass
		 * @class TomosynthesisGeometryParameter
		 * @brief Base class for tomosynthesis geometry parameters.
		 */
		class RIGELRAD_API TomosynthesisGeometryParameter
		{
		public:
			/**
			 * @brief Virtual destructor.
			 */
			virtual ~TomosynthesisGeometryParameter();

		public:
			const TomosynthesisGeometryType GeometryType; ///< Type of the tomosynthesis geometry
			float SOD;                 ///< Source to Object Distance
			float SDD;                 ///< Source to Detector Distance
			float ProjectionOffsetX;   ///< Projection offset in the X direction
			float ProjectionOffsetY;   ///< Projection offset in the Y direction
			float SourceOffsetX;       ///< Source offset in the X direction
			float SourceOffsetY;       ///< Source offset in the Y direction
			float InplaneAngle;        ///< In-plane angle of the geometry
			float OutOfPlaneAngle;     ///< Out-of-plane angle of the geometry
			uint NumOfProjection;      ///< Number of projections

		protected:
			/**
			 * @brief Constructor with geometry type parameter.
			 * @param type The type of tomosynthesis geometry.
			 */
			TomosynthesisGeometryParameter(TomosynthesisGeometryType type);
		};

		/**
		 * @ingroup RadClass
		 * @class CircularTomosynthesisGeometryParameter
		 * @brief Class for circular tomosynthesis geometry parameters.
		 * @image html "rad-Tomosynthesis_Circular.jpg" 
		 * @image latex "rad-Tomosynthesis_Circular.jpg" width=0.8\textwidth
		 */
		class RIGELRAD_API CircularTomosynthesisGeometryParameter : public TomosynthesisGeometryParameter
		{
		public:
			/**
			 * @brief Constructor.
			 */
			CircularTomosynthesisGeometryParameter();

			/**
			 * @brief Virtual destructor.
			 */
			virtual ~CircularTomosynthesisGeometryParameter();

		public:
			float StartAngle;       ///< Starting angle of the scan
			float ScanAngle;        ///< Total scan angle
			float TiltAngle;        ///< Tilt angle of the detector
			bool InverseDirection;  ///< Flag to indicate if the scanning direction is inverse
		};

		/**
		 * @ingroup RadClass
		 * @class FullIsoCentricTomosynthesisGeometryParameter
		 * @brief Class for full isocentric tomosynthesis geometry parameters.
		 * @image html "rad-Tomosynthesis_FullIsocentric.jpg" 
		 * @image latex "rad-Tomosynthesis_FullIsocentric.jpg" width=0.8\textwidth
		 */
		class RIGELRAD_API FullIsoCentricTomosynthesisGeometryParameter : public TomosynthesisGeometryParameter
		{
		public:
			/**
			 * @brief Constructor.
			 */
			FullIsoCentricTomosynthesisGeometryParameter();

			/**
			 * @brief Virtual destructor.
			 */
			virtual ~FullIsoCentricTomosynthesisGeometryParameter();

		public:
			float StartAngleOffset; ///< Offset of the starting angle
			float ScanAngle;        ///< Total scan angle
			bool InverseDirection;  ///< Flag to indicate if the scanning direction is inverse


			/**
			 * @brief Flag to include the last angle in the scan
			 * @image html "rad-Tomosynthesis_FullIsocentric_IncludeLastAngle.jpg" 
			 * @image latex "rad-Tomosynthesis_FullIsocentric_IncludeLastAngle.jpg" width=1.0\textwidth
			 */
			bool IncludeLastAngle; 
		};




		/**
		 * @ingroup RadClass
		 * @class LinearTomosynthesisGeometryParameter
		 * @brief Class for linear tomosynthesis geometry parameters.
		 * @image html "rad-Tomosynthesis_Linear.jpg" 
		 * @image latex "rad-Tomosynthesis_Linear.jpg" width=0.8\textwidth
		 */
		class RIGELRAD_API LinearTomosynthesisGeometryParameter : public TomosynthesisGeometryParameter
		{
		public:
			/**
			 * @brief Constructor.
			 */
			LinearTomosynthesisGeometryParameter();

			/**
			 * @brief Virtual destructor.
			 */
			virtual ~LinearTomosynthesisGeometryParameter();

		public:
			/**
			 * @brief Flag to include the last angle in the scan
			 * @image html "rad-Tomosynthesis_Linear_IncludeLastAngle.jpg"
			 * @image latex "rad-Tomosynthesis_Linear_IncludeLastAngle.jpg" width=1.0\textwidth
			 * 
			 */ 
			bool IncludeLastAngle; 
			float DetectorMovement;
			float SourceMovement;
			bool GantryMovement;
			float TrajectoryInplaneAngle;
		};




		/**
		 * @ingroup RadClass
		 * @class PartialIsocentricTomosynthesisGeometryParameter
		 * @brief Class for full isocentric tomosynthesis geometry parameters.
		 * @image html "rad-Tomosynthesis_PartialIsocentric.jpg"
		 * @image latex "rad-Tomosynthesis_PartialIsocentric.jpg" width=0.8\textwidth
		 */
		class RIGELRAD_API PartialIsocentricTomosynthesisGeometryParameter : public TomosynthesisGeometryParameter
		{
		public:
			/**
			 * @brief Constructor.
			 */
			PartialIsocentricTomosynthesisGeometryParameter();

			/**
			 * @brief Virtual destructor.
			 */
			virtual ~PartialIsocentricTomosynthesisGeometryParameter();

		public:
			float TiltAngle;        ///< Total scan angle
			bool InverseDirection;  ///< Flag to indicate if the scanning direction is inverse

			/**
			 * @brief Flag to include the last angle in the scan
			 * @image html "rad-Tomosynthesis_FullIsocentric_IncludeLastAngle.jpg"
			 * @image latex "rad-Tomosynthesis_FullIsocentric_IncludeLastAngle.jpg" width=1.0\textwidth
			 */
			bool IncludeLastAngle;
		};



		/**
		 * @ingroup RadFunction
		 * @brief Creates a tomosynthesis geometry based on the provided parameters.
		 *
		 * @param param A reference to a TomosynthesisGeometryParameter object that specifies the parameters for the geometry.
		 * @return ConebeamGeometryIECPtr A pointer to the created tomosynthesis geometry.
		 */
		RIGELRAD_API ConebeamGeometryIECPtr createTomosynthesisGeometry(const TomosynthesisGeometryParameter& param);
	}
}


