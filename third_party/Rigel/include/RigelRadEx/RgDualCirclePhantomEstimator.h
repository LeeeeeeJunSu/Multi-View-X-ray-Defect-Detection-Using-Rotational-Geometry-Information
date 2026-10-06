#pragma once
#include "RigelCore/RgObject.h"
#include "RigelCore/RgImage.h"
#include "RigelCore/RgPlane.hpp"
#include "RigelCore/RgSphere.hpp"
#include "RigelCore/RgLineSegment.hpp"
#include "RigelCore/RgThreadSync.h"
#include <vector>

namespace rg
{
	namespace rad
	{
		struct PhantomCircle3f
		{
			RgPoint3f center = rgPoint3f(0.f, 0.f, 0.f);
			RgPlane3f plane = RgPlane3f(rgPoint3f(0.f, 0.f, 0.f), rgVec3f(0.f, 0.f, 1.f));
			float radius = 0.f;
		};

		rgPointerDeclaration(DualcirclePhantomEstimationResult);
		class RIGELRADEX_API DualcirclePhantomEstimationResult : public Object
		{
		public:
			using Self = DualcirclePhantomEstimationResult;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualcirclePhantomEstimationResult);
			rgNewMacro(Self);

		public:
			DualcirclePhantomEstimationResult();
			virtual ~DualcirclePhantomEstimationResult();

			float getPhantomRadius() const;
			float getPhantomLength() const;
			float getMeanBallRadius() const;
			size_t getDetectedBallCount() const;
			size_t getFilteredBallCount() const;
			const std::vector<RgSphere3f>& getDetectedBalls() const;
			const std::vector<RgSphere3f>& getFilteredBalls() const;
			const std::vector<RgSphere3f>& getUpperBalls() const;
			const std::vector<RgSphere3f>& getLowerBalls() const;
			const PhantomCircle3f& getUpperCircle() const;
			const PhantomCircle3f& getLowerCircle() const;
			const std::vector<RgLineSeg3f>& getPairLines() const;

		private:
			friend class DualCirclePhantomEstimator;
			struct impl;
			std::unique_ptr<impl> m_impl;
		};



		rgPointerDeclaration(DualCirclePhantomEstimator);
		class RIGELRADEX_API DualCirclePhantomEstimator
		{
		public:
			using Self = DualCirclePhantomEstimator;
			using Pointer = std::shared_ptr<Self>;
			rgClassNameMacro(DualCirclePhantomEstimator);
			static Pointer New(size_t ball_cnt) { return std::make_shared<Self>(ball_cnt); }

		public:
			DualCirclePhantomEstimator(size_t ball_cnt);
			virtual ~DualCirclePhantomEstimator();

		public:
			RgSignal<void(const rg::String&)>& getDescriptionEvent() const;
			RgSignal<void(const float&)>& getProgressEvent() const;

			rg::rad::DualcirclePhantomEstimationResultPtr execute(RgImage3fPtr volume, float threshold, rg::Win32Event& stop_handle);

		private:
			struct impl;
			std::unique_ptr<impl> m_impl;
		};
	}
}
