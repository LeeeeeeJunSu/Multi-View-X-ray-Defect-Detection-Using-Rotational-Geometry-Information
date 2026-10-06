#pragma once
#include "GlObject.h"
#include "RigelCore/RgThreadSync.h"


namespace rg
{
	namespace gl
	{
		/// @ingroup VizClass
		/// @brief `ScopedBinderT` 클래스는 RigelViz의 화면 표시와 상호작용 기능을 구성하는 공개 API 클래스입니다.
		/// @details
		/// 이미지 표시, 그래픽 객체 관리, 렌더링 상태 제어, 사용자 입력 처리 중 해당 타입이 맡은 책임을 캡슐화합니다.
		template <typename mt_policy = NullMutex>
		class ScopedBinderT {
		public:
			/// @brief `ScopedBinderT` 객체를 생성합니다.
			/// @param object `object` 인자를 전달합니다.
			ScopedBinderT(GlObject& object)
				: object_(&object) {
				entriesMutex.lock();
				object_->bind();
			}
			/// @brief `ScopedBinderT` 객체가 보유한 리소스를 정리합니다.
			~ScopedBinderT()
			{
				object_->release();
				entriesMutex.unlock();
			}

		protected:
			GlObject* object_;
			mt_policy entriesMutex;
		};


		/// @brief `ScopedBinder` 타입 별칭입니다.
		using ScopedBinder = ScopedBinderT<NullMutex>;
		/// @brief `GlobalScopedBinder` 타입 별칭입니다.
		using GlobalScopedBinder = ScopedBinderT<GlobalCriticalSection>;
	}
}
