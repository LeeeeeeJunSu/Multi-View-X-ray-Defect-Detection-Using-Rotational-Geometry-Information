# Third-party SDKs

| SDK | 경로 | 버전 확인 |
| --- | --- | --- |
| Rigel | `Rigel/` | Rigel 5.0, import library binary version `500`, MSVC `v142` |
| NeuroR | `NeuroR/` | Release runtime의 `nrt::get_version_str()` 반환값: `NRT_VERSION_5_0_0` |

SDK는 SEC-LinacX-Viewer의 `third_party` 패키지에서 복사하며, 벤더 헤더·라이브러리·바이너리·문서의 폴더 구조를 유지한다. CMake 참조는 `../cmake/ThirdPartyTargets.cmake`에서 관리한다. SDK를 교체할 때 헤더·import library·DLL의 버전을 함께 맞춘다.

`.gitattributes`는 SDK 바이너리와 import library를 Git LFS 대상으로 지정한다. Git 저장소로 관리할 때 Git LFS를 설치·설정한 뒤 SDK를 추가한다.
