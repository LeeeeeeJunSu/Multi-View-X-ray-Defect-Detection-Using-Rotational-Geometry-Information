#pragma once

#include "RgDisplayRenderer.h"
#include "RgDisplaySnapshotProvider.h"
#include "RgDisplayCoordinatePolicy.h"
#include "RgDisplayTransform.h"

namespace rg
{
	namespace viz
	{
		/// @ingroup VizClass
		/// @brief `IDisplayBackendFactory` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		class IDisplayBackendFactory
		{
		public:
			/// @brief `IDisplayBackendFactory` 객체가 보유한 리소스를 정리합니다.
			virtual ~IDisplayBackendFactory() = default;

			/// @brief `createRenderer` 대상 객체를 생성합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual std::unique_ptr<IDisplayRenderer> createRenderer() const = 0;
			/// @brief `createSnapshotProvider` 대상 객체를 생성합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual std::unique_ptr<IDisplaySnapshotProvider> createSnapshotProvider() const = 0;
			/// @brief `createCoordinatePolicy` 대상 객체를 생성합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual std::unique_ptr<IDisplayCoordinatePolicy> createCoordinatePolicy() const = 0;
			/// @brief `createDisplayTransform` 대상 객체를 생성합니다.
			/// @param viewTransform `viewTransform` 인자를 전달합니다.
			/// @param rootTransform `rootTransform` 인자를 전달합니다.
			/// @return 계산되거나 조회된 값을 반환합니다.
			virtual std::unique_ptr<rg::internals::DisplayTransform2D> createDisplayTransform(
				RgMatrix3x3f& viewTransform,
				RgMatrix3x3f& rootTransform) const = 0;
		};
	}
}
