#ifndef __RIGELEX_CONEBEAM_BACKPROJECTION__
#define __RIGELEX_CONEBEAM_BACKPROJECTION__
#include "RgIVolumeSink.h"



namespace rg
{
	namespace rad
	{
		template <typename T>
		class RIGELRADEX_API ConebeamBackprojection : public Object
		{
		public:
			using Self = ConebeamBackprojection;
			using Pointer = std::shared_ptr<Self>;
			using ConstPointer = std::shared_ptr<const Self>;
			using SuperClass = rg::Object;
			rgClassNameMacro(ConebeamBackprojection);
			rgNewMacro(Self);

		public:
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeListPtr = typename VolumeList<T>::Pointer;

		public:
			virtual ~ConebeamBackprojection();

		public:
			void setComputationDevices(ComputationDevicesPtr devices);
			const ComputationDevicesPtr getComputationDevices() const;

			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;

			void setNumOfSubset(int subset);
			void setSubsetID(int subsetID);
			void setProjection(Image3DPtr proj);
			void setVolume(VolumeListPtr volList);
			void setVolume(Image3DPtr val);


		public:
			void execute(Win32Event& stopEvent);

		public:
			void setFixedNumberOfPass(int val); // Internal Use !!!
			int getFixedNumberOfPass() const; // Internal Use !!!

		public:
			RgSignal<void(const float&)> ProgressEvent;

		protected:
			ConebeamBackprojection();
			ConebeamBackprojection(const ConebeamBackprojection& rhs) = delete;
			ConebeamBackprojection& operator=(const ConebeamBackprojection& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};	// class ConebeamBackprojection
	}	// namespace rad
}	// namespace rg






//template <typename T>
//void rgConebeamBackprojectionFilter(typename rg::Image<T, 3>::Pointer projectionStack, rg::rad::ThreeDGeometryPtr geometry, typename rg::Image<T, 3>::Pointer volume, rg::ComputationDevicesPtr devices, rg::Win32Event& stopEvent)
//{
//	auto cbct = rg::rad::ConebeamBackprojection::New();
//	cbct->setComputationDevices(devices);
//	cbct->setGeometry(geometry.get());
//	cbct->setProjection(projectionStack);
//	cbct->setVolume(volume);
//	cbct->execute(stopEvent);
//}

#endif