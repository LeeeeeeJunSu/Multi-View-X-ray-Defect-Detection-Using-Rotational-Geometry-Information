#pragma once
#include "RigelCore/RgBox.hpp"
#include "RigelCore/RgSignal.hpp"
#include "OptimalROIInfo.h"
#include "OptimalROIParameter.h"
namespace rg
{
	namespace viz
	{
		rgPointerDeclaration(ImageDisplay);
	}

	namespace rad
	{
		rgPointerDeclaration(ThreeDGeometry);
		rgPointerDeclaration(OptimalROIManager);

		enum class OptimalROIType
		{
			OptimalROIBox3D,
			OptimalROIPlane,
		};


		class RIGELRADWIDGET_API OptimalROIManager
		{
		public:
			using Self = OptimalROIManager;
			using Pointer = std::shared_ptr<Self>;
			rgNewMacro(Self);
			rgClassNameMacro(OptimalROIManager);

		public:
			virtual ~OptimalROIManager();

		public:
			void init(HWND xy, HWND yz, HWND xz, HWND volume, HWND pixelmap, OptimalROIType type);
			void setPreTransform(const RgMatrix4x4f& mat);
			void cleanUp();
			void resize();
			void setReconROI(RgBox3f roi);

			void setData(RgImage3fPtr projection, OptimalROIParameterPtr p);
			void setData(RgImage3usPtr transmission, OptimalROIParameterPtr p);
			void setData(RgImage3hPtr projection, OptimalROIParameterPtr p);

			void setExpansionScale(float x = 1.f, float y = 1.f, float z = 1.f);
			void setFOVClipping(bool enable);
			void setShowExtraFOV(bool show);
			void showGrid(bool val);
			void render();
			void colorUpdate();

			void cancelVerticalDirection(bool cancel);

			rg::viz::ImageDisplayPtr getDisplay(int display_id);

			ImageInfo<3>::Pointer getVolumeInfo(const RgVec3f& spacing, bool flipX = false, bool flipY = false, bool flipZ = false);
			ImageInfo<3>::Pointer getVolumeInfo(const RgSize3u& size, bool flipX = false, bool flipY = false, bool flipZ = false);
			ImageInfo<3>::Pointer getVolumeInfo(int idx, bool flipX = false, bool flipY = false, bool flipZ = false);
			ImageInfo<3>::Pointer getSelectedVolumeInfo(bool flipX = false, bool flipY = false, bool flipZ = false);

		public:
			ImageInfo<3>::Pointer getDefaultVolumeInfo();
			RgSize3f getDefaultFOVSize() const;
			void setInteractive(bool interactive);
			void setResizable(bool resizable);
			void setVisibility(bool visible);
		public:
			const RgImage3hPtr getVolume()const;
			const RgImage2fPtr getImageXY() const;
			const RgImage2fPtr getImageXZ() const;
			const RgImage2fPtr getImageYZ() const;
			
			const RgImage3hPtr getReferenceVolume(float x, float y, float z) const;
			const RgImage2fPtr getReferenceImageXY(float x, float y, float z) const;
			const RgImage2fPtr getReferenceImageXZ(float x, float y, float z) const;
			const RgImage2fPtr getReferenceImageYZ(float x, float y, float z) const;

		public:
			void setRegionAndRotationAngle(const RgBox3f& val, const RgVec3f& rot);

			RgBox3f getRegionInFixedCoordinate() const;
			void setRegionInFixedCoordinate(const RgBox3f& val);

			float getRotationAngleX() const;
			void setRotationAngleX(float val);

			float getRotationAngleY() const;
			void setRotationAngleY(float val);

			float getRotationAngleZ() const;
			void setRotationAngleZ(float val);

			void setRotationAngle(const RgVec3f& val);
			const RgVec3f& getRotationAngle() const;

			void resetRegion();
			bool waitBuild(DWORD time);

		public:
			void selectROI(int idx);
			void selectROI(OptimalROIInfoPtr info);
			void addROIInfo(OptimalROIInfoPtr info);
			void addROIInfoList(std::vector<OptimalROIInfoPtr> infos);
			void removeROIInfo(int idx);
			void removeROIInfo(OptimalROIInfoPtr info);
			void insertROIInfo(int idx, OptimalROIInfoPtr info);
			void clearROIInfo();
			OptimalROIInfoPtr getROIInfo(int idx);
			OptimalROIInfoPtr getSelectedROIInfo();
			size_t getNumOfROIs();

		public:
			rg::float2 getWindowRange();

		public:
			RgSignal<void(OptimalROIInfoPtr&)>& getROIUpdatedEvent();
			RgSignal<void()>& getROIListUpdatedEvent();
			RgSignal<void(const int&)>& getROISelectedEvent();
			RgSignal<void(const rg::float2&)>& getWindowChangedEvent();

		private:
			ImageInfo<3>::Pointer getPreviewInfo(int stage = 0);		/// Internal Use !!!

		private:
			OptimalROIManager();
			OptimalROIManager* get();
		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}

