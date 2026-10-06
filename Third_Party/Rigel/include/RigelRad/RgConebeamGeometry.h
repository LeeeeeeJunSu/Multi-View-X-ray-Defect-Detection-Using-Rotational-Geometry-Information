#pragma once
#include "RgThreeDGeometry.h"



namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(ConebeamGeometry);
		class ConebeamGeometryImpl;


		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	Legacy DICOM 기반 cone-beam CT 기하를 표현하는 클래스입니다.
		/// 		ConebeamGeometry 는 Rigel 에서 오래전부터 사용해온 기본 cone-beam geometry 구현체입니다.
		/// 		한 projection 은 9개의 기하 파라미터로 표현되며, projection 마다 서로 다른 값이 저장될 수 있습니다.
		///
		/// 		이 클래스는 다음 표현들을 상호 변환하고 저장합니다.
		/// 		- @ref GeometryParameter
		/// 		- @ref SDUV
		/// 		- 3x4 projection matrix
		///
		/// 		좌표계 해석은 legacy DICOM 기반 convention 을 따르며,
		/// 		동일한 물리 geometry 라도 @ref ConebeamGeometryIEC 또는 @ref ConebeamGeometryISO 와는
		/// 		각 축의 의미와 각도 부호가 다를 수 있습니다.
		///
		/// 		 Parameter						| 설명													|
		///		------------------------------------|---------------------------------------------------------------|
		///			Source to object Distance(mm)	| X-ray source 와 회전 중심(isocenter) 사이 거리 |
		///			Source to detector Distance(mm) | X-ray source 와 detector 사이 거리 |
		///			Projection offset X(mm)			| 중심 광선이 detector 와 만나는 점과 detector 중심 사이의 X 방향 차이 |
		///			Projection offset Y(mm)			| 중심 광선이 detector 와 만나는 점과 detector 중심 사이의 Y 방향 차이 |
		///			Source offset X(mm)				| source 의 X 방향 offset |
		///			Source offset Y(mm)				| source 의 Y 방향 offset |
		///			Gantry Axis X(degree)			| X 축 기준 회전, Out Of Plane angle 에 대응 |
		///			Gantry Axis Y(degree)			| Y 축 기준 회전, In Plane angle 에 대응 |
		///			Gantry Axis Z(degree)			| Z 축 기준 회전, Gantry angle 에 대응 |
		///
		/// 		@note
		/// 		문서와 테스트에서는 종종 이 클래스를 "Legacy" 또는 "DicomBasedCoord" geometry 로 지칭합니다.
		///
		///	@image html "RgConebeamGeometryParameter.png"
		/// @image latex "RgConebeamGeometryParameter.png" width=0.9\textwidth
		///

		class RIGELRAD_API ConebeamGeometry : public ThreeDGeometry
		{
		public:
			using Self = ConebeamGeometry;
			using SuperClass = ThreeDGeometry;
			rgNewMacro(ConebeamGeometry);
			rgClassNameMacro(ConebeamGeometry);

		public:
			virtual ~ConebeamGeometry();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates the new ConebeamGeometry object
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
			/// @return	A ConebeamGeometryPtr.

			ConebeamGeometryPtr copy() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this ConebeamGeometryPtr is considered equal to another
			///
			/// @param	val	The conebeam geometry pointer to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometryPtr val) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this ConebeamGeometry* is considered equal to another
			///
			/// @param        val	The conebeam geometry* to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometry* val) const;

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



			///-------------------------------------------------------------------------------------------------
			/// @brief	SDUV 표현으로부터 projection 하나를 추가합니다.
			/// 		source 위치, detector 중심 위치, detector 의 두 기저 벡터로부터
			/// 		내부 9-parameter 표현을 복원하여 geometry 에 저장합니다.
			/// 		입력 SDUV 는 현재 클래스의 legacy DICOM 기반 좌표계 convention 과
			/// 		일치해야 합니다.
			///
			/// @param	sduv	추가할 projection 의 SDUV 표현
			/// @return	성공하면 true, 입력이 유효하지 않거나 분해에 실패하면 false
			bool addProjection(const SDUV& sduv) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	저장된 projection 을 SDUV 표현으로 반환합니다.
			/// @param	idx	projection index
			/// @return	지정한 projection 의 source, detector center, detector basis
			SDUV getSDUV(int idx) const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	주어진 GeometryParameter 를 SDUV 로 직접 변환합니다.
			/// 		내부 저장 없이 순수 변환만 수행하므로 검증 및 디버깅에 유용합니다.
			/// @param	gp	변환할 geometry parameter
			/// @return	입력 파라미터와 동등한 SDUV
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
			ConebeamGeometry();

		public:
			std::unique_ptr<ConebeamGeometryImpl> m_impl;
		};
	}
}

rgRegisterSerializableClass(rg::rad::ConebeamGeometry, rg::rad::ThreeDGeometry, 0);

