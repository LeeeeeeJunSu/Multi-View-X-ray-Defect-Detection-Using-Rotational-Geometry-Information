#ifndef __RG_CEREAL_STATIC_OBJECT_IMPORT_H__
#define __RG_CEREAL_STATIC_OBJECT_IMPORT_H__

// cereal 의 StaticObject<T> 는 모듈(DLL)마다 별도의 싱글턴 인스턴스를 만든다.
// RigelCore 가 명시적 인스턴스화(dllexport)로 단일 싱글턴을 노출하고, 소비자 모듈은
// 이 헤더의 dllimport 인스턴스화 선언으로 그 싱글턴을 공유한다(RgSerialization.h 참조).
//
// PolymorphicCasters/Versions 는 cereal 본체 include 이전에 인스턴스화해야 한다:
// cereal 헤더의 inline 코드가 이 두 StaticObject 를 먼저 암시적 인스턴스화하는데, nvcc(EDG)는
// "암시적 인스턴스화(dllexport 기본) 이후의 dllimport 명시적 인스턴스화"를
// "invalid combination of DLL attributes" 로 거부한다(cl 은 인스턴스화를 TU 끝까지 지연하므로
// 허용). 소비자 TU 에서는 cereal 본체보다 먼저 이 헤더를 include 하면 nvcc/cl 모두 통과한다.
// 따라서 cereal 헤더를 직접 include 하는 모든 배포 헤더(RgSerialization.h, RgArrayMap.hpp,
// RigelCore.h)는 cereal include 앞에 이 헤더를 include 해야 한다.
// RigelCore 자신(RIGELCORE_EXPORTS)은 멤버를 실제로 인스턴스화/export 해야 하므로
// 여기서는 제외하고 RgSerialization.h 의 include 이후 블록에서 수행한다.

#if defined(_MSC_VER) && !defined(RIGELCORE_EXPORTS)

#ifndef RIGELCORE_API
#	define RIGELCORE_API __declspec(dllimport)
#endif

#include "cereal/details/static_object.hpp"
#include "cereal/details/polymorphic_impl_fwd.hpp"
#include "cereal/details/helpers.hpp"

namespace cereal {
	namespace detail {
		template class RIGELCORE_API ::cereal::detail::StaticObject<PolymorphicCasters>;
		template class RIGELCORE_API ::cereal::detail::StaticObject<Versions>;
	}
}

#endif

#endif // __RG_CEREAL_STATIC_OBJECT_IMPORT_H__
