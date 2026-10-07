#ifndef RIGEL_QA_HEADER_INCLUDED
#define RIGEL_QA_HEADER_INCLUDED

/**
 * @file RigelQa.h
 * @brief RigelQa의 공개 값 계약 대표 헤더이다.
 * @ingroup Qa
 * @details 외부 consumer는 이 헤더를 include하면 자동 링크와 전체 공개 값 계약을 사용할 수 있다.
 * 상세 공개 헤더 구현은 이 대표 헤더를 역으로 include하지 않는다.
 */

#include "RigelQa/RgQaApi.h"

#endif

#if !defined(RIGEL_INTERNAL_BUILD) && !defined(RIGEL_TRANSITIVE_HEADER_INCLUDE)
#include "RigelQaAll.h"
#endif
