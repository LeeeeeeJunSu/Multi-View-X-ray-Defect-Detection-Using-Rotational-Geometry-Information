
#pragma once
#include "RgThreeDGeometry.h"
#include "RigelCore/RgSignal.hpp"




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(StaticOnlineGeoCalibration);
		rgPointerDeclaration(StaticOnlineGeoCalibrationResult);

		/// @ingroup RadEnum
		/// @brief An enumeration indicating the type of Space the algorithm will search for.
		enum GeometricScanSpaceConstants
		{
			ScanSpaceProjOffsetX,		///< Search Projection Offset X
			ScanSpaceAxisTiltY,			///< Search Inplane Rotation
			ScanSpaceDim
		};

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A StaticOnlineGeoCalibrationResult api.
		/// 		Class representing the result of static online geometry calibration
		/// 		
		/// @sa @ref SubStaticOnlineGeoCal "Static-Online Geometry Calibration"
		/// 		 	 
		class RIGELRAD_API StaticOnlineGeoCalibrationResult : public Object
		{
		public:
			using Self = StaticOnlineGeoCalibrationResult;		///< Self
			rgNewMacro(Self);									///< New Macro
			rgClassNameMacro(StaticOnlineGeoCalibrationResult);	///< rgClassNameMacro Macro
			friend class StaticOnlineGeoCalibration;

		public:
			/// @brief	Destructor
			~StaticOnlineGeoCalibrationResult();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets optimal geometry
			///
			/// @return	The optimal geometry.

			ThreeDGeometryPtr getOptimalGeometry() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets optimal unit
			///
			/// @param	ss	The ss.
			///
			/// @return	The optimal unit.

			float getOptimalUnit(GeometricScanSpaceConstants ss) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets optimal unit
			///
			/// @param	ss 	The ss.
			/// @param	val	The value.

			void setOptimalUnit(GeometricScanSpaceConstants ss, float val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets optimal value
			///
			/// @param	ss	The ss.
			///
			/// @return	The optimal value.

			float getOptimalValue(GeometricScanSpaceConstants ss) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets optimal value
			///
			/// @param	ss 	The ss.
			/// @param	val	The value.

			void setOptimalValue(GeometricScanSpaceConstants ss, float val);
			
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of measurements
			///
			/// @param	ss	The ss.
			///
			/// @return	The total number of measurements.

			size_t numOfMeasurements(GeometricScanSpaceConstants ss) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets measured perturbation
			///
			/// @param	ss 	The ss.
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The measured perturbation.

			float getMeasuredPerturbation(GeometricScanSpaceConstants ss, size_t idx);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets measured value
			///
			/// @param	ss 	The ss.
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The measured value.

			float getMeasuredValue(GeometricScanSpaceConstants ss, size_t idx);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets measured volumes
			///
			/// @param	ss 	The ss.
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The measured volumes.

			std::vector<RgImage3fPtr>& getMeasuredVolumes(GeometricScanSpaceConstants ss, size_t idx);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Writes a measured volumes
			///
			/// @param	dir			  	The dir.
			/// @param	deleteIfExists	True to delete if exists.

			void writeMeasuredVolumes(const String& dir, bool deleteIfExists);

			/// @brief	Clears this object to its blank/initial state
			void clear();

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			StaticOnlineGeoCalibrationResult();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A StaticOnlineGeoCalibration api.
		/// 		Estimate the optimal geometry parameters from the reconstructed images.
		/// 		
		/// @image html "rad4.4_OnlineMethod.png"
		/// @image latex "rad4.4_OnlineMethod.png" width=1.0\textwidth
		/// 	   
		/// @sa @ref SubStaticOnlineGeoCal "Static-Online Geometry Calibration"

		class RIGELRAD_API StaticOnlineGeoCalibration : public Object
		{
		public:
			using Self = StaticOnlineGeoCalibration;	///< Self
			rgNewMacro(Self);	///< New macro
			rgClassNameMacro(StaticOnlineGeoCalibration);	///< Class name macro

		public:
			/// @brief	Destructor
			virtual ~StaticOnlineGeoCalibration();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets short scan
			///
			/// @return	True if it succeeds, false if it fails.

			bool getShortScan() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets short scan
			///
			/// @param	val	True to value.

			void setShortScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets offset scan
			///
			/// @return	True if it succeeds, false if it fails.

			bool getOffsetScan() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets offset scan
			///
			/// @param	val	True to value.

			void setOffsetScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets local scan
			///
			/// @return	True if it succeeds, false if it fails.

			bool getLocalScan() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets local scan
			///
			/// @param	val	True to value.

			void setLocalScan(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets FDK Weight
			///
			/// @return	True if it succeeds, false if it fails.

			bool getFDKWeight() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets FDK Weight
			///
			/// @param	val	True to value.

			void setFDKWeight(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Determines if we can use GPU buffer
			///
			/// @return	True if it succeeds, false if it fails.

			bool useGPUBuffer() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Use GPU buffer
			///
			/// @param	val	True to value.

			void useGPUBuffer(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Determines if we can keep measured volume data
			///
			/// @return	True if it succeeds, false if it fails.

			bool keepMeasuredVolumeData() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Keep measured volume data
			///
			/// @param	val	True to value.

			void keepMeasuredVolumeData(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	It checks whether the ScanSpace passed as an argument is searched and returns it.
			///
			/// @param	ss	The ss.
			///
			/// @return	True if it succeeds, false if it fails.

			bool searchParameterSpace(GeometricScanSpaceConstants ss) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Set whether to search the ScanSpace passed as an argument.
			///
			/// @param	ss 	The ss.
			/// @param	val	True to value.

			void searchParameterSpace(GeometricScanSpaceConstants ss, bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets scan space range
			///
			/// @param	ss   	The ss.
			/// @param	begin	The begin.
			/// @param	end  	The end.

			void setScanSpaceRange(GeometricScanSpaceConstants ss, float begin, float end);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Finds the scan space range of the given arguments
			///
			/// @param 		 ss   	The ss.
			/// @param       begin	The begin.
			/// @param       end  	The end.

			void getScanSpaceRange(GeometricScanSpaceConstants ss, float& begin, float& end);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets whether the search range is absolute or not.
			/// 		
			/// 		This function allows you to specify whether the search range should be considered as
			/// 		an absolute range. If set to true, the search range is absolute; otherwise, it is
			/// 		relative to a specific value.
			///
			/// @param	val	- If true, the search range is set to absolute; if false, it is set to relative.

			void setAbsoluteSearchRange(bool val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets the current status of the absolute search range setting.
			/// 		
			/// 		This function returns a boolean value indicating whether the search range is
			/// 		currently set as an absolute range or not.
			///
			/// @return	true if the search range is absolute, false if it is relative.

			bool getAbsoluteSearchRange() const;


			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of measurement roi
			///
			/// @return	The total number of measurement roi.

			size_t numOfMeasurementROI() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a measurement roi
			///
			/// @param	roi	The roi.

			void addMeasurementROI(const RgBox3f& roi, const RgVec3f& rot = RgVec3f());

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a measurement roi
			///
			/// @param	size	The size.

			void addMeasurementROI(const RgSize3f& size, const RgVec3f& rot = RgVec3f());

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a measurement roi to 'size'
			///
			/// @param	center	The center.
			/// @param	size  	The size.

			void addMeasurementROI(const RgPoint3f& center, const RgSize3f& size, const RgVec3f& rot = RgVec3f());

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets measurement roi
			///
			/// @param	id	The identifier.
			///
			/// @return	The measurement roi.

			const RgBox3f& getMeasurementROI(size_t id) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Clears the measurement roi
			void clearMeasurementROI();

			/// @brief	Clears this object to its blank/initial state
			void clear();


			void setLocalScanIntensity(float val);
			float getLocalScanIntensity() const;
		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets a conebeam geometry
			///
			/// @param	geometry	The geometry.

			void setInitialGeometry(ThreeDGeometryPtr geometry);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets initial geometry
			///
			/// @return	The initial geometry.

			ThreeDGeometryPtr getInitialGeometry() const;

			void setGeometry(ThreeDGeometryPtr geometry) { setInitialGeometry(geometry); }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	projection	The projection.

			void addProjection(RgImage2fPtr projection);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Number of projections
			///
			/// @return	The total number of projections.

			size_t numOfProjections() const;



		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief		Searches for the optimal geometry parameter
			///
			/// @param      stopEvent	The stop event.
			///
			/// @return		The found optimal calibration factor.

			StaticOnlineGeoCalibrationResultPtr execute(Win32Event& stopEvent);

			StaticOnlineGeoCalibrationResultPtr findOptimal(Win32Event& stopEvent) { return execute(stopEvent); }	// legacy compatibility
			
		public:
			RgSignal<void(float progress)> ProgressEvent;

		protected:
			/// @brief	Default constructor
			StaticOnlineGeoCalibration();

			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};


		// legacy compatibility
		using GeometricCalibration = StaticOnlineGeoCalibration;
		using GeometricCalibrationResult = StaticOnlineGeoCalibrationResult;
		using GeometricCalibrationPtr = std::shared_ptr<GeometricCalibration>;
		using GeometricCalibrationResultPtr = std::shared_ptr<GeometricCalibrationResult>;
	}
}