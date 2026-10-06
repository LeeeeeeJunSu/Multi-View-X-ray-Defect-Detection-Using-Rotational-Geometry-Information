#pragma once
#include "RgDynamicOfflineGeoCalibration.h"




namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(GeometryPhantomRefinementResult);
		rgPointerDeclaration(GeometryPhantomRefinement);


		class RIGELRADEX_API GeometryPhantomRefinementResult : public Object
		{
		public:
			using Self = GeometryPhantomRefinementResult;	///< Self
			using Pointer = std::shared_ptr<Self>;			///< Pointer to the self
			rgClassNameMacro(GeometryPhantomRefinementResult);
			friend class GeometryPhantomRefinement;

		public:
			virtual ~GeometryPhantomRefinementResult();

		public:
			

			OfflineGeoCalibrationPhantomPtr createPhantom();

			const double elapsedMilliseconds() const;

			uint numOfMarkers() const;

			const RgPoint3f& getInitialMarkerPoint(uint idx) const;

			const RgPoint3f& getRefinedMarkerPoint(uint idx) const;

			float getDistance(uint idx) const;

			double2 getMeanStddevOfDistance(uint idx) const;

			RgImage3fPtr getReconstructionVolume(int i) const;

		private:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			rgNewMacro(Self);
			GeometryPhantomRefinementResult();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		class RIGELRADEX_API GeometryPhantomRefinement : public Object
		{
		public:
			using Self = GeometryPhantomRefinement;		///< Self
			using Pointer = std::shared_ptr<Self>;		///< Pointer to the self
			rgClassNameMacro(GeometryPhantomRefinement);
			rgNewMacro(Self);

		public:
			GeometryPhantomRefinement();
			virtual ~GeometryPhantomRefinement();

		public:
			bool getShortScan() const;
			void setShortScan(bool val);

			bool getOffsetScan() const;
			void setOffsetScan(bool val);

			bool getLocalScan() const;
			void setLocalScan(bool val);

			float getMarkerThreshold() const;
			void setMarkerThreshold(float val);

			uint getMinVolumeSize() const;
			void setMinVolumeSize(uint val);

			uint getMaxVolumeSize() const;
			void setMaxVolumeSize(uint val);

			uint getSmoothingIntensity() const;
			void setSmoothingIntensity(uint val);

			rg::ComputationDevicesPtr getComputationalDevices() const;
			void setComputationalDevices(rg::ComputationDevicesPtr val);

			void setKeepReconstructionVolumeAfterProcessing(bool val);
			bool getKeepReconstructionVolumeAfterProcessing() const;

		public:
			RgSignal<void(const rg::String&, const float&)> ProgressEvent;

		public:
			GeometryPhantomRefinementResultPtr execute(RgImage3usPtr transmissionStack, DynamicOfflineGeoCalibrationPtr cal, Win32Event& stopEvent);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}