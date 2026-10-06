
#pragma once
#include "RigelCore/RgRotatedBox.hpp"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOfflineGeoCalibrationResult);///< Pointer to the StaticOfflineGeoCalibrationResult

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Class representing the result of StaticOfflineGeoCalibration processing.
		/// 		As a result, StaticOfflineGeoCalibration derives five geometry parameters: Projection Offset X, Y, SOD, SDD, and Inplane Rotation.
		/// 		You can get the corresponding result value through the object of this class.
		/// 
		class RIGELRAD_API StaticOfflineGeoCalibrationResult : public Object
		{
		public:
			using Self = StaticOfflineGeoCalibrationResult;
			using Pointer = std::shared_ptr<Self>;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object.
			rgNewMacro(Self);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object.
			///
			/// @param	numProj  	Number of projects.
			/// @param	ballCount	Number of balls.
			///
			/// @return	A pointer to the new object
			static Pointer New(uint numProj, uint ballCount);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Class name macro
			rgClassNameMacro(StaticOfflineGeoCalibrationResult);

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of projection
			///
			/// @return	The total number of projection.

			uint numOfProj() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of balls
			///
			/// @return	The total number of balls.

			uint numOfBalls() const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Draws trajectory (internal use)
			/// 		It creates as many projection images as the number of balls of the size passed as a factor, draws a trajectory for one ball in each image, and returns it.
			///
			/// @param	projX	The projection x size.
			/// @param	projY	The projection y size.
			///
			/// @return	A RgImage3fPtr.

			RgImage3fPtr draw(uint projX, uint projY);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Analyze deviation
			/// 		It analyzes how much deviation the detected coordinates have from the ideal trajectory and returns the value.
			///
			/// @return	A std::vector&lt;float&gt;

			std::vector<float> analyzeDeviation();

			///-------------------------------------------------------------------------------------------------
			/// @brief	Writes a deviation to text (internal use)
			///
			/// @param	filename	Filename of the file.

			void writeDeviationToText(const String& filename);

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;


		public:
			float SOD;				///< Source To Object Distance
			float SDD;				///< Source To Detector Distance
			float U0;				///< Projection Offset X
			float V0;				///< Projection Offset Y
			float InplaneRotaiton;	///< In-plane Rotation (Detector pivot angle)

		public:
			// internal use !!
			uint majorAxisProjNo1;
			uint majorAxisProjNo2;
			uint minorAxisProjNo1;
			uint minorAxisProjNo2;
			struct Trajectory 
			{
				std::vector<bool> m_estimatedPoints;
				std::vector<RgPoint2f> m_points;
				std::vector<RgPoint2f> m_physicalPoints;
				RgPoint2f A1, A2, A3, A4;
				RgPoint2f center;
			};
			std::vector<Trajectory> ellipses;
		};



		rgPointerDeclaration(StaticOfflineGeoCalibrationParameter); ///< Pointer to the StaticOfflineGeoCalibrationParameter

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A StaticOfflineGeoCalibrationParameter api.
		/// 		The Parameter object has a Blob coordinate table internally, 
		/// 		and the contents are as shown in the figure below.
		/// 		When adding Blob objects, the order of the Blobs must be guaranteed to be constant and correct for all projections.
		/// 		This can be done more easily with the help of the rg::rad::OfflineGeoCalTrajectoryDetector object.
		/// 		
		///	@sa rg::rad::OfflineGeoCalTrajectoryDetector
		///	@sa @ref SubStaticOfflineGeoCal "Static Offline Geometry Calibration"
		///		
		class RIGELRAD_API StaticOfflineGeoCalibrationParameter : public Object
		{
		public:
			using Self = StaticOfflineGeoCalibrationParameter;
			using Pointer = std::shared_ptr<Self>;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object.
			rgNewMacro(Self);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Class name macro
			rgClassNameMacro(StaticOfflineGeoCalibrationParameter);

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Initializes this object
			///
			/// @param	noProj  	The no projection.
			/// @param	noBalls 	The no balls.
			/// @param	projInfo	Information describing the projection.

			void init(uint noProj, uint noBalls, ImageInfo<2>::Pointer projInfo);

			/// @brief	Clears this object to its blank/initial state

			void clear();

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of projection
			///
			/// @return	The total number of projection.

			uint numOfProj() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of balls
			///
			/// @return	The total number of balls.

			uint numOfBalls() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	This function is deprecated.
			///

			bool valid(uint projIdx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	This function is deprecated.
			/// 		

			void setValid(uint projIdx, bool valid );

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets BLOB position in pixel coordinate
			///
			/// @param	projIdx 	Zero-based index of the projection.
			/// @param	ballID  	Identifier for the ball.
			/// @param	pixelPos	The pixel position of the blob.

			void setBlobPosition(uint projIdx, uint ballID, const RgPoint2f& pixelPos, bool estimated);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets BLOB position
			///
			/// @param	projIdx	Zero-based index of the projection.
			/// @param	ballID 	Identifier for the ball.
			///
			/// @return	The BLOB position.

			const RgPoint2f& getBlobPosition(uint projIdx, uint ballID) const;

			bool getEstimatedFlag(uint projIdx, uint ballID) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Index to physical transform matrix
			///
			/// @return	A RgMatrix3x3f.

			RgMatrix3x3f indexToPhysicalTransformMatrix() const;

		public:
			friend class cereal::access;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Saves
			///
			/// @tparam	Archive	Type of the archive.
			/// @param        archive	The archive.
			/// @param 		   	version	The version.

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Loads
			///
			/// @tparam	Archive	Type of the archive.
			/// @param        archive	The archive.
			/// @param 		   	version	The version.

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			std::vector<std::vector<RgPoint2f>> m_posTable;
			std::vector<std::vector<bool>> m_estimatedFlagTable;
			ImageInfo<2>::Pointer m_projectionInfo;
			std::vector<bool> m_valid_table;
		};



		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A StaticOfflineGeoCalibration api.
		/// 		In the case of performing repeated CT scans under fixed geometry conditions, 
		/// 		it is possible to search for geometry parameters using a calibration phantom 
		/// 		and then apply the detected values to use them. StaticOfflineGeoCalibration provides an Offline Calibration method that 
		/// 		can detect 5 values of SOD, SDD, Projection Offset X, Y, and Inplane Rotation 
		/// 		through a specially designed phantom. The phantom used for StaticOfflineGeoCalibration 
		/// 		has the following shape, and if you obtain the trajectory of the bear metal ball 
		/// 		from the X-ray images taken at various angles, you can get the data as shown 
		/// 		in the figure on the right.@n
		/// 		
		/// @image html "rad4.4_OfflineMethod.png" width=700px
		/// @image latex "rad4.4_OfflineMethod.png" width=0.7\textwidth
		/// 	   
		/// @sa @ref SubStaticOfflineGeoCal "StaticOfflineGeoCalibration"
		/// 		
		class RIGELRAD_API StaticOfflineGeoCalibration
		{
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Executes Calibration
			///
			/// @param	param				The parameter.
			/// @param	ballDistanceInMM	The ball distance in millimeters.
			/// @param	ScanAngle			The scan angle.
			/// @param	method				The trajectory estimation method type.
			///
			/// @return	An OfflineGeoCalibrationResultPtr.

			static StaticOfflineGeoCalibrationResultPtr execute(
				StaticOfflineGeoCalibrationParameterPtr param,
				float ballDistanceInMM,				// Distance from ball to ball
				float ScanAngle,					// Scan Angle
				rg::rad::TrajectoryEstimationMethod method = rg::rad::TrajectoryEstimationMethod::AnalysisBased); // Estimation method
				
		};

		using OfflineGeoCalibration = StaticOfflineGeoCalibration;
		using OfflineGeoCalibrationParameter = StaticOfflineGeoCalibrationParameter;
		using OfflineGeoCalibrationResults = StaticOfflineGeoCalibrationResult;

		using OfflineGeoCalibrationPtr = std::shared_ptr<OfflineGeoCalibration>;
		using OfflineGeoCalibrationParameterPtr = std::shared_ptr<OfflineGeoCalibrationParameter>;
		using OfflineGeoCalibrationResultsPtr = std::shared_ptr<OfflineGeoCalibrationResults>;
	}
}



///-------------------------------------------------------------------------------------------------
/// @ingroup RadFunction
/// @brief	Static offline geometry calibration
///
/// @param	param				The parameter.
/// @param	ballDistanceInMM	The ball distance in millimetres.
/// @param	ScanAngle			The scan angle.
/// @param	strategy			The trajectory selection strategy.
///
/// @return	A rg::rad::StaticOfflineGeoCalibrationResultPtr.
/// 		
/// @sa @ref rg::rad::StaticOfflineGeoCalibration

RIGELRAD_API rg::rad::StaticOfflineGeoCalibrationResultPtr rgStaticOfflineGeoCalibration(
	rg::rad::StaticOfflineGeoCalibrationParameterPtr param,
	float ballDistanceInMM, 
	float ScanAngle, 
	rg::rad::TrajectoryEstimationMethod method = rg::rad::TrajectoryEstimationMethod::AnalysisBased);
	