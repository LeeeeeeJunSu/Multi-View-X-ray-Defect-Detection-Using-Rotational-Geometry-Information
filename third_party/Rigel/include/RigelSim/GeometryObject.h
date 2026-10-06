#pragma once



class Geant4GeometryObject;

// 전방선언 (visitor 인터페이스용). G4 타입은 노출하지 않는다(공개 헤더 G4-free 유지).
class GeometryBox;
class GeometryCylinder;
class GeometryPatientTable;
class GeometryBeamStopArray;
class GeometrySphere;
class GeometryCone;
class GeometryEllipsoid;
class GeometryGroup;
class GeometryCsg;

// 형상별 정밀 빌드(예: Geant4 solid 생성)를 위한 visitor 인터페이스.
// 새 형상 추가 시 visit() 순수가상을 늘리면 모든 구현체가 컴파일 타임에 강제된다.
class RIGELSIM_API IGeometryVisitor
{
public:
	virtual ~IGeometryVisitor() = default;
	virtual void visit(GeometryBox&) = 0;
	virtual void visit(GeometryCylinder&) = 0;
	virtual void visit(GeometryPatientTable&) = 0;
	virtual void visit(GeometryBeamStopArray&) = 0;
	virtual void visit(GeometrySphere&) = 0;
	virtual void visit(GeometryCone&) = 0;
	virtual void visit(GeometryEllipsoid&) = 0;
	virtual void visit(GeometryGroup&) = 0;
	virtual void visit(GeometryCsg&) = 0;
};


class RIGELSIM_API GeometryObject : public rg::Object
{
public:
	using Self = GeometryObject;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryObject);

public:
	GeometryObject(const rg::String& name);
	virtual ~GeometryObject();

public:
	GeometryObject(const GeometryObject& rhs) = delete;
	GeometryObject& operator=(const GeometryObject& rhs) = delete;

public:
	void setTranslation(const RgVec3f& pos);
	RgVec3f getTranslation() const;

	void setRotation(const RgVec3f& rot);
	RgVec3f getRotation() const;

	void setMaterial(const rg::String& name);
	const rg::String& getMaterial() const;

	void setColor(const rg::rgba& c);
	rg::rgba getColor() const;

	// ---------------- self-describing 기하 인터페이스 ----------------
	// 엔진 무관(복셀라이저 등)으로 형상을 샘플링하기 위한 계약.
	// 좌표는 로컬 프레임(회전/평행이동 제거 후) 기준이다.

	// 로컬 프레임 원점대칭 AABB 반경(bbox 산정용, 보수적).
	virtual rg::double3 localHalfExtents() const = 0;

	// 로컬점 → 재질 슬롯 인덱스(materialSlots() 인덱스). 외부이면 -1(미기록, 하위 보존).
	virtual int sampleLocal(const rg::double3& pLocal) const = 0;

	// 이 객체가 사용하는 재질명(슬롯 순). sampleLocal 반환값이 이 벡터의 인덱스.
	virtual std::vector<rg::String> materialSlots() const = 0;

	// 형상별 정밀 빌드 visitor 수용(예: Geant4 solid 생성).
	virtual void accept(IGeometryVisitor& visitor) = 0;

protected:
	rg::String m_materialName;
	RgVec3f m_translation;
	RgVec3f m_rotation;
	rg::rgba m_colorRGBA = rg::rgba(255, 255, 255, 255);
};





class RIGELSIM_API GeometryBox : public GeometryObject
{
public:
	using Self = GeometryBox;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryBox);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryBox(const rg::String& name) : GeometryObject(name) {};
	virtual ~GeometryBox() {}
	GeometryBox(const GeometryBox& rhs) = delete;
	GeometryBox& operator=(const GeometryBox& rhs) = delete;

