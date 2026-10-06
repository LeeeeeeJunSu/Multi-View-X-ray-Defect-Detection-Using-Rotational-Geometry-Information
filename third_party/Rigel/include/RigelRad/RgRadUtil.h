#pragma once
#include "RgFanbeamGeometry.h"
#include "RgConebeamGeometry.h"
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgHistogram.h"
#include "RigelCore/RgLineSegment.hpp"
#include "RigelCore/RgVectorX.h"



namespace rg
{
	namespace rad
	{
		RIGELRAD_API RgBox2f getReconstructionFov(FanbeamGeometry* geometry, rg::ImageBase<2>* sinogram, bool displacedDetector);
		RIGELRAD_API RgBox3f getReconstructionFov(FanbeamGeometry* geometry, rg::ImageBase<2>* sinogram, int numOfSinograms, bool displacedDetector);

		RIGELRAD_API RgBox3f getReconstructionFov(ThreeDGeometry* geometry, rg::ImageBase<2>* projection, bool displacedDetector, bool includeConeRegion = true);
		RIGELRAD_API RgBox3f getReconstructionFov(ThreeDGeometry* geometry, rg::ImageBase<3>* projection, bool displacedDetector, bool includeConeRegion = true);
		RIGELRAD_API RgBox3f getReconstructionFov(float SOD, float SDD, const RgSize2u& size, const RgVec2f& spacing, GeometryTypeConstants type, bool includeConeRegion = true);
		RIGELRAD_API RgBox3f getReconstructionFov(float SOD, float SDD, rg::ImageBase<2>* projection, GeometryTypeConstants type, bool includeConeRegion = true);
		RIGELRAD_API RgBox3f getReconstructionFov(float SOD, float SDD, rg::ImageBase<3>* projStack, GeometryTypeConstants type, bool includeConeRegion = true);

		inline RgBox3f getReconstructionFov(ThreeDGeometryPtr geometry, rg::ImageBase<2>* projection, bool displacedDetector, bool includeConeRegion = true) { return getReconstructionFov(geometry.get(), projection, displacedDetector, includeConeRegion); }
		inline RgBox3f getReconstructionFov(ThreeDGeometryPtr geometry, rg::ImageBase<3>* projection, bool displacedDetector, bool includeConeRegion = true) { return getReconstructionFov(geometry.get(), projection, displacedDetector, includeConeRegion); }
		inline RgBox3f getReconstructionFov(ThreeDGeometryPtr geometry, typename rg::ImageBase<2>::Pointer projection, bool displacedDetector, bool includeConeRegion = true) { return getReconstructionFov(geometry.get(), projection.get(), displacedDetector, includeConeRegion); }
		inline RgBox3f getReconstructionFov(ThreeDGeometryPtr geometry, typename rg::ImageBase<3>::Pointer projection, bool displacedDetector, bool includeConeRegion = true) { return getReconstructionFov(geometry.get(), projection.get(), displacedDetector, includeConeRegion); }



		RIGELRAD_API typename ImageInfo<3>::Pointer getDefaultVolumeInfo(ThreeDGeometryPtr geometry, rg::ImageBase<2>* projection, const RgSize3u& volSize, bool displacedDetector, bool includeConeRegion = true);
		RIGELRAD_API typename ImageInfo<3>::Pointer getDefaultVolumeInfo(ThreeDGeometryPtr geometry, rg::ImageBase<3>* projection, const RgSize3u& volSize, bool displacedDetector, bool includeConeRegion = true);
		RIGELRAD_API typename ImageInfo<3>::Pointer getDefaultVolumeInfo(ThreeDGeometryPtr geometry, typename rg::ImageBase<2>::Pointer projection, const RgSize3u& volSize, bool displacedDetector, bool includeConeRegion = true);
		RIGELRAD_API typename ImageInfo<3>::Pointer getDefaultVolumeInfo(ThreeDGeometryPtr geometry, typename rg::ImageBase<3>::Pointer projection, const RgSize3u& volSize, bool displacedDetector, bool includeConeRegion = true);



