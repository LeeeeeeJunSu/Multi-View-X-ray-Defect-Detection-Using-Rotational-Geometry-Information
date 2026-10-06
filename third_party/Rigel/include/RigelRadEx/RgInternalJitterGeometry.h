#pragma once
#include "RigelRad/RgThreeDGeometry.h"                  // ThreeDGeometry/ThreeDGeometryPtr/GeometryParameter

// =================================================================================================
// InternalJitterGeometry — per-view delta 를 base geometry 에 ADD 하는 공용 헬퍼 (헤더온리, 비공개).
//
//   AutoJitterCorrection::execute()(rebase/게이트 경로) 와 InternalMayoAlign(coarse/fine 재투영)이
//   함께 쓰므로 공유 헤더로 승격했다. InternalGpuDef.hpp 의존이 없어 RigelRadEx.Tests 컴파일 표면을
//   깨지 않는다.
// =================================================================================================

namespace rg
{
	namespace rad
	{
		// base geometry 에 per-view X(재투영 정렬)/Y(XY 동시추정) 잔차를 ADD 한
		// geometry 생성. 빈 벡터인 축은 무시 — accY 미지정 호출은 기존 X-only 동작과 동일하다.
		// (AutoJitterCorrection::execute 의 rebase 와 InternalMayoAlign 의 coarse/fine 재투영 공유.)
		inline ThreeDGeometryPtr geometryWithPerViewXY(ThreeDGeometry* base, const std::vector<float>& accX,
		                                               const std::vector<float>& accY = std::vector<float>())
		{
			auto gg = ThreeDGeometry::New(base->getType());
			const int n = (int)base->numOfProjections();
			for (int i = 0; i < n; i++)
			{
				GeometryParameter p = base->getGeometryParameter(i);
				if ((size_t)i < accX.size())
					p.ProjectionOffsetX += accX[(size_t)i];
				if ((size_t)i < accY.size())
					p.ProjectionOffsetY += accY[(size_t)i];
				gg->addProjection(p);
			}
			return gg;
		}
	}
}
