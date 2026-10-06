#pragma once
#include "RgCalibrationPhantomBallDetector.h"

namespace rg
{
	template <typename T, uint Dim>
	class FeatureDetector;

	namespace rad
	{
		class RIGELRADEX_API DualCircleBallDetector : public rg::Object
		{
		public:
			using Self = DualCircleBallDetector;
			using Pointer = std::shared_ptr<Self>;
			using ResultList = std::vector<CalibrationPhantomBallDetectorResultPtr>;

			rgNewMacro(Self);
			virtual ~DualCircleBallDetector() = default;

			RgSignal<void(const float&)>& getProgressEvent() { return m_progress; }
			void setStopEvent(rg::Win32Event& stopEvent) { m_stopEvent = &stopEvent; }

			ResultList execute(
				RgImage3usPtr rawImageStack,
				ushort blackVal,
				ushort whiteVal);

			CalibrationPhantomBallDetectorResultPtr execute(
				rg::Image<float, 2>* attenuation,
				CalibrationPhantomBallDetectorResultPtr previousResult = nullptr);

			void setFeatureRadius(float radius);
			float getFeatureRadius() const { return m_featureRadius; }
			void setNumBalls(uint numBalls);
			uint getNumBalls() const { return m_numBalls; }
			void setBorderMargin(uint borderMargin) { m_borderMargin = borderMargin; }
			uint getBorderMargin() const { return m_borderMargin; }
			void setEnableSubpixelRefinement(bool enable, uint wnd_size = 3);
			bool getEnableSubpixelRefinement() const { return m_enableSubpixelRefinement; }
			uint getSubpixelWindowSize() const { return m_subpixelWindowSize; }
			void setEnableEdgeBasedRefinement(bool enable) { m_enableEdgeBasedRefinement = enable; }
			bool getEnableEdgeBasedRefinement() const { return m_enableEdgeBasedRefinement; }

		protected:
			DualCircleBallDetector();

			CalibrationPhantomBallDetectorResultPtr detectInitialProjection(rg::Image<float, 2>* image);
			CalibrationPhantomBallDetectorResultPtr trackProjection(
				rg::Image<float, 2>* image,
				CalibrationPhantomBallDetectorResultPtr previousResult);
			void updateDefaultFeatureDetector();

		private:
			std::shared_ptr<FeatureDetector<float, 2>> m_featureDetector;
			float m_featureRadius = 5.0f;
			uint m_numBalls = 24;
			uint m_borderMargin = 6;
			bool m_enableSubpixelRefinement = false;
			uint m_subpixelWindowSize = 3;
			bool m_enableEdgeBasedRefinement = false;

			RgSignal<void(const float&)> m_progress;
			rg::Win32Event* m_stopEvent = nullptr;
		};
	}
}