		RIGELRAD_API Box<float, 2> getBoundingBoxOfImage(ImageBase<2>* img);

		RIGELRAD_API Box<float, 3> getBoundingBoxOfImage(ImageBase<3>* img);




		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfo(uint x, uint y, uint z, float fovX, float fovY, float fovZ, float offsetX, float offsetY, float offsetZ, bool flipX = false, bool flipY = false, bool flipZ = false);

		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfo(const RgSize3u& size, const RgVec3f& spacing, const RgVec3f& offset = RgVec3f(), bool flipX = false, bool flipY = false, bool flipZ = false);

		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfo(const RgSize3u& size, const RgSize3f& fov, const RgVec3f& offset = RgVec3f(), bool flipX = false, bool flipY = false, bool flipZ = false);

		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfo(const RgSize3u& size, const RgBox3f& fov, bool flipX = false, bool flipY = false, bool flipZ = false, bool fillZero = true);




		RIGELRAD_API RgImage3fPtr createVolume(RgMemType memType, int devID, uint x, uint y, uint z, float fovX, float fovy, float fovz, float offsetX = 0.0f, float offsety = 0.0f, float offsetz = 0.0f, bool flipX = false, bool flipY = false, bool flipZ = false, bool fillZero = true);

		RIGELRAD_API RgImage3fPtr createVolume(RgMemType memType, int devID, const RgSize3u& size, const RgVec3f& spacing, const RgVec3f& offset = RgVec3f(), bool flipX = false, bool flipY = false, bool flipZ = false, bool fillZero = true);

		RIGELRAD_API RgImage3fPtr createVolume(RgMemType memType, int devID, const RgSize3u& size, const RgSize3f& fov, const RgVec3f& offset = RgVec3f(), bool flipX = false, bool flipY = false, bool flipZ = false, bool fillZero = true);

		RIGELRAD_API RgImage3fPtr createVolume(RgMemType memType, int devID, const RgSize3u& size, const RgBox3f& fov, bool flipX = false, bool flipY = false, bool flipZ = false, bool fillZero = true);

		RIGELRAD_API RgImage3fPtr createVolume(RgMemType memType, int devID, ImageInfo<3>::Pointer info, bool fillZero = true);



		// internal use
		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfoInRotatedSpace(const RgSize3u& size, const RgBox3f& fov, RgMatrix4x4f rotationMat);
		// internal use
		RIGELRAD_API typename ImageInfo<3>::Pointer createVolumeInfoInRotatedSpace(const RgVec3f& spc, const RgBox3f& fov, RgMatrix4x4f rotationMat);

		///-------------------------------------------------------------------------------------------------
		/// @brief	ROI 재구성 볼륨 정보에 사전 변환과 회전을 합성해 적용한 사본을 돌려준다.
		///
		/// 	   사전 변환은 스케일 성분을 포함할 수 있고, 그 경우 결과 Spacing 에 반영된다.
		/// 	   cancelVerticalTranslation 이 true 면 사전 변환의 이동 성분을 verticalAxis
		/// 	   방향 성분만 남긴다(수직 이동 유지, 나머지 이동 소거).
		///
		/// @param	volumeInfo					변환할 볼륨 정보(수정하지 않는다).
		/// @param	preTransformMat				회전보다 나중에 적용되는 사전 변환.
		/// @param	rotationMat					회전 변환.
		/// @param	cancelVerticalTranslation	사전 변환의 이동을 수직 성분만 남길지.
		/// @param	verticalAxis				수직 축(cancelVerticalTranslation 이 true 일 때 사용).
		///-------------------------------------------------------------------------------------------------
		RIGELRAD_API typename ImageInfo<3>::Pointer transformRoiVolumeInfo(
			const ImageInfo<3>* volumeInfo, RgMatrix4x4f preTransformMat,
			const RgMatrix4x4f& rotationMat, bool cancelVerticalTranslation = false,
			const RgVec3f& verticalAxis = RgVec3f());