public:
	void setSize_mm(double rx, double ry, double rz) {
		m_sizeX_mm = rx;
		m_sizeY_mm = ry;
		m_SizeZ_mm = rz;
	}
	
	void setSizeX_mm(double r) { m_sizeX_mm = r; }
	double getSizeX_mm() const { return m_sizeX_mm; }

	void setSizeY_mm(double r) { m_sizeY_mm = r; }
	double getSizeY_mm() const { return m_sizeY_mm; }

	void setSizeZ_mm(double h) { m_SizeZ_mm = h; }
	double getSizeZ_mm() const { return m_SizeZ_mm; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double m_sizeX_mm = 1.0;
	double m_sizeY_mm = 1.0;
	double m_SizeZ_mm = 1.0;
};








class RIGELSIM_API GeometryCylinder : public GeometryObject
{
public:
	using Self = GeometryCylinder;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryCylinder);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryCylinder(const rg::String& name) : GeometryObject(name) {};
	virtual ~GeometryCylinder() {}
	GeometryCylinder(const GeometryCylinder& rhs) = delete;
	GeometryCylinder& operator=(const GeometryCylinder& rhs) = delete;

public:
	void setRadius_mm(double r) { m_radius_mm = r; }
	double getRadius_mm() const { return m_radius_mm; }

	void setWallThickness_mm(double r) { m_wallThickness_mm = r; }
	double getWallThickness_mm() const { return m_wallThickness_mm; }

	void setHeight_mm(double h) { m_height_mm = h; }
	double getHeight_mm() const { return m_height_mm; }

	void setWallMaterial(const rg::String& name) { m_wallMaterial = name; }
	const rg::String& getWallMaterial() const { return m_wallMaterial; }

	void setWallColor(const rg::rgba& c) { m_wallColorRGBA = c; }
	rg::rgba getWallColor() const { return m_wallColorRGBA; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double m_radius_mm = 0.0;
	double m_wallThickness_mm = 1.0;
	double m_height_mm = 1.0;
	rg::String m_wallMaterial;
	rg::rgba m_wallColorRGBA = rg::rgba(255, 255, 255, 255);
};





class RIGELSIM_API GeometryPatientTable : public GeometryObject
{
public:
	using Self = GeometryPatientTable;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryPatientTable);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryPatientTable(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometryPatientTable() {}
	GeometryPatientTable(const GeometryPatientTable& rhs) = delete;
	GeometryPatientTable& operator=(const GeometryPatientTable& rhs) = delete;

public:
	void setTableLength_mm(double l) { fTableLength = l; }
	double getTableLength_mm() const { return fTableLength; }
	void setTableWidth_mm(double w) { fTableWidth = w; }
	double getTableWidth_mm() const { return fTableWidth; }
	void setTableThickness_mm(double t) { fTableThickness = t; }
	double getTableThickness_mm() const { return fTableThickness; }
	void setCurvature(double c) { fCurvature = c; }
	double getCurvature() const { return fCurvature; } // 1 : Circle, < 1 : flatter
	double getSurfacePositionAtCenter() const;

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double fTableLength = 300;
	double fTableWidth = 250;
	double fTableThickness = 30;
	double fCurvature = 0.9;	// 1 : Circle, < 1 : flatter
};


rgPointerDeclaration(GeometryBeamStopArray);
class RIGELSIM_API GeometryBeamStopArray : public GeometryObject
{
public:
	using Self = GeometryBeamStopArray;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryBeamStopArray);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }
public:
	GeometryBeamStopArray(const rg::String& name) : GeometryObject(name) {
		setStopMaterial(L"W");
	}
	virtual ~GeometryBeamStopArray() {}
	GeometryBeamStopArray(const GeometryBeamStopArray& rhs) = delete;
	GeometryBeamStopArray& operator=(const GeometryBeamStopArray& rhs) = delete;

