#pragma once
#include "RigelCore/RgSignal.hpp"
#include "RigelRegistration2D3D/RgRegistration2D3DDef.h"


namespace rg
{
	namespace rad
	{
		enum class GeoCalSimilarityMetric
		{
			CrossCorrelation,
			MutualInformation,
			GradientInformation
		};

		enum class SearchingMethods
		{
			ExhaustiveSearching,
			OptimizedSearching,
		};


		rgPointerDeclaration(DynamicOnlineGeoCalibrationResult);

		class RIGELRADEX_API DynamicOnlineGeoCalibrationResult : public Object
		{
		public:
			using Self = DynamicOnlineGeoCalibrationResult;		///< Self
			rgNewMacro(Self);									///< New Macro
			rgClassNameMacro(DynamicOnlineGeoCalibrationResult);///< rgClassNameMacro Macro
			friend class DynamicOnlineGeoCalibration;

		public:
			/// @brief	Destructor
			virtual ~DynamicOnlineGeoCalibrationResult();

		public:
			ThreeDGeometryPtr getOptimalGeometry() const;

			double getElapsedSeconds() const;

			double getElapsedSeconds(uint proj) const;

			uint numOfProcessedProjections() const;

			uint numOfFunctionEvals() const;

			const std::vector<RgImage2fPtr>& getOptimalProjections() const;
		public:
			/// @brief	Clears this object to its blank/initial state
			void clear();

		protected:
			void printSelf(std::wostream& os, Indent indent) const override;

		private:
			DynamicOnlineGeoCalibrationResult();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		rgPointerDeclaration(DynamicOnlineGeoCalibration);

		class RIGELRADEX_API DynamicOnlineGeoCalibration : public Object
		{
		public:
			using Self = DynamicOnlineGeoCalibration;		///< Self
			rgNewMacro(Self);								///< New Macro
			rgClassNameMacro(DynamicOnlineGeoCalibration);	///< rgClassNameMacro Macro

		public:
			~DynamicOnlineGeoCalibration();

		public:
			void init();
			void clear();
			bool initialized() const;

		public:
			void resetAllScanFlags(bool val);
			void setOptimizationFlag(RayCastParameterType id, bool val);
			bool getOptimizationFlag(RayCastParameterType id) const;

			void setSimilarityMetric(GeoCalSimilarityMetric val);
			GeoCalSimilarityMetric getSimilarityMetric() const;

			void setProjectionStack(RgImage3fPtr val);
			RgImage3fPtr getProjectionStack() const;
			std::vector<RgImage2fPtr> getComputingRegionOfProjectionList() const;

			void setInitialGeometry(ThreeDGeometryPtr val);
			void setInitialVolume(RgImage3fPtr Volume);

			void setSearchingRangeScale(float val);
			float getSearchingRangeScale() const;

			void setSearchingAngleStep(float val);
			float getSearchingAngleStep() const;

			void setSearchingMethod(SearchingMethods val);

		public:
			DynamicOnlineGeoCalibrationResultPtr findOptimal(Win32Event& stopEvent);

		public:
			RgSignal<void(float progress)> ProgressEvent;

		protected:
			DynamicOnlineGeoCalibration();

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}