

#pragma once
#include "RgProjectionGeometry.hpp"






namespace rg
{

	namespace rad
	{ 
		rgPointerDeclaration(ThreeDGeometry);
		class ThreeDGeometryImpl;

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	단일 2D 투영의 스캔 기하를 표현하는 9개 파라미터 집합입니다.
		/// 		GeometryParameter 는 한 장의 X-ray 투영 영상을 생성할 때 필요한
		/// 		기하 정보를 파라미터 형태로 저장하는 구조체입니다.
		/// 		하나의 acquisition 에는 projection 개수만큼 GeometryParameter 가 존재할 수 있으며,
		/// 		각 projection 은 서로 다른 거리, 오프셋, 회전각을 가질 수 있습니다.
		///
		/// 		이 구조체는 PMatrix, SDUV, 클래스별 내부 회전행렬 표현과 상호 변환되는
		/// 		가장 기본적인 논리 표현입니다. 따라서 단순 저장 용도뿐 아니라
		/// 		geometry round-trip 검증, 보정 결과 비교, 직렬화 전후의 정합성 확인에도 사용됩니다.
		///
		/// 		 		 Parameter				|			설명													|
		///		----------------------------------  | --------------------------------------------------------------|
		///			Source To Object Distance(mm)	| X-ray source 와 object 중심(회전 중심, isocenter) 사이 거리 |
		///			Source To Detector Distance(mm) | X-ray source 와 detector 중심 평면 사이 거리 |
		///			Projection Offset X(mm)			| source 에서 isocenter 를 지나는 중심 광선이 detector 와 만나는 위치와 detector 중심 사이의 X 방향 차이 |
		///			Projection Offset Y(mm)			| source 에서 isocenter 를 지나는 중심 광선이 detector 와 만나는 위치와 detector 중심 사이의 Y 방향 차이 |
		///			Source Offset X(mm)				| source 의 X 방향 위치 오차 또는 의도적 이동량 |
		///			Source Offset Y(mm)				| source 의 Y 방향 위치 오차 또는 의도적 이동량 |
		///			Out Of Plane angle (degree)		| gantry 회전에 수직이며 detector 평면과 평행한 축 기준의 detector 기울기 |
		///			In Plane angle (degree)			| detector 평면 법선 기준의 detector 자체 회전. 기본값은 0 |
		///			Gantry angle (degree)			| 시스템 주회전축 기준의 gantry 회전각. IEC 61217 Section 2.3 의 ϕg 에 대응 |
		///
		/// 		@note
		/// 		좌표축의 물리적 의미는 구체적인 파생 클래스
		/// 		(@ref ConebeamGeometry, @ref ConebeamGeometryIEC, @ref ConebeamGeometryISO)
		/// 		에서 채택한 convention 에 따라 달라질 수 있습니다.
		
		struct GeometryParameter
		{
			/// @brief	모든 파라미터를 0으로 초기화하는 기본 생성자입니다.
			GeometryParameter() : SID(0.0f), SDD(0.0f), ProjectionOffsetX(0.0f), ProjectionOffsetY(0.0f), SourceOffsetX(0.0f), SourceOffsetY(0.0f), OutOfPlaneAngle(0.0f), InplaneAngle(0.0f), GantryAngle(0.0f) {}

			///-------------------------------------------------------------------------------------------------
			/// @brief	9개 기하 파라미터를 한 번에 지정하는 생성자입니다.
			///
			/// @param	_SID			  	X-ray source 와 isocenter 사이 거리(mm)
			/// @param	_SDD			  	X-ray source 와 detector 사이 거리(mm)
			/// @param	_ProjectionOffsetX	detector 상의 X 방향 projection offset(mm)
			/// @param	_ProjectionOffsetY	detector 상의 Y 방향 projection offset(mm)
			/// @param	_SourceOffsetX	  	source 의 X 방향 offset(mm)
			/// @param	_SourceOffsetY	  	source 의 Y 방향 offset(mm)
			/// @param	_OutOfPlaneAngle  	out-of-plane angle(degree)
			/// @param	_InplaneAngle	  	in-plane angle(degree)
			/// @param	_GantryAngle	  	gantry angle(degree)