		RIGELRAD_API typename ImageInfo<2>::Pointer createSliceInfo(uint x, uint y, float fovX, float fovY, float offsetX, float offsetY, bool flipX = false, bool flipY = false);

		RIGELRAD_API typename ImageInfo<2>::Pointer createSliceInfo(const RgSize2u& size, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f(), bool flipX = false, bool flipY = false);

		RIGELRAD_API typename ImageInfo<2>::Pointer createSliceInfo(const RgSize2u& size, const RgSize2f& fov, const RgVec2f& offset = RgVec2f(), bool flipX = false, bool flipY = false);

		RIGELRAD_API typename ImageInfo<2>::Pointer createSliceInfo(const RgSize2u& size, const RgBox2f& fov, bool flipX = false, bool flipY = false);



		RIGELRAD_API RgImage2fPtr createSlice(RgMemType memType, int devID, uint x, uint y, float fovX, float fovy, float offsetX = 0.0f, float offsety = 0.0f, bool flipX = false, bool flipY = false);

		RIGELRAD_API RgImage2fPtr createSlice(RgMemType memType, int devID, const RgSize2u& size, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f(), bool flipX = false, bool flipY = false);

		RIGELRAD_API RgImage2fPtr createSlice(RgMemType memType, int devID, const RgSize2u& size, const RgSize2f& fov, const RgVec2f& offset = RgVec2f(), bool flipX = false, bool flipY = false);

		RIGELRAD_API RgImage2fPtr createSlice(RgMemType memType, int devID, const RgSize2u& size, const RgBox2f& fov, bool flipX = false, bool flipY = false);

		RIGELRAD_API RgImage2fPtr createSlice(RgMemType memType, int devID, ImageInfo<2>::Pointer info);



		RIGELRAD_API RgImage2fPtr createProjection(RgMemType memType, int devID, uint x, uint y, float spacingX, float spacingY, float offsetx = 0.0f, float offsety = 0.0f);

		RIGELRAD_API RgImage2fPtr createProjection(RgMemType memType, int devID, const RgSize2u& size, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f{ (0.0f,0.0f) });

		RIGELRAD_API RgImage3fPtr createProjection(RgMemType memType, int devID, uint x, uint y, uint numProj, float spacingX, float spacingY, float offsetx = 0.0f, float offsety = 0.0f);

		RIGELRAD_API RgImage3fPtr createProjection(RgMemType memType, int devID, const RgSize2u& size, uint numProj, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f{ (0.0f,0.0f) });



		RIGELRAD_API ImageInfo<2>::Pointer createProjectionInfo(uint x, uint y, float spacingX, float spacingY, float offsetx = 0.0f, float offsety = 0.0f);

		RIGELRAD_API ImageInfo<2>::Pointer createProjectionInfo(const RgSize2u& size, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f{ (0.0f,0.0f) });

		RIGELRAD_API ImageInfo<3>::Pointer createProjectionInfo(uint x, uint y, uint numProj, float spacingX, float spacingY, float offsetx = 0.0f, float offsety = 0.0f);

		RIGELRAD_API ImageInfo<3>::Pointer createProjectionInfo(const RgSize2u& size, uint numProj, const RgVec2f& spacing, const RgVec2f& offset = RgVec2f{ (0.0f,0.0f) });


		RIGELRAD_API RgImage2fPtr createSinogram(RgMemType memType, int devID, uint x, uint y, float spacingX, float offsetx = 0.0f);
		RIGELRAD_API RgImage2fPtr createSinogram(RgMemType memType, int devID, const RgSize1u& size, uint numProj, const RgVec1f& spacing, const RgVec1f& offset = RgVec1f{ (0.0f) });

		RIGELRAD_API ImageInfo<2>::Pointer createSinogramInfo(uint x, uint y, float spacingX, float offsetx = 0.0f);
		RIGELRAD_API ImageInfo<2>::Pointer createSinogramInfo(const RgSize1u& size, uint numProj, const RgVec1f& spacing, const RgVec1f& offset = RgVec1f{ (0.0f) });
		RIGELRAD_API ImageInfo<3>::Pointer createSinogramInfo(uint size, uint numProj, uint numSino, float spacing, float offset = 0.0f);


