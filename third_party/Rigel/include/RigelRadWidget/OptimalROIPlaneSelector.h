#pragma once
#include "rigelCore/rgSignal.hpp"
#include "OptimalROISelectorBase.h"


namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageDisplay);
	}

	namespace rad
	{
		rgPointerDeclaration(OptimalROIPlaneSelector);
		rgPointerDeclaration(ThreeDGeometry);


		class RIGELRADWIDGET_API OptimalROIPlaneSelector : public OptimalROISelectorBase
		{
		public:
			using Self = OptimalROIPlaneSelector;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(OptimalROIPlaneSelector);

		public:
			virtual ~OptimalROIPlaneSelector();

		public:
			virtual void init(HWND xy, HWND yz, HWND xz, HWND pixelmap);
			virtual void setPreTransformTransform(const RgMatrix4x4f& mat);
			virtual void setGrid(bool val);
			virtual void cleanUp();
			virtual void resize();
			virtual void setReconROI(RgBox3f roi);
			virtual void setROIVisible(bool visible);
			virtual void setData(RgImage3hPtr projection, OptimalROIParameterPtr p);
			virtual void setData(RgImage3fPtr projection, OptimalROIParameterPtr p);
			virtual void setData(RgImage3usPtr transmission, OptimalROIParameterPtr p);
			virtual void render();
			virtual rg::viz::ImageDisplayPtr getDisplay(int display_id);

			virtual void setExpansionScale(float x = 1.f, float y = 1.f, float z = 1.f);
			virtual void setFOVClipping(bool enable);
			virtual void setShowExtraFOV(bool show);

			virtual ImageInfo<3>::Pointer getVolumeInfo(const RgVec3f& spacing, bool flipX = false, bool flipY = false, bool flipZ = false);
			virtual ImageInfo<3>::Pointer getVolumeInfo(const RgSize3u& size, bool flipX = false, bool flipY = false, bool flipZ = false);
			virtual ImageInfo<3>::Pointer getPreviewInfo(int stage = 0);

			virtual RgImage3hPtr getVolume();

			virtual const RgImage2fPtr getImageXY() const;
			virtual const RgImage2fPtr getImageXZ() const;
			virtual const RgImage2fPtr getImageYZ() const;

			virtual void resetPointDistanceXY();
			virtual void resetPointDistanceXZ() {}
			virtual void resetPointDistanceYZ() {}
			virtual void setResizable(bool resizable);

			virtual RgSize3f getDefaultFOVSize() const;
			virtual void cancelVerticalDirection(bool cancel);
		public:
			virtual float getRotationAngleX() const;
			virtual void setRotationAngleX(float val);

			virtual float getRotationAngleY() const;
			virtual void setRotationAngleY(float val);

			virtual float getRotationAngleZ() const;
			virtual void setRotationAngleZ(float val);

			virtual void setRotationAngle(const RgVec3f& val);
			virtual const RgVec3f& getRotationAngle() const;

			virtual bool waitBuild(DWORD time);
			virtual bool waitBuildStart(DWORD time);

		public:
			virtual RgBox3f getRegionInFixedCoordinate() const;
			virtual void setRegionInFixedCoordinate(const RgBox3f& val);
			virtual void resetRegion();

		public:
			virtual void setRegionAndRotationAngle(const RgBox3f& val, const RgVec3f& rot);

		public:
			virtual RgSignal<void(const RgBox3f&)>& getFovUpdatedEvent();

		private:
			OptimalROIPlaneSelector();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}

}