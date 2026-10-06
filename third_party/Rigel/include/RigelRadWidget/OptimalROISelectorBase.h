#pragma once
#include "rigelCore/rgSignal.hpp"
#include "OptimalROIParameter.h"

namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageDisplay);
	}

	namespace rad
	{
		rgPointerDeclaration(OptimalROISelectorBase);
		rgPointerDeclaration(ThreeDGeometry);


		class RIGELRADWIDGET_API OptimalROISelectorBase : public Object
		{
		public:
			virtual void init(HWND xy, HWND yz, HWND xz, HWND pixelmap) = 0;
			virtual void setPreTransformTransform(const RgMatrix4x4f& mat) = 0;
			virtual void setGrid(bool val) = 0;
			virtual void cleanUp() = 0;
			virtual void resize() = 0;
			virtual void setReconROI(RgBox3f roi) = 0;
			virtual void setROIVisible(bool visible) = 0;
			virtual void setData(RgImage3hPtr projection, OptimalROIParameterPtr p) = 0;
			virtual void setData(RgImage3fPtr projection, OptimalROIParameterPtr p) = 0;
			virtual void setData(RgImage3usPtr transmission, OptimalROIParameterPtr p) = 0;
			virtual void render() = 0;
			virtual rg::viz::ImageDisplayPtr getDisplay(int display_id) = 0;

			virtual ImageInfo<3>::Pointer getVolumeInfo(const RgVec3f& spacing, bool flipX = false, bool flipY = false, bool flipZ = false) = 0;
			virtual ImageInfo<3>::Pointer getVolumeInfo(const RgSize3u& size, bool flipX = false, bool flipY = false, bool flipZ = false) = 0;
			virtual ImageInfo<3>::Pointer getPreviewInfo(int stage = 0) = 0;

			virtual void setExpansionScale(float x = 1.f, float y = 1.f, float z = 1.f) = 0;
			virtual void setFOVClipping(bool enable) = 0;
			virtual void setShowExtraFOV(bool show) = 0;

			virtual RgImage3hPtr getVolume() = 0;

			virtual const RgImage2fPtr getImageXY() const = 0;
			virtual const RgImage2fPtr getImageXZ() const = 0;
			virtual const RgImage2fPtr getImageYZ() const = 0;

			virtual void resetPointDistanceXY() = 0;
			virtual void resetPointDistanceXZ() = 0;
			virtual void resetPointDistanceYZ() = 0;

			virtual void setResizable(bool resizable) = 0;
			virtual RgSize3f getDefaultFOVSize() const = 0;

			virtual void cancelVerticalDirection(bool cancel) = 0;
		public:
			virtual float getRotationAngleX() const = 0;
			virtual void setRotationAngleX(float val) = 0;
			 
			virtual float getRotationAngleY() const = 0;
			virtual void setRotationAngleY(float val) = 0;
			 
			virtual float getRotationAngleZ() const = 0;
			virtual void setRotationAngleZ(float val) = 0;
			 
			virtual void setRotationAngle(const RgVec3f& val) = 0;
			virtual const RgVec3f& getRotationAngle() const = 0;
			 
			virtual bool waitBuild(DWORD time) = 0;
			virtual bool waitBuildStart(DWORD time) = 0;

		public:
			virtual RgBox3f getRegionInFixedCoordinate() const = 0;
			virtual void setRegionInFixedCoordinate(const RgBox3f& val) = 0;
			virtual void resetRegion() = 0;

		public:
			virtual void setRegionAndRotationAngle(const RgBox3f& val, const RgVec3f& rot) = 0;

		public:
			virtual RgSignal<void(const RgBox3f&)>& getFovUpdatedEvent() = 0;

		protected:
			OptimalROISelectorBase() {}
			~OptimalROISelectorBase() {}
		};


	}

}