		///-------------------------------------------------------------------------------------------------
		/// @brief	Object Offset Scan(회전축/객체 이동) 용 cone-beam 지오메트리 생성 헬퍼.
		///
		/// 		객체(회전축)를 검출기 u 축 +objectOffsetX 방향으로 이동시킨 스캔은
		/// 		sourceOffsetX = projectionOffsetX = -objectOffsetX 와 등가이다 (Gullberg 1986).
		///
		/// 		부호 규약: objectOffsetX > 0 이면 객체가 검출기 u 축 + 방향으로 이동한다.
		/// 		이때 isocenter 의 투영점은 검출기 좌표 t = objectOffsetX * (sdd / sid) 로
		/// 		+u 쪽에 놓이고(toUntiltedCoordinateAtIsocenter 의
		/// 		l = t * sid / sdd - objectOffsetX 에서 l = 0 을 풀면 확인된다),
		/// 		검출기 커버리지는 isocenter 기준 -u 쪽으로 치우친다.
		///
		/// @param	sid				Source to isocenter distance (mm)
		/// @param	sdd				Source to detector distance (mm)
		/// @param	objectOffsetX	객체 이동량 d (mm). 내부적으로 sx = px = -d 로 설정된다.
		/// @param	numProjections	projection 수
		/// @param	scanAngleDeg	총 스캔 각도 (degree, 기본 360)
		/// @param	startAngleDeg	시작 각도 (degree, 기본 0)
		/// @param	invDir			true 이면 회전 방향 반전
		inline ConebeamGeometryPtr createObjectOffsetConebeamGeometry(
			float sid, float sdd, float objectOffsetX, uint numProjections,
			float scanAngleDeg = 360.0f, float startAngleDeg = 0.0f, bool invDir = false)
		{
			ConebeamGeometryPtr g = ConebeamGeometry::New();
			if (0 == numProjections)
				return g;
			float step = scanAngleDeg / (float)numProjections;
			if (true == invDir)
				step = -step;
			const float off = -objectOffsetX;	// sx = px = -d
			for (uint i = 0; i < numProjections; i++)
			{
				float angle = startAngleDeg + step * (float)i;
				g->addProjection(sid, sdd, 0.0f, 0.0f, angle, off, 0.0f, off, 0.0f);
			}
			return g;
		}

		///-------------------------------------------------------------------------------------------------
		/// @brief	Object Offset Scan(회전축/객체 이동) 용 fan-beam 지오메트리 생성 헬퍼.
		/// 		규약은 @ref createObjectOffsetConebeamGeometry 와 동일하다.
		inline FanbeamGeometryPtr createObjectOffsetFanbeamGeometry(
			float sid, float sdd, float objectOffsetX, uint numProjections,
			float scanAngleDeg = 360.0f, float startAngleDeg = 0.0f, bool invDir = false)
		{
			FanbeamGeometryPtr g = FanbeamGeometry::New();
			if (0 == numProjections)
				return g;
			float step = scanAngleDeg / (float)numProjections;
			if (true == invDir)
				step = -step;
			const float off = -objectOffsetX;	// sx = px = -d
			for (uint i = 0; i < numProjections; i++)
			{
				float angle = startAngleDeg + step * (float)i;
				g->addProjection(sid, sdd, angle, off, off);
			}
			return g;
		}

		RIGELRAD_API RgIndex2i transformVoxelIndexToProjectionIndex(ImageBase<2>* proj, ImageBase<3>* volume, int projNo, ThreeDGeometry* geometry, const RgIndex3i& voxIdx);
		RIGELRAD_API RgIndex2f transformVoxelIndexToProjectionIndex(ImageBase<2>* proj, ImageBase<3>* volume, int projNo, ThreeDGeometry* geometry, const RgIndex3f& voxIdx);