public:
	void setNumOfStopsX(int n) { m_numOfStopsX = n; }
	int getNumOfStopsX() const { return m_numOfStopsX; }

	void setNumOfStopsY(int n) { m_numOfStopsY = n; }
	int getNumOfStopsY() const { return m_numOfStopsY; }

	void setStopRadius_mm(double s) { m_stopRadius_mm = s; }
	double getStopRadius_mm() const { return m_stopRadius_mm; }

	void setStopSpacing_mm(double s) { m_stopSpacing_mm = s; }
	double getStopSpacing_mm() const { return m_stopSpacing_mm; }

	void setStopThickness_mm(double t) { m_stopThickness_mm = t; }
	double getStopThickness_mm() const { return m_stopThickness_mm; }

	void setStopColor(const rg::rgba& c) { m_colorRGBA = c; }
	rg::rgba getStopColor() const { return m_colorRGBA; }

	void setHolderColor(const rg::rgba& c) { m_holderColorRGBA = c; }
	rg::rgba getHolderColor() const { return m_holderColorRGBA; }

	void setStopMaterial(const rg::String& name) { m_materialName = name; }
	const rg::String& getStopMaterial() const { return m_materialName; }

	void setHolderMaterial(const rg::String& name) { m_holderMaterial = name; }
	const rg::String& getHolderMaterial() const { return m_holderMaterial; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	int m_numOfStopsX = 10;
	int m_numOfStopsY = 10;
	double m_stopRadius_mm = 5.0;
	double m_stopSpacing_mm = 10.0;
	double m_stopThickness_mm = 2.0;
	rg::rgba m_holderColorRGBA = rg::rgba(200, 200, 200, 255);
	rg::String m_holderMaterial = "PMMA";
};




// ---------------- 신규 프리미티브 ----------------