			GeometryParameter(
				float _SID,
				float _SDD,	
				float _ProjectionOffsetX,
				float _ProjectionOffsetY,
				float _SourceOffsetX,
				float _SourceOffsetY,
				float _OutOfPlaneAngle,
				float _InplaneAngle,
				float _GantryAngle
			): SID(_SID),SDD(_SDD),ProjectionOffsetX(_ProjectionOffsetX),ProjectionOffsetY(_ProjectionOffsetY),SourceOffsetX(_SourceOffsetX),SourceOffsetY(_SourceOffsetY),OutOfPlaneAngle(_OutOfPlaneAngle),InplaneAngle(_InplaneAngle),GantryAngle(_GantryAngle)
			{}
			float SID;				///< X-ray source 와 isocenter 사이 거리(mm)
			float SDD;				///< X-ray source 와 detector 사이 거리(mm)
			float ProjectionOffsetX;///< detector X 방향 projection offset(mm)
			float ProjectionOffsetY;///< detector Y 방향 projection offset(mm)
			float SourceOffsetX;	///< source X 방향 offset(mm)
			float SourceOffsetY;	///< source Y 방향 offset(mm)
			float OutOfPlaneAngle;	///< detector 의 out-of-plane 회전각(degree)
			float InplaneAngle;		///< detector 의 in-plane 회전각(degree)
			float GantryAngle;		///< 시스템 주회전축 기준 gantry 회전각(degree)
		};



		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	source, detector center, detector basis(U,V)로 투영 기하를 직접 표현하는 구조체입니다.
		/// 		SDUV 는 각도 기반 파라미터 분해를 거치지 않고도 투영 기하를 다룰 수 있는
		/// 		직접적인 공간 표현입니다.
		/// 		여기서
		/// 		- sourcePosition 은 X-ray source 위치,
		/// 		- detectorPosition 은 detector 중심 위치,
		/// 		- detDirectionU 는 detector 가로축 방향,
		/// 		- detDirectionV 는 detector 세로축 방향
		/// 		을 의미합니다.
		///
		/// 		디버깅이나 검증 관점에서는 PMatrix 와 GeometryParameter 사이를 연결하는
		/// 		중간 표현으로 특히 유용합니다.
		struct SDUV
		{
			SDUV() {};
			SDUV(const RgPoint3f& _sourcePosition, const RgPoint3f& _detectorPosition, const RgVec3f& _detDirectionU, const RgVec3f& _detDirectionV)
				: sourcePosition(_sourcePosition), detectorPosition(_detectorPosition), detDirectionU(_detDirectionU), detDirectionV(_detDirectionV) {
			}

			///-------------------------------------------------------------------------------------------------
			/// @brief	현재 SDUV 표현을 3x4 projection matrix 로 변환합니다.
			/// 		내부적으로 detector basis 를 직교 정규화한 뒤,
			/// 		source 와 detector plane 으로부터 투영행렬을 구성합니다.
			/// 		입력 벡터가 완전한 직교 단위벡터가 아니더라도 부동소수점 오차 범위 내에서는
			/// 		안정적인 PMatrix 를 얻을 수 있도록 설계되었습니다.
			///
			/// @return	현재 SDUV 와 동등한 의미를 갖는 3x4 projection matrix
			RIGELRAD_API RgMatrix3x4f toProjectionMatrix() const;

			RgPoint3f sourcePosition;	///< world 좌표계 기준 source 위치
			RgPoint3f detectorPosition;	///< world 좌표계 기준 detector 중심 위치
			RgVec3f detDirectionU;		///< detector 의 가로축 방향 벡터
			RgVec3f detDirectionV;		///< detector 의 세로축 방향 벡터
		};



		RIGELRAD_API bool operator==(const rg::rad::GeometryParameter& lhs, const rg::rad::GeometryParameter& rhs);
		RIGELRAD_API bool operator!=(const rg::rad::GeometryParameter& lhs, const rg::rad::GeometryParameter& rhs);
		RIGELRAD_API std::ostream & operator<<(std::ostream & os, const rg::rad::GeometryParameter& val);
		RIGELRAD_API std::wostream & operator<<(std::wostream & os, const rg::rad::GeometryParameter& val);
		RIGELRAD_API std::ostream& operator<<(std::ostream& os, const rg::rad::SDUV& val);
		RIGELRAD_API std::wostream& operator<<(std::wostream& os, const rg::rad::SDUV& val);

		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadFunction
		/// @brief	Abs difference of two Geometry Parameter (internal use)
		///
		/// @param	p1	The first GeometryParameter.
		/// @param	p2	The second GeometryParameter.
		///
		/// @return	A GeometryParameter.

