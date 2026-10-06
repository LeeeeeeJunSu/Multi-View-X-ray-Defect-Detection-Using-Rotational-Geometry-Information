#pragma once
#include "RigelCore/RgSignal.hpp"

namespace rg
{
	namespace rad
	{
		rgPointerDeclaration(CalibrationPhantomBallDetectorResult);

		template <typename T>
		class OfflineCalibrationProcessor : public rg::Object
		{
		public:
			using Self = OfflineCalibrationProcessor;
			using ResultType = T;
			using ResultPtr = typename T::Pointer;
			using Pointer = std::shared_ptr<Self>;
			using BDResultsType = std::vector<CalibrationPhantomBallDetectorResultPtr>;
			rgClassNameMacro(OfflineCalibrationProcessor);

		protected:
			OfflineCalibrationProcessor() {}

		public:
			virtual ~OfflineCalibrationProcessor() {}			
			RgSignal<void(const rg::String&)>& descriptionEvent() { return m_description_evt; }
			RgSignal<void(const float&)>& progressEvent() { return m_progress_evt; }

		public:
			void setProjectionStack(RgImage3usPtr projections) { m_projections = projections; }
			RgImage3usPtr getProjectionStack() const { return m_projections; }

			void setBallDetectionResults(const BDResultsType& results) { m_ball_detection_results = results; }
			const BDResultsType& getBallDetectionResults() const { return m_ball_detection_results; }

		public:
			virtual typename T::Pointer execute(Win32Event& stopHandle) = 0;

		private:
			RgSignal<void(const rg::String&)> m_description_evt;
			RgSignal<void(const float&)> m_progress_evt;
			RgImage3usPtr m_projections;
			BDResultsType m_ball_detection_results;
		};
	}
}