		RIGELRAD_API RgPoint2f transformVolumePhysicalToProjectionPhysical(int projNo, ThreeDGeometry* geometry, const RgPoint3f& volumePoint);
		RIGELRAD_API RgPoint2f transformVolumePhysicalToProjectionPhysical(int projNo, ThreeDGeometryPtr geometry, const RgPoint3f& volumePoint);

		RIGELRAD_API RgPoint2f transformVolumePhysicalToProjectionIndex(ImageBase<2>* proj, int projNo, ThreeDGeometry* geometry, const RgPoint3f& volumePoint);
		RIGELRAD_API RgLineSeg3f transformProjectionIndexToProjectionLine(ImageBase<2>* proj, int projNo, ThreeDGeometry* geometry, const RgIndex2f& projIdx);

		RIGELRAD_API RgMatrix3x4f getProjectionIndexToProjectionPhysicalMatrix(ImageBase<2>* proj, int projNo, ThreeDGeometry* geometry);
		RIGELRAD_API RgMatrix3x4f getProjectionIndexToProjectionPhysicalMatrix(ImageBase<3>* proj, int projNo, ThreeDGeometry* geometry);
		RIGELRAD_API RgMatrix2x3f getProjectionIndexToProjectionPhysicalMatrix(ImageBase<1>* sinogram, int projNo, FanbeamGeometry* geometry);
		RIGELRAD_API RgMatrix2x3f getProjectionIndexToProjectionPhysicalMatrix(ImageBase<2>* sinogram, int projNo, FanbeamGeometry* geometry);


		RIGELRAD_API RgMatrix3x4f getProjectionIndexToProjectionPhysicalMatrix(typename ImageBase<2>::Pointer proj, int projNo, ThreeDGeometryPtr geometry);
		RIGELRAD_API RgMatrix3x4f getProjectionIndexToProjectionPhysicalMatrix(typename ImageBase<3>::Pointer proj, int projNo, ThreeDGeometryPtr geometry);
		RIGELRAD_API RgMatrix2x3f getProjectionIndexToProjectionPhysicalMatrix(typename ImageBase<1>::Pointer sinogram, int projNo, FanbeamGeometryPtr geometry);
		RIGELRAD_API RgMatrix2x3f getProjectionIndexToProjectionPhysicalMatrix(typename ImageBase<2>::Pointer sinogram, int projNo, FanbeamGeometryPtr geometry);


		RIGELRAD_API RgMatrix3x4f getVolumePhysicalToProjectionIndexMatrix(typename ImageBase<2>::Pointer proj, int projNo, ThreeDGeometryPtr geometry);

		RIGELRAD_API RgMatrix4x3f getInverseOfProjectionMatrix(const RgMatrix3x4f& mat);


		RIGELRAD_API RgMatrix4x4f getRoiRotationMatrixInDegree(float rx, float ry, float rz);
		RIGELRAD_API RgMatrix4x4f getRoiRotationMatrixInDegree(const RgVec3f& rot);
		RIGELRAD_API RgMatrix4x4f getRoiRotationMatrixInRadian(float rx, float ry, float rz);
		RIGELRAD_API RgMatrix4x4f getRoiRotationMatrixInRadian(const RgVec3f& rot);

		RIGELRAD_API RgMatrix3x3f getDetectorTiltMatrixInRadian(float phi, float theta, float eta);
		RIGELRAD_API RgMatrix3x3f getDetectorTiltMatrixInDegree(float phi, float theta, float eta);

		RIGELRAD_API RgMatrix3x3f getGantryRotationMatrixInRadian(GeometryTypeConstants type, float x, float y, float z);
		RIGELRAD_API RgMatrix3x3f getGantryRotationMatrixInDegree(GeometryTypeConstants type, float x, float y, float z);