		RIGELRAD_API GeometryParameter absDiff(const GeometryParameter& p1, const GeometryParameter& p2);



		
		///-------------------------------------------------------------------------------------------------
		/// @ingroup RadClass
		/// @brief	3차원 투영 기하를 위한 공통 인터페이스입니다.
		/// 		ThreeDGeometry 는 cone-beam 계열 스캔 기하를 추상화한 기반 클래스입니다.
		/// 		각 projection 에 대해
		/// 		- 거리 기반 파라미터 표현(@ref GeometryParameter),
		/// 		- 직접 공간 표현(@ref SDUV),
		/// 		- 투영행렬 표현(3x4 PMatrix)
		/// 		사이의 변환과 접근 기능을 제공합니다.
		///
		/// 		구체적인 좌표계 convention 은 파생 클래스가 결정합니다.
		/// 		예를 들어 @ref ConebeamGeometry 는 legacy DICOM 기반 convention,
		/// 		@ref ConebeamGeometryIEC 는 IEC 61217 기반 convention,
		/// 		@ref ConebeamGeometryISO 는 ISO / VDI-VDE 2630 기반 convention 을 사용합니다.
		///
		/// 		재구성, 전방투영, 기하 보정, 장치 교정 결과 비교 등에서
		/// 		일관된 geometry 접근점을 제공하는 것이 이 클래스의 주된 목적입니다.
		class RIGELRAD_API ThreeDGeometry : public ProjectionGeometry<3>
		{
		public:
			using Self = ThreeDGeometry;
			using Pointer = std::shared_ptr<Self>;

			///-------------------------------------------------------------------------------------------------
			/// @brief	class name macro
			rgClassNameMacro(ThreeDGeometry);

		public:
			/// @brief	Destructor
			virtual ~ThreeDGeometry();

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	News the given type
			///
			/// @param	type	The type.
			///
			/// @return	A ThreeDGeometryPtr.

			static ThreeDGeometryPtr New(GeometryTypeConstants type);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Creates the new
			///
			/// @return	The new new.

			virtual ThreeDGeometryPtr createNew() const = 0;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Copies the base
			///
			/// @return	A ThreeDGeometryPtr.

			virtual ThreeDGeometryPtr copyBase() const = 0;

			/// @brief	Clears this object to its blank/initial state
			void clear();

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets the type
			///
			/// @return	The type.

			GeometryTypeConstants getType() const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets a SID
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The SID.