class RIGELSIM_API GeometrySphere : public GeometryObject
{
public:
	using Self = GeometrySphere;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometrySphere);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometrySphere(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometrySphere() {}
	GeometrySphere(const GeometrySphere& rhs) = delete;
	GeometrySphere& operator=(const GeometrySphere& rhs) = delete;

public:
	void setRadius_mm(double r) { m_radius_mm = r; }
	double getRadius_mm() const { return m_radius_mm; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double m_radius_mm = 1.0;
};


// 로컬 Z축 원뿔(원뿔대). z=-height/2 에서 반지름 rBottom, z=+height/2 에서 rTop.
class RIGELSIM_API GeometryCone : public GeometryObject
{
public:
	using Self = GeometryCone;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryCone);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryCone(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometryCone() {}
	GeometryCone(const GeometryCone& rhs) = delete;
	GeometryCone& operator=(const GeometryCone& rhs) = delete;

public:
	void setRadiusBottom_mm(double r) { m_rBottom_mm = r; }
	double getRadiusBottom_mm() const { return m_rBottom_mm; }

	void setRadiusTop_mm(double r) { m_rTop_mm = r; }
	double getRadiusTop_mm() const { return m_rTop_mm; }

	void setHeight_mm(double h) { m_height_mm = h; }
	double getHeight_mm() const { return m_height_mm; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double m_rBottom_mm = 1.0;
	double m_rTop_mm = 0.0;
	double m_height_mm = 1.0;
};


class RIGELSIM_API GeometryEllipsoid : public GeometryObject
{
public:
	using Self = GeometryEllipsoid;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryEllipsoid);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryEllipsoid(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometryEllipsoid() {}
	GeometryEllipsoid(const GeometryEllipsoid& rhs) = delete;
	GeometryEllipsoid& operator=(const GeometryEllipsoid& rhs) = delete;

public:
	void setRadius_mm(double rx, double ry, double rz) { m_rx_mm = rx; m_ry_mm = ry; m_rz_mm = rz; }
	void setRadiusX_mm(double r) { m_rx_mm = r; }
	double getRadiusX_mm() const { return m_rx_mm; }
	void setRadiusY_mm(double r) { m_ry_mm = r; }
	double getRadiusY_mm() const { return m_ry_mm; }
	void setRadiusZ_mm(double r) { m_rz_mm = r; }
	double getRadiusZ_mm() const { return m_rz_mm; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	double m_rx_mm = 1.0;
	double m_ry_mm = 1.0;
	double m_rz_mm = 1.0;
};




// ---------------- 합성 노드 ----------------

// 어셈블리(배치 합성, 다중 재질). 자식들의 변환은 그룹 로컬 프레임 기준.
//
// container 규약: container(선택)가 그룹의 몸체가 되고 자식들이 그 안에 배치된다
// (기존 Cylinder wall/water, BSA holder/pins 패턴의 일반화).
//  - container 허용 타입: 단일재질 leaf(Box/Sphere/Cone/Ellipsoid)만.
//  - container 의 자체 translation/rotation 은 항등이어야 한다(그룹 로컬 원점 고정,
//    위반 시 set/사용 시점 예외).
//  - 자식은 container 내부에 완전히 포함돼야 엔진 간 일치한다
//    (돌출부: G4 는 mother 밖 미추적 vs voxelizer 는 전체 칠함).
//  - container 가 없으면 G4 경로는 G4_AIR envelope 박스(localHalfExtents 크기,
//    invisible)를 자동 생성한다. envelope AABB 는 다른 최상위 객체와 겹치면 안 된다
//    (겹침 시 G4 undefined vs voxelizer 배경보존으로 엔진 간 분기).
//  - 자식 간 겹침의 결정적 우선순위(나중 자식이 덮음)는 voxelizer 경로에서만
//    보장된다(G4 sibling 겹침은 undefined).
class RIGELSIM_API GeometryGroup : public GeometryObject
{
public:
	using Self = GeometryGroup;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryGroup);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryGroup(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometryGroup() {}
	GeometryGroup(const GeometryGroup& rhs) = delete;
	GeometryGroup& operator=(const GeometryGroup& rhs) = delete;

public:
	// container: 단일재질 leaf 만 허용, 변환은 항등이어야 함(위반 시 예외).
	void setContainer(GeometryObject::Pointer container);
	GeometryObject::Pointer getContainer() const { return m_container; }

	void addChild(GeometryObject::Pointer child);
	const std::vector<GeometryObject::Pointer>& getChildren() const { return m_children; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	void rebuildSlotCache() const;

	GeometryObject::Pointer m_container;
	std::vector<GeometryObject::Pointer> m_children;
	// sampleLocal 용 슬롯 오프셋 캐시(materialSlots() 호출 시 재구축).
	mutable std::vector<int> m_childSlotOffsets;
	mutable int m_containerSlotCount = 0;
	mutable bool m_slotCacheValid = false;
};


enum class CsgOp { Union, Subtract, Intersect };

// 불리언 합성(단일 재질 = getMaterial(), 피연산자 재질은 무시).
//  - 피연산자 허용 타입: Box/Sphere/Cone/Ellipsoid/Csg(중첩)만 — set 시점 예외.
//  - left 의 translation/rotation 은 항등이어야 한다(CSG 로컬 원점 고정,
//    위반 시 set/사용 시점 예외). right 의 변환은 left 프레임 기준 상대 배치.
class RIGELSIM_API GeometryCsg : public GeometryObject
{
public:
	using Self = GeometryCsg;
	using Pointer = std::shared_ptr<Self>;
	rgClassNameMacro(GeometryCsg);
	static Pointer New(const rg::String& name) { return std::make_shared<Self>(name); }

public:
	GeometryCsg(const rg::String& name) : GeometryObject(name) {}
	virtual ~GeometryCsg() {}
	GeometryCsg(const GeometryCsg& rhs) = delete;
	GeometryCsg& operator=(const GeometryCsg& rhs) = delete;

public:
	void setOperation(CsgOp op) { m_op = op; }
	CsgOp getOperation() const { return m_op; }

	void setLeft(GeometryObject::Pointer a);
	GeometryObject::Pointer getLeft() const { return m_left; }

	void setRight(GeometryObject::Pointer b);
	GeometryObject::Pointer getRight() const { return m_right; }

	rg::double3 localHalfExtents() const override;
	int sampleLocal(const rg::double3& pLocal) const override;
	std::vector<rg::String> materialSlots() const override;
	void accept(IGeometryVisitor& v) override { v.visit(*this); }

private:
	CsgOp m_op = CsgOp::Subtract;
	GeometryObject::Pointer m_left;
	GeometryObject::Pointer m_right;
};