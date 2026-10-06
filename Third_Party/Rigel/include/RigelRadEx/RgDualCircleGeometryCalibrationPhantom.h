#pragma once
#include "RigelRad/RgOfflineGeoCalibrationPhantom.h"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(DualCircleGeometryCalibrationPhantom);

		class RIGELRADEX_API DualCircleGeometryCalibrationPhantom : public rg::rad::OfflineGeoCalibrationPhantom
		{
		public:
			using Self = DualCircleGeometryCalibrationPhantom;
			using Pointer = std::shared_ptr<Self>;
			using SuperClass = rg::rad::OfflineGeoCalibrationPhantom;
			rgClassNameMacro(DualCircleGeometryCalibrationPhantom);
			rgNewMacro(Self);

		protected:
			DualCircleGeometryCalibrationPhantom();

		public:
			virtual ~DualCircleGeometryCalibrationPhantom();

		public:
			__declspec(property(get = getPhantomRadius, put = setPhantomRadius)) float PhantomRadius;
			float getPhantomRadius() const { return m_phantom_radius; }
			void setPhantomRadius(float val) { m_phantom_radius = val; }

			__declspec(property(get = getPhantomLength, put = setPhantomLength)) float PhantomLength;
			float getPhantomLength() const { return m_phantom_length; }
			void setPhantomLength(float val) { m_phantom_length = val; }

		public:
			bool equals(const SuperClass* rhs) const override;
			void copyOf(const SuperClass* rhs) override;
			Pointer copy() const;

		public:
			friend class cereal::access;

			template <typename Archive>
			void save(Archive& archive, const uint version) const;

			template <typename Archive>
			void load(Archive& archive, const uint version);

		private:
			float m_phantom_radius = 0.f;
			float m_phantom_length = 0.f;
		};
	}
}

RIGELRADEX_API RgMatrix4x4f rgCreatePhantomTransformMatrix(
	rg::rad::GeometryTypeConstants geo_type,	// IECBasedCoord or ISOCoord
	const RgVec3f& phantom_position, 			// Position of the phantom center from the isocenter
	const RgVec2f& phantom_orientation			// Orientation of the phantom (alpha, beta in radian)
);

RIGELRADEX_API rg::rad::DualCircleGeometryCalibrationPhantomPtr rgCreateDualCircleGeometryCalibrationPhantom(
	rg::rad::GeometryTypeConstants geo_type,	// IECBasedCoord or ISOCoord
	uint num_balls,								// Mumber of ball markers (must be even number)
	float phantom_rad,							// Radius of the phantom (distance from center to each ball marker)
	float phantom_length, 						// Length of the phantom (distance between two circles of ball markers)
	const RgMatrix4x4f& phantom_transform		// Transformation matrix of the phantom
);

RIGELRADEX_API rg::rad::DualCircleGeometryCalibrationPhantomPtr rgCreateDualCircleGeometryCalibrationPhantom(
	rg::rad::GeometryTypeConstants geo_type,	// IECBasedCoord or ISOCoord
	uint num_balls,								// Mumber of ball markers (must be even number)
	float phantom_rad,							// Radius of the phantom (distance from center to each ball marker)
	float phantom_length, 						// Length of the phantom (distance between two circles of ball markers)
	const RgVec3f& phantom_position,			// Position of the phantom center from the isocenter
	const RgVec2f& phantom_orientation			// Orientation of the phantom (alpha, beta in radian)
);

RIGELRADEX_API rg::rad::DualCircleGeometryCalibrationPhantomPtr rgCreateDualCircleGeometryCalibrationPhantom(
	rg::rad::GeometryTypeConstants geo_type,	// IECBasedCoord or ISOCoord
	uint num_balls,								// Mumber of ball markers (must be even number)
	float phantom_rad,							// Radius of the phantom (distance from center to each ball marker)
	float phantom_length 						// Length of the phantom (distance between two circles of ball markers)
);
