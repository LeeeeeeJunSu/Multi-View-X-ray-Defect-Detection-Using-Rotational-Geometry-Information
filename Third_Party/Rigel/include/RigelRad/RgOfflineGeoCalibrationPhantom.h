
#pragma once


namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(OfflineGeoCalibrationPhantom);
		rgPointerDeclaration(ThreeDGeometry);


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	A OfflineGeoCalibrationPhantom api.
		/// 		The phantom used for Dynamic Offline Calibration requires information on the location of 
		/// 		metal beads that are known in advance. 
		/// 		This is a class representing phantom data.
		/// 	
		/// @sa @ref SubDynamicOfflineGeoCal "Dynamic offline geometry calibration" 
		
		class RIGELRAD_API OfflineGeoCalibrationPhantom : public Object
		{
		public:
			using Self = OfflineGeoCalibrationPhantom;		///< Self
			using Pointer = std::shared_ptr<Self>;			///< Pointer to the self

			///-------------------------------------------------------------------------------------------------
			/// @brief	Create new object
			
			rgNewMacro(Self);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Class name macro

			rgClassNameMacro(OfflineGeoCalibrationPhantom);

		public:
			/// @brief	Destructor
			virtual ~OfflineGeoCalibrationPhantom();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets the number of metal beads
			///
			/// @return	An uint.

			uint size() const { return (uint)m_markers.size(); }

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets a position of bead using the given index
			///
			/// @param	idx	The Index to get.
			///
			/// @return	A reference to a const RgPoint3f.

			const RgPoint3f& get(uint idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds bead position
			///
			/// @param	val	The Value to add.

			void add(const RgPoint3f& val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets bead position
			///
			/// @param	idx	Zero-based index of the.
			/// @param	val	The value.

			void set(uint idx, const RgPoint3f& val);

			/// @brief	Clears this object to its blank/initial state
			void clear();

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets the markers
			///
			/// @return	The markers.

			const std::vector<RgPoint3f>& getMarkers() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets marker radius
			///
			/// @param	val	The value.

			void setMarkerRadius(float val);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets marker radius
			///
			/// @return	The marker radius.

			float getMarkerRadius() const;






		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this Pointer is considered equal to another
			///
			/// @param	val	The pointer to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(Pointer val) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this Self* is considered equal to another
			///
			/// @param        val	The self* to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			virtual bool equals(const Self* val) const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copies this object
			///
			/// @return	A Pointer.

			Pointer copy() const {
				Pointer newObj = New();
				newObj->copyOf(this);
				return newObj;
			}

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copy of the given value
			///
			/// @param	val	The value.

			virtual void copyOf(const Self* val);

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projected points
			/// 		Get the 3D Phantom coordinates with the projection index information of the given geometry.
			///
			/// @param	g  	A rg::rad::ThreeDGeometryPtr to process.
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The projected points.

			std::vector<RgPoint2f> getProjectedPoints(rg::rad::ThreeDGeometryPtr g, int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projected points
			/// 		Get the 3D Phantom coordinates with the projection matrix.
			///
			/// @param	pmat	The pmat.
			///
			/// @return	The projected points.

			std::vector<RgPoint2f> getProjectedPoints(const RgMatrix3x4f& pmat) const;




			std::vector<RgPoint2f> getProjectedPointsInProjectionImage(ImageInfo<2>::Pointer projInfo, rg::rad::ThreeDGeometryPtr g, int idx) const;


			std::vector<RgPoint2f> getProjectedPointsInProjectionImage(ImageInfo<2>::Pointer projInfo, const RgMatrix3x4f& pmat) const;



			float2 getMarkerSizeRangeInProjectionImage(ImageInfo<2>::Pointer projInfo, rg::rad::ThreeDGeometryPtr g);

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const 
			{
				archive(rgMakeNvp2("marker_radius", m_markerRadius));
				archive(rgMakeNvp2("marker_position", m_markers));
			}

			template <typename Archive>
			void load(Archive& archive, const uint version)
			{
				archive(rgMakeNvp2("marker_radius", m_markerRadius));
				archive(rgMakeNvp2("marker_position", m_markers));
			}


			void exportCSV(rg::String filename);
			void importCSV(rg::String filename);
		protected:

			/// @brief	Default constructor
			OfflineGeoCalibrationPhantom();

		private:
			std::vector<RgPoint3f> m_markers;
			float m_markerRadius;
		};
	}
}