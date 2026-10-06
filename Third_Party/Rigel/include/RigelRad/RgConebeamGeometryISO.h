#pragma once
#include "RgThreeDGeometry.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ConebeamGeometryISO);
		class ConebeamGeometryISOImpl;


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	ISO / VDI-VDE 2630 기반 cone-beam CT 기하를 표현하는 클래스입니다.
		/// 		ConebeamGeometryISO 는 산업용 CT 및 metrology 환경에서 많이 사용하는
		/// 		ISO / VDI-VDE 2630 계열 좌표계 해석을 따릅니다.
		/// 		초기 구현은 legacy geometry 로부터 파생되었지만,
		/// 		현재는 ISO convention 에 맞는 PMatrix, SDUV, GeometryParameter 변환을
		/// 		독립적으로 제공하는 것을 목표로 합니다.
		///
		/// 		각 projection 에 대해 9개 파라미터를 저장하며,
		/// 		이 값은 PMatrix 및 SDUV 와 상호 변환 가능합니다.
		///
		/// 		 Parameter						| 설명													|
		///		------------------------------------|---------------------------------------------------------------|
		///			Source to object Distance(mm)	| source 와 isocenter 사이 거리 |
		///			Source to detector Distance(mm) | source 와 detector 사이 거리 |
		///			Projection offset X(mm)			| detector X 방향 projection offset |
		///			Projection offset Y(mm)			| detector Y 방향 projection offset |
		///			Source offset X(mm)				| source X 방향 offset |
		///			Source offset Y(mm)				| source Y 방향 offset |
		///			Gantry Axis X(degree)			| X 축 기준 회전, Out Of Plane angle 에 대응 |
		///			Gantry Axis Y(degree)			| Y 축 기준 회전, In Plane angle 에 대응 |
		///			Gantry Axis Z(degree)			| Z 축 기준 회전, Gantry angle 에 대응 |
		///
		/// 		@note
		/// 		동일한 물리 배치라도 @ref ConebeamGeometry 나 @ref ConebeamGeometryIEC 와
		/// 		축 permutation 및 부호 convention 이 다를 수 있습니다.
		/// 		따라서 PMatrix, SDUV, GeometryParameter 를 직접 비교할 때는
		/// 		반드시 클래스별 convention 을 고려해야 합니다.
		///
		///	@image html "RgVDIConebeamGeometryParameter.png"
		/// @image latex "RgVDIConebeamGeometryParameter.png" width=0.8\textwidth

		class RIGELRAD_API ConebeamGeometryISO : public ThreeDGeometry
		{
		public:
			using Self = ConebeamGeometryISO;
			using SuperClass = ThreeDGeometry;
			rgNewMacro(ConebeamGeometryISO);
			rgClassNameMacro(ConebeamGeometryISO);

		public:
			virtual ~ConebeamGeometryISO();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates the new VDIConebeamGeometry object
			///
			/// @return	The new new.

			ThreeDGeometryPtr createNew() const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copies the base
			///
			/// @return	A ThreeDGeometryPtr.

			ThreeDGeometryPtr copyBase() const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copies this object
			///
			/// @return	A ConebeamGeometryISOPtr.

			ConebeamGeometryISOPtr copy() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this ConebeamGeometryISOPtr is considered equal to another
			///
			/// @param	val	The conebeam geometry pointer to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometryISOPtr val) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this VDIConebeamGeometry* is considered equal to another
			///
			/// @param        val	The conebeam geometry* to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometryISO* val) const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	sid			 	The SID.(mm)
			/// @param	sdd			 	The sdd.(mm)
			/// @param	gantryAngleX 	The gantry angle x .(degree)
			/// @param	gantryAngleY 	The gantry angle y .(degree)
			/// @param	gantryAngleZ 	The gantry angle z .(degree)
			/// @param	projOffsetX  	(Optional) The project offset x .(mm)
			/// @param	projOffsetY  	(Optional) The project offset y .(mm)
			/// @param	sourceOffsetX	(Optional) Source offset x .(mm)
			/// @param	sourceOffsetY	(Optional) Source offset y .(mm)

			void addProjection(const float sid, const float sdd, const
				float gantryAngleX, float gantryAngleY, float gantryAngleZ,
				const float projOffsetX = 0.0f, const float projOffsetY = 0.0f,
				const float sourceOffsetX = 0.0f, const float sourceOffsetY = 0.0f);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection in radians
			///
			/// @param	sid			 	The SID.(mm)
			/// @param	sdd			 	The sdd.(mm)
			/// @param	gantryAngleX 	The gantry angle x .(radian)
			/// @param	gantryAngleY 	The gantry angle y .(radian)
			/// @param	gantryAngleZ 	The gantry angle z .(radian)
			/// @param	projOffsetX  	(Optional) The project offset x .(mm)
			/// @param	projOffsetY  	(Optional) The project offset y .(mm)
			/// @param	sourceOffsetX	(Optional) Source offset x .(mm)
			/// @param	sourceOffsetY	(Optional) Source offset y .(mm)

			void addProjectionInRadians(const float sid, const float sdd, const
				float gantryAngleX, float gantryAngleY, float gantryAngleZ,
				const float projOffsetX = 0.0f, const float projOffsetY = 0.0f,
				const float sourceOffsetX = 0.0f, const float sourceOffsetY = 0.0f);



			//bool addProjection(
			//	const RgPoint3f& sourcePoint,
			//	const RgPoint3f& detectorCenter,
			//	const RgVec3f& detVecU,
			//	const RgVec3f& detVecV) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	SDUV 표현으로부터 ISO convention projection 을 추가합니다.
			/// 		입력 SDUV 는 ISO / VDI-VDE 2630 좌표계 기준으로 해석되며,
			/// 		내부 9개 geometry parameter 로 분해되어 저장됩니다.
			/// @param	sduv	추가할 projection 의 SDUV
			/// @return	성공하면 true, 실패하면 false
			bool addProjection(const SDUV& sduv) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	저장된 projection 을 ISO convention 의 SDUV 로 반환합니다.
			SDUV getSDUV(int idx) const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	입력 GeometryParameter 를 ISO convention 의 SDUV 로 직접 변환합니다.
			SDUV getSDUV(const GeometryParameter& gp) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	PMat	The 3x4 projection matrix.
			/// 				9 parameters are expressed as one projection matrix.
			///
			/// @return	True if it succeeds, false if it fails.

			bool addProjection(const RgMatrix3x4f& PMat) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	param	The geometry parameter.

			void addProjection(const GeometryParameter& param) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets 3x4 projection matrix
			///
			/// @param	param	The parameter.
			///
			/// @return	The p matrix.

			RgMatrix3x4f getPMatrix(const GeometryParameter& param) const override;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle x in degree
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle x .

			float	getGantryAngleX(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle y in degree 
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle y .

			float	getGantryAngleY(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle z in degree
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle z .

			float	getGantryAngleZ(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle x  in radian
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle x  in radian.

			float	getGantryAngleXInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle y  in radian
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle y  in radian.

			float	getGantryAngleYInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle z  in radian
			///
			/// @param	idx	Zero-based index of the projection.
			///
			/// @return	The gantry angle z  in radian.

			float	getGantryAngleZInRadian(int idx) const;



		protected:
			friend class cereal::access;
			///-------------------------------------------------------------------------------------------------
			/// @brief	support serialization
			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	support serialization
			template <typename Archive>
			void load(Archive& archive, const uint version);


		protected:
			/// @brief	Default constructor
			ConebeamGeometryISO();

		public:
			std::unique_ptr<ConebeamGeometryISOImpl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::rad::ConebeamGeometryISO, rg::rad::ThreeDGeometry, 0);

