#ifndef __RIGELEX_CONEBEAM_FORWARDPROJECTION__
#define __RIGELEX_CONEBEAM_FORWARDPROJECTION__
#include "RgVolumeList.h"
#include "RgFilterObject.h"




namespace rg
{
	namespace rad
	{
		enum class ForwardProjectionStrategy
		{
			ProjectionMajor,
			VolumeMajor,
			Auto
		};

		struct RIGELRADEX_API ForwardProjectionPlan
		{
			ForwardProjectionStrategy RequestedStrategy = ForwardProjectionStrategy::ProjectionMajor;
			ForwardProjectionStrategy SelectedStrategy = ForwardProjectionStrategy::ProjectionMajor;
			uint NumVolumePasses = 0;
			uint NumProjectionTiles = 0;
			uint NumProjectionsPerTile = 0;
			uint NumProjections = 0;
			unsigned long long VolumeBytes = 0;
			unsigned long long ProjectionBytes = 0;
			double ProjectionMajorCost = 0.0;
			double VolumeMajorCost = 0.0;
		};

		template <typename T>
		class RIGELRADEX_API ConebeamProjection : public FilterObject
		{
		public:
			using Self = ConebeamProjection;
			using Pointer = std::shared_ptr<Self>;
			using ConstPointer = std::shared_ptr<const Self>;
			using SuperClass = rg::Object;
			rgClassNameMacro(ConebeamProjection);
			rgNewMacro(Self);

		public:
			using Image3DPtr = typename rg::Image<T, 3>::Pointer;
			using VolumeListPtr = typename VolumeList<T>::Pointer;

		public:
		 	virtual ~ConebeamProjection();

		public:
			void setComputationDevices(ComputationDevicesPtr val) override;
			void setGeometry(rg::rad::ThreeDGeometry* val);
			rg::rad::ThreeDGeometry* getGeometry() const;
			void setProjection(Image3DPtr proj);
			void setVolume(VolumeListPtr volList);
			void setVolume(Image3DPtr val);
			void setBinaryProjection(bool val);
			void setProjectionAlgorithm(rg::rad::ProjectionAlgorithmConstants val);
			void setForwardProjectionStrategy(ForwardProjectionStrategy val);
			ForwardProjectionStrategy getForwardProjectionStrategy() const;
			ForwardProjectionPlan getLastForwardProjectionPlan() const;

		public:
			void execute(Win32Event& stopEvent) override;

		public:
			void setFixedNumberOfPass(int val); // Internal Use !!!
			int getFixedNumberOfPass() const; // Internal Use !!!

		protected:
			ConebeamProjection();
			ConebeamProjection(const ConebeamProjection& rhs) = delete;
			ConebeamProjection& operator=(const ConebeamProjection& rhs) = delete;

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};	
	}
}	



#endif