			float	getSID(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets a sdd
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The sdd.

			float	getSDD(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source offset x coordinate
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The source offset x coordinate.

			float	getSourceOffsetX(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source offset y coordinate
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The source offset y coordinate.

			float	getSourceOffsetY(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projection offset x coordinate
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The projection offset x coordinate.

			float	getProjectionOffsetX(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projection offset y coordinate
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The projection offset y coordinate.

			float	getProjectionOffsetY(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The gantry angle.

			float	getGantryAngle(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets in plane angle
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The in plane angle.

			float	getInPlaneAngle(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets out of plane angle
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The out of plane angle.

			float	getOutOfPlaneAngle(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source angle
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The source angle.

			float	getSourceAngle(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angle in radian
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The gantry angle in radian.

			float	getGantryAngleInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets in plane angle in radian
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The in plane angle in radian.

			float	getInPlaneAngleInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets out of plane angle in radian
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The out of plane angle in radian.

			float	getOutOfPlaneAngleInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source angle in radian
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The source angle in radian.

			float	getSourceAngleInRadian(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets geometry parameter
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The geometry parameter.

			GeometryParameter getGeometryParameter(int idx) const;


			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets angular gaps for Conebeam
			/// 		Calculates and returns the angle difference of each Projection from the geometry object. 
			/// 		After that, when performing FDKWeight, the angle gap for the projection to be processed must be passed as a factor.
			///
			/// @return	The angular gaps.
			std::vector<float> getAngularGaps() const;



			std::vector<float> getAngularWeights(bool equiWeights = false) const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets SID
			///
			/// @return	The SID vector

			const std::vector<float>&	getSIDs() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets SDD
			///
			/// @return	The SDD vector

			const std::vector<float>&	getSDDs() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projection offsets x coordinate
			///
			/// @return	The projection offsets x coordinate.

			const std::vector<float>&	getProjectionOffsetsX() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets projection offsets y coordinate
			///
			/// @return	The projection offsets y coordinate.

			const std::vector<float>&	getProjectionOffsetsY() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source offsets x coordinate
			///
			/// @return	The source offsets x coordinate.

			const std::vector<float>&	getSourceOffsetsX() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source offsets y coordinate
			///
			/// @return	The source offsets y coordinate.

			const std::vector<float>&	getSourceOffsetsY() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source angles
			///
			/// @return	The source angles.

			const std::vector<float>&	getSourceAngles() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angles
			///
			/// @return	The gantry angles.

			const std::vector<float>&	getGantryAngles() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets gantry angles in degree
			///
			/// @return	The gantry angles.

			std::vector<float> getGantryAnglesInDegree() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets in plane angles
			///
			/// @return	The in plane angles.

			const std::vector<float>&	getInPlaneAngles() const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets out of plane angles
			///
			/// @return	The out of plane angles.

			const std::vector<float>&	getOutOfPlaneAngles() const;

		public:

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets source position of ith projection
			///
			/// @param	i	Zero-based index of the.
			///
			/// @return	The source position.

			RgPoint3f getSourcePosition(int i) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets detector position of ith projection
			///
			/// @param	i	Zero-based index of the.
			///
			/// @return	The detector(center) position.

			RgPoint3f getDetectorPosition(int i) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets detector u-vector of ith projection
			///
			/// @param	i	Zero-based index of the.
			///
			/// @return	The detector u-vector.

			RgVec3f getDetectorVectorU(int i) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets detector v-vector of ith projection
			///
			/// @param	i	Zero-based index of the.
			///
			/// @return	The detector v-vector.

			RgVec3f getDetectorVectorV(int i) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets rotation matrix of ith projection
			/// 		
			/// 		MR=⎛⎝⎜⎜⎜cos(−InPlaneAngle)sin(−InPlaneAngle)00−sin(−InPlaneAngle)cos(−InPlaneAngle)0000100001⎞⎠⎟⎟⎟×⎛⎝⎜⎜⎜10000cos(−OutOfPlaneAngle)sin(−OutOfPlaneAngle)00−sin(−OutOfPlaneAngle)cos(−OutOfPlaneAngle)00001⎞⎠⎟⎟⎟×⎛⎝⎜⎜⎜cos(−GantryAngle)0−sin(−GantryAngle)00100sin(−GantryAngle)0cos(−GantryAngle)00001⎞⎠⎟⎟⎟
			///
			/// @param	idx	Zero-based index of the.
			///
			/// @return	The rotation matrix.

			RgMatrix3x3f getRotationMatrix(int idx) const;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Gets P-matrix
			///
			/// @param	param	The parameter.
			///
			/// @return	The p matrix.

			virtual RgMatrix3x4f getPMatrix(const GeometryParameter& param) const = 0;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	PMat	The matrix.
			///
			/// @return	True if it succeeds, false if it fails.

			virtual bool addProjection(const RgMatrix3x4f& PMat) = 0;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Adds a projection
			///
			/// @param	param	The parameter.

			virtual void addProjection(const GeometryParameter& param) = 0;




			/**
			 * @brief Add a projection geometry to the 3D circular system.
			 *
			 * This function defines a single projection in the reconstruction geometry
			 * using the given source position, detector center, and detector orientation.
			 *
			 * The detector orientation is specified by two orthonormal vectors (U and V),
			 * representing the row (horizontal) and column (vertical) directions of the
			 * detector plane. The detector plane normal is computed as the cross product
			 * of these vectors. Based on these inputs, the function extracts the
			 * corresponding Euler angles, source-to-isocenter distance
			 * (SID), source-to-detector distance (SDD), and in-plane offsets of both
			 * the source and detector relative to the isocenter. These parameters are
			 * then stored in the internal geometry representation.
			 *
			 * @param sourcePoint      The 3D coordinates of the X-ray source position
			 *                         (in world coordinate system, relative to isocenter).
			 * @param detectorCenter   The 3D coordinates of the detector center position
			 *                         (including any projection offset, relative to isocenter).
			 * @param detVecU          Unit vector along the detector's row (U) direction.
			 * @param detVecV          Unit vector along the detector's column (V) direction.
			 *
			 * @return true if the projection was successfully added, false if input vectors
			 *         are not orthogonal or if Euler angle extraction fails.
			 *
			 * @note
			 * - `detVecU` and `detVecV` must be orthogonal and normalized; otherwise the
			 *   function may return false.
			 * - The detector plane normal is automatically computed as
			 *   \f$ \mathbf{n} = \mathbf{detVecU} \times \mathbf{detVecV} \f$.
			 * - Internally, Euler angles are inverted to match RTK's geometry convention.
			 */
			virtual bool addProjection(const SDUV& sduv) = 0;


			virtual SDUV getSDUV(int idx) const = 0;



		public:
			///-------------------------------------------------------------------------------------------------
			/// @brief	Tests if this ThreeDGeometryPtr is considered equal to another
			///
			/// @param	val	The ThreeDGeometry geometry pointer to compare to this object.
			///
			/// @return	True if the objects are considered equal, false if they are not.

			virtual bool equalBase(ThreeDGeometry* val) const;
			
		protected:

			void printSelf(std::wostream& os, Indent indent) const override;

			///-------------------------------------------------------------------------------------------------
			/// @brief	Constructor
			///
			/// @param	type	The type.

			ThreeDGeometry(GeometryTypeConstants type);

			///-------------------------------------------------------------------------------------------------
			/// @brief	Sets an implementation
			///
			/// @param        impl	The implementation.

			void setImpl(ThreeDGeometryImpl* impl) { m_impl = impl; }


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

		public:
			ThreeDGeometryImpl* m_impl;
			const GeometryTypeConstants m_type;
		};		
	}
}



