#pragma once
#include "RigelSim.h"

// GgemsProbe - GGEMS(GPU Monte Carlo, OpenCL) 툴체인 검증용 프로브 (P0 단계).
//
// GGEMS DLL(libggems.dll)이 delay-load 이므로, DLL 이 없는 환경에서도
// RigelSim.dll 로드는 실패하지 않는다. 프로브는 호출 시점에 DLL 존재를
// 확인한 뒤에만 GGEMS C API 를 호출한다.
//
// 반환: OpenCL 플랫폼/디바이스 정보 텍스트를 buffer 에 채운다.
//   0  = 성공(GGEMS 호출 성공, buffer 에 정보 채움)
//   -1 = buffer/bufferSize 인자 오류
//   -2 = libggems.dll 을 찾을 수 없음(GGEMS 미설치)
//   -3 = GGEMS 호출 중 예외 발생

extern "C" {

// device/플랫폼 정보를 buffer(UTF-8, null 종단)에 채운다.
// bufferSize 는 buffer 의 바이트 크기. 반환값은 위 코드 참조.
RIGELSIM_API int rgGgemsProbe(char* buffer, int bufferSize);

}