		RIGELRAD_API float optimalUnitOfDetectorX(float SID, float SDD, const RgVec3f& volSpacing, const RgBox3f& volFOV, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfDetectorX(ThreeDGeometry* geometry, const RgVec3f& volSpacing, const RgBox3f& volFOV);

		RIGELRAD_API float optimalUnitOfAxisTiltXInRadian(const RgVec3f& volSpacing, const RgBox3f& fov, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltYInRadian(const RgVec3f& volSpacing, const RgBox3f& fov, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltXInDegree(const RgVec3f& volSpacing, const RgBox3f& fov, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltYInDegree(const RgVec3f& volSpacing, const RgBox3f& fov, GeometryTypeConstants type);

		RIGELRAD_API float optimalUnitOfDetectorX(float SID, float SDD, ImageBase<3>* volume, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfDetectorX(ThreeDGeometry* geometry, ImageBase<3>* volume);
		RIGELRAD_API float optimalUnitOfAxisTiltXInRadian(ImageBase<3>* volume, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltYInRadian(ImageBase<3>* volume, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltXInDegree(ImageBase<3>* volume, GeometryTypeConstants type);
		RIGELRAD_API float optimalUnitOfAxisTiltYInDegree(ImageBase<3>* volume, GeometryTypeConstants type);

		RIGELRAD_API RgBox2u computeMinimumProjectionArea(ImageBase<2>* projInfo, ImageBase<3>* vol, ThreeDGeometry* g, int projIdx);
		RIGELRAD_API RgBox2u computeMinimumProjectionArea(ImageBase<2>* projInfo, ImageBase<3>* vol, ThreeDGeometry* g);
		RIGELRAD_API RgBox3u computeMinimumVolumeArea(ImageBase<2>* projInfo, ImageBase<3>* vol, ThreeDGeometry* g, int projIdx);
		RIGELRAD_API RgBox3u computeMinimumVolumeArea(ImageBase<2>* projInfo, ImageBase<3>* vol, ThreeDGeometry* g);

		RIGELRAD_API std::vector<float> getAngularGaps(ThreeDGeometry* geo);
		RIGELRAD_API std::vector<float> getAngularGaps(FanbeamGeometry* geo);

		inline std::vector<float> getAngularGaps(ThreeDGeometryPtr geo) { return std::move(getAngularGaps(geo.get())); }
		inline std::vector<float> getAngularGaps(FanbeamGeometryPtr geo) { return std::move(getAngularGaps(geo.get())); }

		RIGELRAD_API float getMinimumScanAngle(ImageBase<2>* projInfo, ThreeDGeometry* g);
		RIGELRAD_API float getMinimumScanAngle(ImageBase<3>* projInfo, ThreeDGeometry* g);
		RIGELRAD_API float getMinimumScanAngle(ImageBase<2>* sinogramInfo, FanbeamGeometry* g);

		RIGELRAD_API bool getEquiAngle(ImageBase<2>* projInfo, ThreeDGeometry* g);
		RIGELRAD_API bool getEquiAngle(ImageBase<3>* projInfo, ThreeDGeometry* g);

		RIGELRAD_API ImageInfo<3>::Pointer getExpandedVolumeInfo(ImageBase<3>* volInfo, int padding_xy, int padding_z);
		RIGELRAD_API ImageInfo<3>::Pointer getExpandedVolumeInfo(ImageBase<3>* volInfo, float padding_xy_ratio, float padding_z_ratio);
		RIGELRAD_API void copyRegionOfVolume(rg::Image<float, 3>* src, rg::Image<float, 3>* dst_roi, Stream* s = nullptr);
		RIGELRAD_API void copyRegionOfVolume(rg::Image<RgHalf, 3>* src, rg::Image<RgHalf, 3>* dst_roi, Stream* s = nullptr);
		RIGELRAD_API void copyRegionOfVolume(rg::Image<short, 3>* src, rg::Image<short, 3>* dst_roi, Stream* s = nullptr);
		RIGELRAD_API void copyRegionOfVolume(rg::Image<ushort, 3>* src, rg::Image<ushort, 3>* dst_roi, Stream* s = nullptr);

		RIGELRAD_API void writeGeometryParameters(LPCWSTR filename, rg::rad::ThreeDGeometry* geometry);

		RIGELRAD_API float estimateAirLevelFromProjection(rg::Histogram* histo, uint freqThreshold, uint suppRad, uint smoothLevel = 3);

		RIGELRAD_API float estimateAirLevelFromProjection(rg::Histogram* histo, float airRegionRatio, uint smoothLevel = 3);

		RIGELRAD_API void saveBlobPositionTable(const rg::String& filename, const std::vector< std::vector<RgPoint2f>>& blobPositions);
		RIGELRAD_API std::vector< std::vector<RgPoint2f>> loadBlobPositionTable(const rg::String& filename);

		RIGELRAD_API void saveMarkerList(const rg::String& filename, const std::vector<RgPoint3f>& val);
		RIGELRAD_API std::vector<RgPoint3f> loadMarkerList(const rg::String& filename);

		// Read / Write Geometry
		RIGELRAD_API void saveGeometry(const String& filename, rg::rad::ThreeDGeometryPtr g);
		RIGELRAD_API rg::rad::ThreeDGeometryPtr loadGeometry(const String& filename, rg::rad::GeometryTypeConstants radTomoType = rg::rad::GeometryTypeCount);


		struct PhantomProjectionInfo
		{
			std::vector< std::vector<RgPoint2f>> ProjectionMarkerTable;
			std::vector<RgPoint3f> PhantomMarkers;
			rg::rad::ThreeDGeometryPtr Geometry;
			rg::ImageInfo<2>::Pointer ProjectionInfo;
		};

		RIGELRAD_API void savePhantomProjectionInfo(const String& outputDir, const PhantomProjectionInfo& p);
		RIGELRAD_API PhantomProjectionInfo loadPhantomProjectionInfo(const String& outputDir);




		RIGELRAD_API void fdk(RgImage3h* projectionStack, ThreeDGeometry* g, RgImage3h* volume, bool shortScan = false, bool offsetScan = false, RampFilterType filterType = RampFilterType::Hann);
		RIGELRAD_API void fdk(RgImage3f* projectionStack, ThreeDGeometry* g, RgImage3f* volume, bool shortScan = false, bool offsetScan = false, RampFilterType filterType = RampFilterType::Hann);


		RIGELRAD_API void fbp(RgImage3h* projectionStack, ThreeDGeometry* g, RgImage3h* volume, bool shortScan = false, bool offsetScan = false, RampFilterType filterType = RampFilterType::Hann);
		RIGELRAD_API void fbp(RgImage3f* projectionStack, ThreeDGeometry* g, RgImage3f* volume, bool shortScan = false, bool offsetScan = false, RampFilterType filterType = RampFilterType::Hann);


		RIGELRAD_API RgPoint3f getSourcePositionFromPMatrix(const RgMatrix3x4f& mat);

		RIGELRAD_API rg::float2 estimateMarkerSizeRangeInProjection(const std::vector<RgPoint3f>& bb_positions, float bb_radius, rg::ImageInfo<2>::Pointer proj_info, rg::rad::ThreeDGeometryPtr geometry);

		RIGELRAD_API rg::rad::ThreeDGeometryPtr convertGeometryToDicomCoordinate(const rg::rad::ThreeDGeometry* geometry);
		RIGELRAD_API rg::rad::ThreeDGeometryPtr convertGeometryToIECCoordinate(const rg::rad::ThreeDGeometry* geometry);
		RIGELRAD_API rg::rad::ThreeDGeometryPtr convertGeometryToISOCoordinate(const rg::rad::ThreeDGeometry* geometry);

		RIGELRAD_API RgMatrix3x4f SDUVToProjectionMatrix(const SDUV& sduv);
		RIGELRAD_API RgMatrix3x4f SDUVToProjectionMatrix(const RgVec3f& S, const RgVec3f& D, const RgVec3f& U, const RgVec3f& V);
	}
}
