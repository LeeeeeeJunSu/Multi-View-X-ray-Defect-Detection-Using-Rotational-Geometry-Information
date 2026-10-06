#pragma once
#include "RgThreeDGeometry.h"




namespace rg
{
	namespace rad
	{

		rgPointerDeclaration(ConebeamGeometryIEC);
		class ConebeamGeometryIECImpl;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	IEC 61217 좌표계 기반 cone-beam CT 기하를 표현하는 클래스입니다.
		/// 		ConebeamGeometryIEC 는 의료영상 및 방사선 치료 분야에서 널리 사용되는
		/// 		IEC 61217 convention 을 기준으로 geometry 를 저장하고 해석합니다.
		/// 		동일한 물리 배치를 표현하더라도 legacy DICOM 기반인
		/// 		@ref ConebeamGeometry 와는 축 방향, 회전 순서, 오프셋 해석이 다를 수 있습니다.
		///
		/// 		각 projection 은 9개의 파라미터로 표현되며, 이 값들은 PMatrix 와 SDUV 로 상호 변환 가능합니다.
		///
		/// 		Parameter						|			설명													|
		///		------------------------------------|-----------------------------------------------------------------------|
		///			Source to object Distance(mm)	| source 와 isocenter 사이 거리 |
		///			Source to detector Distance(mm) | source 와 detector 사이 거리 |
		///			Projection offset X(mm)			| detector X 방향 projection offset |
		///			Projection offset Y(mm)			| detector Y 방향 projection offset |
		///			Source offset X(mm)				| source X 방향 offset |
		///			Source offset Y(mm)				| source Y 방향 offset |
		///			Out Of Plane angle (degree)		| detector 의 out-of-plane 기울기 |
		///			In Plane angle (degree)			| detector 의 in-plane 회전 |
		///			Gantry angle (degree)			| IEC 61217 기준 gantry 회전각 |
		///
		///	@image html "RgIECConebeamGeometryParameter.png"
		/// @image latex "RgIECConebeamGeometryParameter.png" width=0.8\textwidth

		class RIGELRAD_API ConebeamGeometryIEC : public ThreeDGeometry
		{
		public:
			using Self = ConebeamGeometryIEC;

			using SuperClass = ThreeDGeometry;

			///-------------------------------------------------------------------------------------------------
			/// @brief	new macro
			rgNewMacro(ConebeamGeometryIEC);

			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(ConebeamGeometryIEC);

		public:
			/// @brief	Destructor
			virtual ~ConebeamGeometryIEC();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates the new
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
			/// @return	An ConebeamGeometryIECPtr.

			ConebeamGeometryIECPtr copy() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this ConebeamGeometryIECPtr is considered equal to another
			///
			/// @param	val	The iec conebeam geometry pointer to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometryIECPtr val) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this IECConebeamGeometry* is considered equal to another
			///
			/// @param        val	The iec conebeam geometry* to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			bool equals(ConebeamGeometryIEC* val) const;




		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets p matrix
			///
			/// @param	param	The parameter.
			///
			/// @return	The p matrix.

			RgMatrix3x4f getPMatrix(const GeometryParameter& param) const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	sid			   	The SID.
			/// @param	sdd			   	The sdd.
			/// @param	gantryAngle	   	The gantry angle.
			/// @param	projOffsetX	   	(Optional) The project offset x coordinate.
			/// @param	projOffsetY	   	(Optional) The project offset y coordinate.
			/// @param	outOfPlaneAngle	(Optional) The out of plane angle.
			/// @param	inPlaneAngle   	(Optional) The in plane angle.
			/// @param	sourceOffsetX  	(Optional) Source offset x coordinate.
			/// @param	sourceOffsetY  	(Optional) Source offset y coordinate.
			///
			/// @return	True if it succeeds, false if it fails.

			bool addProjection(
				const float sid,
				const float sdd,
				const float gantryAngle,
				const float projOffsetX = 0.0f,
				const float projOffsetY = 0.0f,
				const float outOfPlaneAngle = 0.0f,
				const float inPlaneAngle = 0.0f,
				const float sourceOffsetX = 0.0f,
				const float sourceOffsetY = 0.0f);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection in radians
			///
			/// @param	sid			   	The SID.
			/// @param	sdd			   	The sdd.
			/// @param	gantryAngle	   	The gantry angle.
			/// @param	projOffsetX	   	(Optional) The project offset x coordinate.
			/// @param	projOffsetY	   	(Optional) The project offset y coordinate.
			/// @param	outOfPlaneAngle	(Optional) The out of plane angle.
			/// @param	inPlaneAngle   	(Optional) The in plane angle.
			/// @param	sourceOffsetX  	(Optional) Source offset x coordinate.
			/// @param	sourceOffsetY  	(Optional) Source offset y coordinate.
			///
			/// @return	True if it succeeds, false if it fails.

			bool addProjectionInRadians(
				const float sid,
				const float sdd,
				const float gantryAngle,
				const float projOffsetX = 0.0f,
				const float projOffsetY = 0.0f,
				const float outOfPlaneAngle = 0.0f,
				const float inPlaneAngle = 0.0f,
				const float sourceOffsetX = 0.0f,
				const float sourceOffsetY = 0.0f);

			///-------------------------------------------------------------------------------------------------
			/// @brief	SDUV 표현으로부터 IEC geometry projection 을 추가합니다.
			/// 		입력된 source 위치, detector 중심, detector U/V 방향벡터를
			/// 		IEC convention 에 맞는 내부 9-parameter 표현으로 분해하여 저장합니다.
			/// @param	sduv	추가할 projection 의 SDUV
			/// @return	성공하면 true, 실패하면 false
			bool addProjection(const SDUV& sduv) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	저장된 projection 을 IEC convention 의 SDUV 로 변환합니다.
			SDUV getSDUV(int idx) const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	입력 GeometryParameter 를 IEC convention 의 SDUV 로 직접 변환합니다.
			SDUV getSDUV(const GeometryParameter& gp) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	PMatrix	The matrix.
			///
			/// @return	True if it succeeds, false if it fails.

			bool addProjection(const RgMatrix3x4f& PMatrix) override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	param	The parameter.

			void addProjection(const GeometryParameter& param) override;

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

		private:
			/// @brief	Default constructor
			ConebeamGeometryIEC();

		public:
			std::unique_ptr<ConebeamGeometryIECImpl> m_impl;
		};


		// legacy 호환을 위해 남겨둠.
		using IECConebeamGeometry = ConebeamGeometryIEC;
		using IECConebeamGeometryPtr = ConebeamGeometryIECPtr;
	}
}


rgRegisterSerializableClass(rg::rad::ConebeamGeometryIEC, rg::rad::ThreeDGeometry, 0);
